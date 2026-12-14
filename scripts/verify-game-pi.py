#!/usr/bin/env python3
"""Position-independence checks for a linked TH20 game image.

Every match unit is byte-aligned with the original function, so each of its
relocation fields can be read in the original target and in the linked game:

1. References follow their symbols: a field must hold the linked address of
   its symbol (after the build's same-address aliases and member views) plus
   the original offset into that symbol.
2. Shared storage keeps its identity: one original data address must resolve
   to one linked address, whichever name or view reaches it.
3. Initialized data keeps its contents: for each referenced object in the
   original initialized .rdata/.data, non-pointer bytes must be equal and
   pointer slots must point to the linked image of the original destination.

The original addresses in config/ are reference-executable evidence; the
linked image is read only through its own map.

usage: scripts/repo-python scripts/verify-game-pi.py [--game build/game/th20.exe]
"""
from __future__ import annotations

import argparse
import bisect
import json
import re
import struct
import sys
import tomllib
from collections import defaultdict
from pathlib import Path

import pefile

ROOT = Path(__file__).resolve().parents[1]
DIR32, REL32 = "DIR32", "REL32"


class Image:
    def __init__(self, path: Path):
        self.pe = pefile.PE(str(path), fast_load=False)
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.memory = self.pe.get_memory_mapped_image()
        self.relocated = set()
        for block in getattr(self.pe, "DIRECTORY_ENTRY_BASERELOC", []):
            for entry in block.entries:
                if entry.type == 3:
                    self.relocated.add(entry.rva + self.base)
        self.sections = [(s.VirtualAddress + self.base, s.Misc_VirtualSize, s.SizeOfRawData,
                          s.Name.rstrip(b"\0").decode(), s.Characteristics) for s in self.pe.sections]

    def read(self, address: int, size: int) -> bytes:
        return self.memory[address - self.base:address - self.base + size]

    def u32(self, address: int) -> int:
        return struct.unpack("<I", self.read(address, 4))[0]

    def string_at(self, address: int) -> bytes | None:
        """The NUL-terminated text at ADDRESS, if it is not a relocated word."""
        if address in self.relocated:
            return None
        data = self.read(address, 256)
        end = data.find(b"\0")
        if end > 0 and all(32 <= c < 127 or c >= 0x80 or c in (9, 10, 13) for c in data[:end]):
            return data[:end + 1]
        return None

    def object_bytes(self, address: int) -> bytes:
        """A NUL-terminated string when the bytes form one, else one word."""
        return self.string_at(address) or self.read(address, 4)

    def section(self, address: int):
        for start, size, raw, name, flags in self.sections:
            if start <= address < start + max(size, raw):
                return name, address < start + raw, flags
        return None, False, 0


def read_map(path: Path) -> dict[str, int]:
    symbols = {}
    pattern = re.compile(r"^\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\b")
    for line in path.read_text(errors="replace").splitlines():
        match = pattern.match(line)
        if match:
            symbols.setdefault(match.group(1), int(match.group(2), 16))
    return symbols


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--game", type=Path, default=ROOT / "build/game/th20.exe")
    parser.add_argument("--report", type=Path)
    args = parser.parse_args()
    game_path = args.game.resolve()
    linked = read_map(game_path.with_suffix(".map"))
    bindings = json.loads((game_path.parent / "bindings.json").read_text())
    aliases = bindings["aliases"]
    views = {name: (base, int(offset, 16)) for name, (base, offset) in bindings["member_views"].items()}
    units = tomllib.loads((ROOT / "config/match-units.toml").read_text())["units"]
    original = Image(ROOT / "resources/th20.exe")
    game = Image(game_path)

    def resolve(symbol: str) -> int | None:
        if symbol in views:
            base, offset = views[symbol]
            return None if base not in linked else linked[base] + offset
        if symbol in linked:
            return linked[symbol]
        target = aliases.get(symbol)
        return linked.get(target) if target else None

    failures = defaultdict(list)
    notes = defaultdict(list)
    data_map: dict[int, set[int]] = defaultdict(set)
    code_map: dict[int, set[int]] = defaultdict(set)
    names_at: dict[int, set[str]] = defaultdict(set)
    checked = units_seen = 0
    for name, unit in units.items():
        start = resolve(unit["symbol"])
        if start is None:
            notes["unit removed as unreferenced"].append(name)
            continue
        size = unit.get("compare_size", unit["size"])
        fields = set()
        for r in unit.get("relocations", []):
            fields.update(range(r["offset"], r["offset"] + 4))
        native_body = original.read(unit["target_address"], size)
        linked_body = game.read(start, size)
        if any(native_body[i] != linked_body[i] for i in range(size) if i not in fields):
            # The linker selected another TU's COMDAT for this symbol.
            notes["linked body is another COMDAT"].append(name)
            continue
        units_seen += 1
        for r in unit.get("relocations", []):
            if "target" not in r:
                continue
            offset, symbol, native_target = r["offset"], r["symbol"], r["target"]
            if r["type"] == DIR32:
                native = original.u32(unit["target_address"] + offset)
                value = game.u32(start + offset)
                expected = resolve(symbol)
                if symbol.startswith(("$LN", "$SG")) or expected is None:
                    # Local labels and literals: only the identity map applies.
                    expected = None
                else:
                    expected += native - native_target
                if expected is not None and value != expected:
                    failures["reference does not follow symbol"].append(
                        f"{name}+{offset:#x} {symbol} expected {expected:#x} found {value:#x}")
                if original.section(native)[2] & 0x20:
                    code_map[native].add(value)
                else:
                    data_map[native].add(value)
                    if native == native_target:
                        names_at[native].add(symbol)
            elif r["type"] == REL32:
                native = unit["target_address"] + offset + 4 + struct.unpack(
                    "<i", original.read(unit["target_address"] + offset, 4))[0]
                value = start + offset + 4 + struct.unpack("<i", game.read(start + offset, 4))[0]
                code_map[native & 0xFFFFFFFF].add(value & 0xFFFFFFFF)
                expected = resolve(symbol)
                if expected is not None and value != expected:
                    failures["call does not follow symbol"].append(
                        f"{name}+{offset:#x} {symbol} expected {expected:#x} found {value:#x}")
            checked += 1

    def string_object(native: int) -> bytes | None:
        names = names_at.get(native, ())
        if any(n.startswith("$SG") for n in names):
            data = original.read(native, 256)
            return data[:data.find(b"\0") + 1]
        types = [n.split("@@3", 1)[1] for n in names if "@@3" in n]
        if types and not any(t.startswith(("QBD", "QBE", "QAD", "QAE", "PAD", "PAE")) for t in types):
            return None  # a typed non-character object: compare by type, not as text
        text = original.string_at(native)
        return text if text is not None and len(text) > 4 else None

    for native, values in sorted(data_map.items()):
        if len(values) > 1:
            text = f"{native:#x} -> {', '.join(hex(v) for v in sorted(values))}"
            section, _, flags = original.section(native)
            want = string_object(native) or original.read(native, 4)
            copies = {game.read(v, len(want)) for v in values}
            if not flags & 0x80000000 and copies == {want}:
                notes["read-only constant duplicated"].append(text)
            else:
                failures["shared storage split"].append(text)
    # Initialized data: compare each referenced original object up to the next
    # referenced address, limited by the linked symbol extent.
    to_game = {native: next(iter(values)) for native, values in data_map.items() if len(values) == 1}
    to_game.update({native: min(values) for native, values in code_map.items()})
    iat = original.pe.OPTIONAL_HEADER.DATA_DIRECTORY[12]
    iat_start, iat_end = original.base + iat.VirtualAddress, original.base + iat.VirtualAddress + iat.Size
    # Object boundaries in the original come from every recorded reference,
    # independent of which units this link could compare.
    natives = sorted({r["target"] for unit in units.values() for r in unit.get("relocations", [])
                      if "target" in r} | set(to_game))
    linked_addresses = sorted(set(linked.values()))
    compared = bytes_equal = pointers_ok = 0
    for native in sorted(data_map):
        section, initialized, flags = original.section(native)
        if native not in to_game or not initialized or section not in (".rdata", ".data"):
            continue
        if iat_start <= native < iat_end:
            continue  # import slots are filled by the loader, in linker order
        ours = to_game[native]
        k = bisect.bisect_right(natives, native)
        native_end = natives[k] if k < len(natives) else native + 4
        j = bisect.bisect_right(linked_addresses, ours)
        ours_end = linked_addresses[j] if j < len(linked_addresses) else ours + 4
        size = min(native_end - native, ours_end - ours, 256)
        scalar = {"M": 4, "H": 4, "I": 4, "J": 4, "K": 4, "N": 8, "E": 1, "D": 1, "F": 2, "G": 2}
        kinds = {re.sub(r"^.*@@3", "", n)[:1] for n in names_at.get(native, ()) if "@@3" in n}
        text = string_object(native)
        literal = [n for n in names_at.get(native, ()) if n.startswith(("__real@", "__xmm@"))]
        if literal:
            size = min(size, 16 if literal[0].startswith("__xmm@") else len(literal[0][7:]) // 2)
        elif len(kinds) == 1 and next(iter(kinds)) in scalar:
            size = min(size, scalar[next(iter(kinds))])
        elif text is not None:
            size = min(size, len(text))
        compared += 1
        pointer_run = False
        position = 0
        while position < size:
            a, b = native + position, ours + position
            if pointer_run and a not in original.relocated and position % 4 == 0:
                break  # a pointer table ends where the original's relocated run ends
            if a in original.relocated and position + 4 <= size:
                pointer_run = True
                pointer = original.u32(a)
                mapped = to_game.get(pointer)
                if mapped is not None:
                    target = game.u32(b)
                    if target != mapped and original.section(pointer)[2] & 0x80000000 == 0 \
                            and game.read(target, len(original.object_bytes(pointer))) == original.object_bytes(pointer):
                        notes["pointer to a duplicate read-only object"].append(f"{native:#x}+{position:#x}")
                        pointers_ok += 1
                    elif target != mapped:
                        failures["initialized pointer differs"].append(
                            f"{native:#x}+{position:#x} -> {pointer:#x}: expected {mapped:#x} found {game.u32(b):#x}")
                    else:
                        pointers_ok += 1
                position += 4
                continue
            if original.read(a, 1) != game.read(b, 1):
                failures["initialized bytes differ"].append(f"{native:#x}+{position:#x} (linked {b:#x})")
                break
            bytes_equal += 1
            position += 1

    split_code = sum(1 for values in code_map.values() if len(values) > 1)
    report = {
        "game": str(game_path.relative_to(ROOT)),
        "units": units_seen, "relocation_fields": checked,
        "data_addresses": len(data_map), "code_addresses": len(code_map),
        "code_addresses_with_duplicate_bodies": split_code,
        "initialized_objects": compared, "initialized_bytes_equal": bytes_equal,
        "initialized_pointers_mapped": pointers_ok,
        "notes": {key: len(value) for key, value in notes.items()},
        "note_examples": {key: value[:10] for key, value in notes.items()},
        "failures": {key: len(value) for key, value in failures.items()},
        "examples": {key: value[:20] for key, value in failures.items()},
    }
    text = json.dumps(report, indent=1)
    if args.report:
        args.report.write_text(text + "\n")
    print(text)
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
