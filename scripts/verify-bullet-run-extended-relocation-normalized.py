#!/usr/bin/env python3
"""Replay the focused Bullet parent's linked relocations against the native PE.

The pinned LTCG link is a diagnostic image with its own addresses for external
symbols. This tool resolves those symbols through the linker map and the
repository's native ownership manifests, replays HIGHLOW and E8 REL32 fields
to native addresses, and compares the complete 12,140-byte parent body.
It is not a factory acceptance receipt.
"""
from __future__ import annotations

import collections
import csv
import hashlib
import importlib.util
import json
from pathlib import Path
import re
import struct
import sys
import tomllib

import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32, CS_OP_IMM, CS_OP_MEM, CS_OP_REG
from capstone.x86_const import (
    X86_REG_EAX, X86_REG_EBP, X86_REG_ECX, X86_REG_EDX,
    X86_REG_EDI, X86_REG_ESI, X86_REG_ESP,
)


ROOT = Path(__file__).resolve().parents[1]
NATIVE = ROOT / "resources" / "th20.exe"
SOURCE = ROOT / "src" / "BulletRunExtendedCommands.cpp"
RECEIPT = ROOT / "build" / "bullet-run-extended-commands-ltcg" / "receipt.json"
SYMBOL = b"?run_extended_commands@Bullet@th20@@QAEXXZ"
TARGET_ADDRESS = 0x0047DCF0
BODY_SIZE = 12140
EXPECTED_CALLS = 210
EXPECTED_HIGHLOW = 38
SWITCH_TABLES = ((0x00480C5C, 34), (0x00480CE4, 8), (0x00480D04, 11))
NATIVE_MINUS_990 = 0x0056FD74
NATIVE_MINUS_990_BITS = 0xC4778000
BULLET_STYLES = "?bullet_styles@th20@@3PAUBulletStyle@1@A"
BULLET_STYLE_SIZE = 0x158
BULLET_STYLE_COUNT = 50
EH_PREFIX = bytes.fromhex("90908b5424088d420c8b8ac0faffff33c8e8")


def sha256(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def load_body(path: Path, start: int | None) -> tuple[pefile.PE, int, bytes]:
    image = pefile.PE(str(path), fast_load=False)
    base = int(image.OPTIONAL_HEADER.ImageBase)
    if start is None:
        exports = [
            base + int(row.address)
            for row in image.DIRECTORY_ENTRY_EXPORT.symbols
            if row.name == SYMBOL
        ]
        if len(exports) != 1:
            raise ValueError(f"{path}: expected one exported parent symbol, found {len(exports)}")
        start = exports[0]
    offset = image.get_offset_from_rva(start - base)
    body = path.read_bytes()[offset : offset + BODY_SIZE]
    if len(body) != BODY_SIZE:
        raise ValueError(f"{path}: truncated function body")
    return image, start, body


def highlow_offsets(image: pefile.PE, start: int, size: int = BODY_SIZE) -> set[int]:
    base = int(image.OPTIONAL_HEADER.ImageBase)
    result = set()
    for block in getattr(image, "DIRECTORY_ENTRY_BASERELOC", []):
        for entry in block.entries:
            address = int(entry.rva) + base
            if int(entry.type) == 3 and start <= address < start + size:
                result.add(address - start)
    return result


def direct_call_targets(body: bytes, start: int) -> dict[int, int]:
    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    targets = {}
    for instruction in decoder.disasm(body, start):
        if instruction.mnemonic != "call":
            continue
        if instruction.size != 5 or instruction.bytes[0] != 0xE8:
            raise ValueError(
                f"unexpected non-E8 call at {instruction.address:#x}: "
                f"{instruction.bytes.hex()}"
            )
        offset = instruction.address - start
        displacement = struct.unpack_from("<i", instruction.bytes, 1)[0]
        targets[offset] = (instruction.address + 5 + displacement) & 0xFFFFFFFF
    return targets



def verify_text_extent(native_start: int, candidate_start: int, map_text: str) -> int:
    """Bind the body and all contiguous jump tables to the next function heads."""
    with (ROOT / "config" / "functions.csv").open(newline="") as stream:
        native_heads = [int(row["address"], 0) for row in csv.DictReader(stream)]
    linked_heads = []
    for line in map_text.splitlines():
        fields = line.split()
        if len(fields) >= 4 and fields[3] == "f" and re.fullmatch(r"[0-9A-Fa-f]{4}:[0-9A-Fa-f]{8}", fields[0]):
            linked_heads.append(int(fields[2], 16))
    if native_start not in native_heads or candidate_start not in linked_heads:
        raise ValueError("missing parent function head in native inventory or linked map")
    native_end = min(head for head in native_heads if head > native_start)
    candidate_end = min(head for head in linked_heads if head > candidate_start)
    extent = BODY_SIZE + sum(count * 4 for _, count in SWITCH_TABLES)
    if native_end - native_start != extent or candidate_end - candidate_start != extent:
        raise ValueError(
            f"parent text contribution extent differs: expected {extent}, "
            f"native {native_end - native_start}, candidate {candidate_end - candidate_start}"
        )
    return extent


def verify_switch_tables(
    native_image: pefile.PE,
    candidate_image: pefile.PE,
    native_body: bytes,
    candidate_body: bytes,
    native_start: int,
    candidate_start: int,
) -> int:
    """Verify every original indirect-switch destination, including table data."""
    def indirect_jumps(body: bytes, start: int):
        decoder = Cs(CS_ARCH_X86, CS_MODE_32)
        decoder.detail = True
        return [
            instruction
            for instruction in decoder.disasm(body, start)
            if instruction.mnemonic == "jmp"
            and instruction.operands
            and instruction.operands[0].type == CS_OP_MEM
            and instruction.operands[0].mem.index
            and instruction.operands[0].mem.scale == 4
        ]

    native_jumps = indirect_jumps(native_body, native_start)
    candidate_jumps = indirect_jumps(candidate_body, candidate_start)
    expected_native_tables = [address for address, _ in SWITCH_TABLES]
    observed_native_tables = [
        instruction.operands[0].mem.disp & 0xFFFFFFFF for instruction in native_jumps
    ]
    if observed_native_tables != expected_native_tables:
        raise ValueError(
            f"native switch-table references differ: {observed_native_tables!r}"
        )
    if len(candidate_jumps) != len(SWITCH_TABLES):
        raise ValueError(
            f"expected {len(SWITCH_TABLES)} candidate indirect switches, "
            f"found {len(candidate_jumps)}"
        )

    native_base = int(native_image.OPTIONAL_HEADER.ImageBase)
    candidate_base = int(candidate_image.OPTIONAL_HEADER.ImageBase)
    total = 0
    for (native_table, count), candidate_jump in zip(SWITCH_TABLES, candidate_jumps):
        candidate_table = candidate_jump.operands[0].mem.disp & 0xFFFFFFFF
        table_offset = BODY_SIZE + total * 4
        if native_table != native_start + table_offset or candidate_table != candidate_start + table_offset:
            raise ValueError(f"noncontiguous parent switch table at offset {table_offset:#x}")
        native_data = native_image.get_data(native_table - native_base, count * 4)
        candidate_data = candidate_image.get_data(candidate_table - candidate_base, count * 4)
        if len(native_data) != count * 4 or len(candidate_data) != count * 4:
            raise ValueError(f"truncated switch table at native {native_table:#x}")
        expected_offsets = set(range(0, count * 4, 4))
        if (highlow_offsets(native_image, native_table, count * 4) != expected_offsets or
                highlow_offsets(candidate_image, candidate_table, count * 4) != expected_offsets):
            raise ValueError(f"switch table {native_table:#x} HIGHLOW fields differ")
        native_entries = struct.unpack("<" + "I" * count, native_data)
        candidate_entries = struct.unpack("<" + "I" * count, candidate_data)
        mismatches = [
            (index, native_entry, candidate_entry)
            for index, (native_entry, candidate_entry) in enumerate(
                zip(native_entries, candidate_entries)
            )
            if native_entry - native_start != candidate_entry - candidate_start
        ]
        if mismatches:
            raise ValueError(
                f"switch table {native_table:#x} differs at entries {mismatches[:8]}"
            )
        print(f"switch table {native_table:#010x}: {count}/{count} destinations exact")
        total += count
    return total


def verify_native_minus_990(native_image: pefile.PE) -> None:
    base = int(native_image.OPTIONAL_HEADER.ImageBase)
    offset = native_image.get_offset_from_rva(NATIVE_MINUS_990 - base)
    observed = struct.unpack_from("<I", native_image.__data__, offset)[0]
    if observed != NATIVE_MINUS_990_BITS:
        raise ValueError(
            f"native -990.0f global changed: expected {NATIVE_MINUS_990_BITS:#010x}, "
            f"found {observed:#010x}"
        )



def load_symbol_context(receipt: dict) -> tuple[dict, dict, dict, dict, dict, int]:
    sys.path.insert(0, str(ROOT / "scripts"))
    role_spec = importlib.util.spec_from_file_location(
        "bullet_candidate_roles", ROOT / "scripts" / "verify-bullet-run-extended-candidate-roles.py"
    )
    if role_spec is None or role_spec.loader is None:
        raise ValueError("cannot load the focused call-role alias map")
    role_module = importlib.util.module_from_spec(role_spec)
    role_spec.loader.exec_module(role_module)

    functions: dict[str, int] = {}
    with (ROOT / "config" / "functions.csv").open(newline="") as stream:
        for row in csv.DictReader(stream):
            if row.get("signature") and row.get("address"):
                functions[row["signature"]] = int(row["address"], 0)

    with (ROOT / "config" / "match-units.toml").open("rb") as stream:
        units = tomllib.load(stream)["units"]
    unit_targets: dict[str, set[int]] = {}
    for unit in units.values():
        functions[unit["symbol"]] = int(unit["target_address"])
        for relocation in unit.get("relocations", []):
            unit_targets.setdefault(relocation["symbol"], set()).add(
                int(relocation["target"])
            )

    globals_by_name: dict[str, set[int]] = {}
    for filename in ("known-globals.csv", "known-symbols.csv", "reccmp-globals.csv"):
        with (ROOT / "config" / filename).open(newline="") as stream:
            for row in csv.DictReader(stream):
                name = row.get("name", "").split("::")[-1]
                address = row.get("address", "")
                if name and address:
                    globals_by_name.setdefault(name, set()).add(int(address, 0))

    map_path = ROOT / receipt["map"]
    map_symbols: dict[int, list[str]] = {}
    row_pattern = re.compile(
        r"^ *[0-9A-Fa-f]{4}:[0-9A-Fa-f]{8} +([^ ]+) +([0-9A-Fa-f]{8}) +"
    )
    for line in map_path.read_text(errors="replace").splitlines():
        match = row_pattern.match(line)
        if match:
            map_symbols.setdefault(int(match.group(2), 16), []).append(match.group(1))

    style_targets = unit_targets.get(BULLET_STYLES, set())
    if len(style_targets) != 1:
        raise ValueError(f"bullet_styles ownership is ambiguous: {style_targets}")
    return (
        functions,
        unit_targets,
        globals_by_name,
        map_symbols,
        role_module.ALIASES,
        next(iter(style_targets)),
    )


def resolve_call_targets(
    candidate_calls: dict[int, int],
    native_calls: dict[int, int],
    functions: dict[str, int],
    map_symbols: dict[int, list[str]],
    aliases: dict[str, int],
) -> dict[int, int]:
    replayed = {}
    unresolved = []
    mismatches = []
    for offset, candidate_target in candidate_calls.items():
        targets = set()
        for name in map_symbols.get(candidate_target, []):
            if name in aliases:
                targets.add(int(aliases[name]))
            if name in functions:
                targets.add(int(functions[name]))
        if len(targets) != 1:
            unresolved.append((offset, candidate_target, sorted(map_symbols.get(candidate_target, []))))
        else:
            target = next(iter(targets))
            replayed[offset] = target
            if native_calls.get(offset) != target:
                mismatches.append((offset, candidate_target, target, native_calls.get(offset)))
    if unresolved or mismatches:
        raise ValueError(
            f"direct-call target replay failed: unresolved={unresolved[:12]}, "
            f"mismatches={mismatches[:12]}"
        )
    return replayed


def native_eh_handler(native_image: pefile.PE, native_bytes: bytes) -> int:
    offset = native_bytes.find(EH_PREFIX)
    if offset < 0 or native_bytes.find(EH_PREFIX, offset + 1) >= 0:
        raise ValueError("the parent EH handler signature is not unique in the native image")
    return int(native_image.OPTIONAL_HEADER.ImageBase) + native_image.get_rva_from_offset(offset)


def resolve_float_literal(
    bits: int, candidate_image: pefile.PE, candidate_address: int,
    native_image: pefile.PE, independent_targets: set[int],
) -> int:
    """Resolve a real32 symbol without reading the native relocation operand."""
    pattern = struct.pack("<I", bits)
    candidate_base = int(candidate_image.OPTIONAL_HEADER.ImageBase)
    if candidate_image.get_data(candidate_address - candidate_base, 4) != pattern:
        raise ValueError(f"candidate real32 contents differ for {bits:#010x}")
    native_base = int(native_image.OPTIONAL_HEADER.ImageBase)
    matches = set()
    for section in native_image.sections:
        if section.Name.rstrip(b"\0") != b".rdata":
            continue
        data = section.get_data()[:section.Misc_VirtualSize]
        start = native_base + section.VirtualAddress
        matches.update(start + offset for offset in range(0, len(data) - 3, 4)
                       if data[offset:offset + 4] == pattern)
    if independent_targets:
        if not independent_targets <= matches:
            raise ValueError(f"real32 anchor content differs for {bits:#010x}")
        matches &= independent_targets
    if len(matches) != 1:
        raise ValueError(f"ambiguous native real32 {bits:#010x}: {sorted(matches)}")
    return next(iter(matches))


def initial_data(image: pefile.PE, address: int, size: int) -> tuple[bytes, bool]:
    """Read PE loader-initialized data, including the zero-filled virtual tail."""
    rva = address - int(image.OPTIONAL_HEADER.ImageBase)
    section = image.get_section_by_rva(rva)
    if section is None:
        raise ValueError(f"data address has no section: {address:#x}")
    offset = rva - section.VirtualAddress
    if offset < 0 or offset + size > section.Misc_VirtualSize:
        raise ValueError(f"data extent exceeds its section: {address:#x}, {size}")
    backed = min(size, max(0, section.SizeOfRawData - offset))
    data = image.get_data(rva, backed) if backed else b""
    if len(data) != backed:
        raise ValueError(f"truncated file-backed data: {address:#x}")
    return data + bytes(size - backed), bool(section.Characteristics & 0x80000000)


def verify_style_storage(image: pefile.PE, address: int) -> None:
    size = BULLET_STYLE_SIZE * BULLET_STYLE_COUNT
    data, writable = initial_data(image, address, size)
    if not writable or data != bytes(size):
        raise ValueError(f"bullet_styles must have zero-initialized writable storage: {address:#x}")


def materialize_style_records(
    image: pefile.PE, entry: int, limit: int, table: int, palette: int,
    memset: int, palette_values: tuple[int, ...],
    stack_probe: int | None = None, receiver: int = 0,
) -> tuple[bytes, int, collections.Counter]:
    """Model only the observed stores and copies of the two style initializers.

    This checks initialized data, not initializer code exactness. The modeled
    external calls are limited to memset and the known stack-probe ABI.
    """
    extent = BULLET_STYLE_SIZE * BULLET_STYLE_COUNT
    base = image.OPTIONAL_HEADER.ImageBase
    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    decoder.detail = True
    top = 0x70000000
    regs = {X86_REG_ESP: top, X86_REG_EBP: 0, X86_REG_ECX: receiver,
            X86_REG_ESI: 0, X86_REG_EDI: 0}
    memory: dict[int, int] = {}
    written: set[int] = set()
    counts = collections.Counter()

    def require(condition, reason):
        if not condition:
            raise ValueError(f"style initializer: {reason}")

    def addr(operand):
        mem = operand.mem
        base_value = regs[mem.base] if mem.base else 0
        index_value = regs[mem.index] if mem.index else 0
        return (mem.disp + base_value + index_value * mem.scale) & 0xffffffff

    def read(address):
        require(address % 4 == 0, f"unaligned read {address:#x}")
        if address in memory:
            return memory[address]
        if palette <= address < palette + 64:
            counts["palette"] += 1
            return palette_values[(address - palette) // 4]
        section = image.get_section_by_rva(address - base)
        require(section is not None and section.Name.rstrip(b"\0") == b".rdata",
                f"unexpected read {address:#x}")
        data = image.get_data(address - base, 4)
        require(len(data) == 4, "truncated literal")
        counts["literal"] += 1
        return struct.unpack("<I", data)[0]

    def write(address, value):
        require(address % 4 == 0, f"unaligned write {address:#x}")
        if table <= address < table + extent:
            require(address not in written, f"duplicate output word {address:#x}")
            written.add(address)
        else:
            require(top - 0x10000 <= address < top, f"unexpected write {address:#x}")
        memory[address] = value & 0xffffffff

    def get(operand):
        if operand.type == CS_OP_IMM:
            return operand.imm & 0xffffffff
        if operand.type == CS_OP_REG:
            return regs[operand.reg]
        require(operand.type == CS_OP_MEM and operand.size == 4, "unsupported read operand")
        return read(addr(operand))

    def put(operand, value):
        if operand.type == CS_OP_REG:
            regs[operand.reg] = value & 0xffffffff
        else:
            require(operand.type == CS_OP_MEM and operand.size == 4, "unsupported write operand")
            write(addr(operand), value)

    reached_ret = False
    length = 0
    for instruction in decoder.disasm(image.get_data(entry - base, limit), entry):
        require(instruction.address == entry + length, "noncontiguous instruction")
        length += instruction.size
        op, operands = instruction.mnemonic, instruction.operands
        counts["instructions"] += 1
        if op in ("mov", "movss"):
            put(operands[0], get(operands[1]))
        elif op == "lea":
            put(operands[0], addr(operands[1]))
        elif op == "push":
            value = get(operands[0])
            regs[X86_REG_ESP] -= 4
            write(regs[X86_REG_ESP], value)
        elif op == "pop":
            put(operands[0], read(regs[X86_REG_ESP]))
            regs[X86_REG_ESP] += 4
        elif op == "imul":
            require(len(operands) == 3, "unexpected imul form")
            put(operands[0], get(operands[1]) * get(operands[2]))
        elif op == "shl":
            put(operands[0], get(operands[0]) << get(operands[1]))
        elif op == "xor":
            require(operands[0].type == operands[1].type == CS_OP_REG and
                    operands[0].reg == operands[1].reg, "unexpected xor form")
            put(operands[0], 0)
        elif op == "add":
            put(operands[0], get(operands[0]) + get(operands[1]))
        elif op == "call":
            require(operands[0].type == CS_OP_IMM, "indirect call")
            target = operands[0].imm
            if target == memset:
                sp = regs[X86_REG_ESP]
                dst, fill, count = (read(sp + j * 4) for j in range(3))
                require(fill == 0 and 0 < count <= BULLET_STYLE_SIZE and count % 4 == 0,
                        "unexpected memset arguments")
                for address in range(dst, dst + count, 4):
                    write(address, 0)
                counts["memset"] += 1
                regs[X86_REG_EAX] = dst
                # The cdecl callee may clobber the other volatile registers.
                regs.pop(X86_REG_ECX, None)
                regs.pop(X86_REG_EDX, None)
            elif stack_probe is not None and target == stack_probe:
                count = regs[X86_REG_EAX]
                require(0 < count < 0x10000, "unexpected stack-probe size")
                regs[X86_REG_ESP] -= count
                counts["stack_probe"] += 1
            else:
                raise ValueError(f"style initializer: unexpected call {target:#x}")
        elif op == "rep movsd":
            count = regs[X86_REG_ECX]
            require(count == BULLET_STYLE_SIZE // 4, "unexpected record copy size")
            for j in range(count):
                write(regs[X86_REG_EDI] + j * 4, read(regs[X86_REG_ESI] + j * 4))
            regs[X86_REG_EDI] += 4 * count
            regs[X86_REG_ESI] += 4 * count
            regs[X86_REG_ECX] = 0
            counts["record_copy"] += 1
        elif op == "ret":
            require(not operands and regs[X86_REG_ESP] == top and regs[X86_REG_EBP] == 0,
                    "unbalanced initializer return")
            reached_ret = True
            break
        else:
            raise ValueError(f"style initializer: unsupported {op} at {instruction.address:#x}")

    require(reached_ret, "missing return")
    require(written == set(range(table, table + extent, 4)), "incomplete output")
    data = struct.pack(f"<{extent // 4}I", *(memory[a] for a in range(table, table + extent, 4)))
    return data, length, counts


def verify_initialized_styles(native, candidate, globals_by_name, map_symbols, style_base):
    """Verify palette ownership, CRT entry and all initialized BulletStyle fields."""
    native_palette, native_initializer, native_slot = 0x005AF018, 0x00401280, 0x0056C3E4
    if (globals_by_name.get("bullet_palette") != {native_palette} or
            globals_by_name.get("bullet_styles") != {style_base}):
        raise ValueError("missing independently recovered style/palette anchors")

    def owner(name, prefix=False):
        addresses = [a for a, names in map_symbols.items()
                     for symbol in names
                     if (symbol.startswith(name) if prefix else symbol == name)]
        if len(addresses) != 1:
            raise ValueError(f"ambiguous linked style initialization owner: {name}")
        return addresses[0]

    def read(image, address, size):
        return image.get_data(address - image.OPTIONAL_HEADER.ImageBase, size)

    linked_table = owner(BULLET_STYLES)
    linked_palette = owner("?bullet_palette@th20@@3PAIA")
    constructor = owner("??0BulletStyleInitializer@", prefix=True)
    receiver = owner("?initialize_bullet_styles@", prefix=True)
    wrapper = owner("??__Einitialize_bullet_styles@", prefix=True)
    slot = owner("?initialize_bullet_styles$initializer$", prefix=True)
    original = initial_data(native, native_palette, 64)
    if not original[1] or initial_data(candidate, linked_palette, 64) != original:
        raise ValueError("style palette bytes or writable storage differ")
    if highlow_offsets(native, native_palette, 64) or highlow_offsets(candidate, linked_palette, 64):
        raise ValueError("unexpected palette relocation")
    for image, address, initializer in ((native, native_slot, native_initializer),
                                        (candidate, slot, wrapper)):
        if (read(image, address, 4) != struct.pack("<I", initializer) or
                highlow_offsets(image, address, 4) != {0}):
            raise ValueError("style initializer is not registered in its CRT slot")

    # The current natural C++ initialization object has a generated wrapper
    # calling its constructor. Check both roles, not just a table-shaped blob.
    raw = read(candidate, wrapper, 16)
    if (len(raw) != 16 or raw[:4] != bytes.fromhex("558becb9") or raw[8] != 0xe8 or
            raw[13:] != bytes.fromhex("905dc3") or
            struct.unpack_from("<I", raw, 4)[0] != receiver or
            wrapper + 13 + struct.unpack_from("<i", raw, 9)[0] != constructor or
            highlow_offsets(candidate, wrapper, 16) != {4}):
        raise ValueError("linked style initializer wrapper differs")

    # The second pass substitutes palette values only in this interpreter's
    # memory model, never in the target or candidate PE. It distinguishes the
    # actual 479 palette reads from hard-coded colors that happen to agree.
    for label, colors in (
        ("native palette", struct.unpack("<16I", original[0])),
        ("alternate palette", tuple(0x12340000 + i for i in range(16))),
    ):
        expected, native_size, native_counts = materialize_style_records(
            native, native_initializer, 38669, style_base, native_palette,
            0x00544760, colors,
        )
        actual, linked_size, linked_counts = materialize_style_records(
            candidate, constructor, 0x10000, linked_table, linked_palette,
            owner("_memset"), colors, owner("__chkstk"), receiver,
        )
        if (native_size != 38669 or native_counts["instructions"] != 5126 or
                native_counts["palette"] != 479 or native_counts["memset"] != 20 or
                linked_counts["palette"] != 479 or expected != actual):
            raise ValueError(f"initialized style data differs with {label}")
        if label == "native palette" and hashlib.sha256(expected).hexdigest() != (
                "35d796ee81e65835bbaebca3c537ab39d188f3b22941a2f27abba2baf09fa56e"):
            raise ValueError("native style data differs from the independent prior audit")
        print(f"initialized styles: {len(actual)}/{len(expected)} bytes; {label}; 479 palette reads")
    print(f"style initialization body sizes: native {native_size}, linked {linked_size}; data proof only")


# Exact linked symbol spellings and complete typed extents for the parent's
# direct data dependencies. Anchors come from the independent repository ledgers.
PARENT_DATA = {
    **{f"?{name}@th20@@3MB": (4, "readonly") for name in (
        "native_selector_min", "native_990", "native_minus_990",
        "native_selector_player_lo", "native_selector_player_hi",
        "native_screen_rect_inner_width_384_56cda4", "native_screen_height_448_56d7c0",
    )},
    "?bullet_cancel_scripts_by_color@th20@@3PAHA": (32, "writable"),
    "?script_random@th20@@3UGameRandom@1@A": (28, "zero_bss"),
    "?process_sound@th20@@3USoundInf@1@A": (0x57e8, "zero_bss"),
    "?native_zero_position@th20@@3UVector3@1@B": (12, "zero_vector"),
}


def verify_parent_data(native, candidate, unit_targets, globals_by_name, map_symbols):
    bindings = {}
    for symbol, (size, storage) in PARENT_DATA.items():
        short_name = symbol.split("@", 1)[0][1:]
        anchors = set(unit_targets.get(symbol, set())) | globals_by_name.get(short_name, set())
        linked = [address for address, names in map_symbols.items() if symbol in names]
        if len(anchors) != 1 or len(linked) != 1:
            raise ValueError(f"ambiguous direct data owner {symbol}: native={anchors}, linked={linked}")
        n, c = next(iter(anchors)), linked[0]
        original, native_writable = initial_data(native, n, size)
        observed, candidate_writable = initial_data(candidate, c, size)
        if original != observed:
            raise ValueError(f"direct data contents differ: {short_name}")
        if storage == "readonly" and (native_writable or candidate_writable):
            raise ValueError(f"expected read-only float storage: {short_name}")
        if storage in ("writable", "zero_bss") and not (native_writable and candidate_writable):
            raise ValueError(f"expected writable data storage: {short_name}")
        if storage in ("zero_bss", "zero_vector") and original != bytes(size):
            raise ValueError(f"expected zero-initialized data: {short_name}")
        if storage == "zero_vector" and (native_writable or candidate_writable):
            raise ValueError("expected read-only zero vector storage: native_zero_position")
        bindings[c] = n
    if len(bindings) != len(PARENT_DATA):
        raise ValueError("distinct direct data symbols unexpectedly share linked storage")
    print("direct data: 7/7 float values, 32/32 cancel table bytes, 12/12 read-only zero vector bytes and pre-constructor BSS contents match")
    return bindings


def verify_timer_clock_data(native, candidate, unit_targets, globals_by_name, map_symbols):
    """Replay the real pointer slot used by Timer, not a guessed scalar clock."""
    pointer = "?timer_clock_sources@th20@@3PAPAUClockScalar@1@A"
    clock = "?default_timer_clock@th20@@3UClockScalar@1@A"
    native_pointer, native_clock = 0x005AEFE0, 0x005AEFE4
    if unit_targets.get(pointer) != {native_pointer} or globals_by_name.get("default_timer_clock") != {native_clock}:
        raise ValueError("timer clock native ownership differs")
    linked = {name: [a for a, names in map_symbols.items() if name in names]
              for name in (pointer, clock)}
    if any(len(addresses) != 1 for addresses in linked.values()):
        raise ValueError("missing or ambiguous timer clock owner")
    for image, p, c in ((native, native_pointer, native_clock),
                        (candidate, linked[pointer][0], linked[clock][0])):
        if initial_data(image, p, 4) != (struct.pack("<I", c), True):
            raise ValueError("timer clock pointer does not reference its writable clock owner")
        if initial_data(image, c, 4) != (struct.pack("<f", 1.0), True):
            raise ValueError("timer clock initial value or storage differs")
        if highlow_offsets(image, p, 4) != {0} or highlow_offsets(image, c, 4):
            raise ValueError("timer clock relocation fields differ")
    print("timer clock data: 8/8 bytes after pointer replay; independent objects")


def verify_sound_cooldown_table(native, candidate, unit_targets, map_symbols):
    """Verify the actual sound data used through the parent's request_effect calls."""
    symbol = "?sound_effect_definitions@th20@@3PAUSoundEffectDefinition@1@A"
    request = "?request_effect@SoundInf@th20@@QAEXHH@Z"
    # The independent native channel lookup starts at this aligned record
    # base. The request queue accesses the signed short at +0xA.
    native_table = 0x005AE6E8
    native_queue = 0x00426D70
    size = 90 * 20
    if unit_targets.get(symbol) != {native_table}:
        raise ValueError("sound definition table must retain its true native base")
    addresses = {name: [a for a, names in map_symbols.items() if name in names]
                 for name in (symbol, request)}
    if any(len(values) != 1 for values in addresses.values()):
        raise ValueError("missing or ambiguous linked sound table/queue owner")
    linked_table, linked_queue = addresses[symbol][0], addresses[request][0]
    if native_table % 4 or linked_table % 4:
        raise ValueError("sound definition table is misaligned")
    original = initial_data(native, native_table, size)
    observed = initial_data(candidate, linked_table, size)
    if not original[1] or observed != original:
        raise ValueError("sound definition table bytes or writable storage differ")
    if highlow_offsets(native, native_table, size) or highlow_offsets(candidate, linked_table, size):
        raise ValueError("unexpected relocation within the sound definition records")
    for image, queue, table in ((native, native_queue, native_table),
                                (candidate, linked_queue, linked_table)):
        if highlow_offsets(image, queue, 320) != {0x10}:
            raise ValueError("unexpected sound queue HIGHLOW fields")
        operand = image.get_data(queue + 0x10 - image.OPTIONAL_HEADER.ImageBase, 4)
        if struct.unpack("<I", operand)[0] != table + 0xA:
            raise ValueError("sound queue must reference the real cooldown member")
    print("sound cooldown data: 1800/1800 bytes; true base +0xA in both queue bodies")


def verify_parent_startup(native, candidate, functions, unit_targets, globals_by_name, map_symbols):
    """Check the real startup contributions for the parent's RNG and lock state."""
    def linked(symbol):
        addresses = [a for a, names in map_symbols.items() if symbol in names]
        if len(addresses) != 1:
            raise ValueError(f"missing or ambiguous startup owner: {symbol}")
        return addresses[0]

    def read(image, address, length):
        data = image.get_data(address - image.OPTIONAL_HEADER.ImageBase, length)
        if len(data) != length:
            raise ValueError(f"truncated startup data at {address:#x}")
        return data

    slots = []
    for name, data_symbol, native_data, data_size, ctor_symbol, native_ctor, native_entry, native_slot, size, absolute in (
        ("script_random", "?script_random@th20@@3UGameRandom@1@A", 0x005BA4A8, 28,
         "??0GameRandom@th20@@QAE@I@Z", 0x00422C50, 0x00401120, 0x0056C3BC, 18, 6),
        ("progress_random", "?progress_random@th20@@3UGameRandom@1@A", 0x005BA4C4, 28,
         "??0GameRandom@th20@@QAE@I@Z", 0x00422C50, 0x00401100, 0x0056C3C0, 18, 6),
        ("process_locks", "?process_locks@th20@@3VLockRegistry@1@A", 0x005C0240, 0x438,
         "??0LockRegistry@th20@@QAE@XZ", 0x00452E00, 0x00401240, 0x0056C3D8, 16, 4),
    ):
        if (unit_targets.get(data_symbol) != {native_data} or
                globals_by_name.get(name) != {native_data} or functions.get(ctor_symbol) != native_ctor):
            raise ValueError(f"native startup ownership differs: {name}")
        data = linked(data_symbol)
        ctor = linked(ctor_symbol)
        entry = linked(f"??__E{name}@th20@@YAXXZ")
        slot = linked(f"?{name}$initializer$@th20@@3P6AXXZA")
        slots.append((native_slot, slot))
        relative = absolute + 5
        original = read(native, native_entry, size)
        observed = bytearray(read(candidate, entry, size))
        for image, address, target, obj, initializer, registration, body in (
            (native, native_entry, native_ctor, native_data, native_entry, native_slot, original),
            (candidate, entry, ctor, data, entry, slot, observed),
        ):
            if (initial_data(image, obj, data_size) != (bytes(data_size), True) or
                    highlow_offsets(image, obj, data_size)):
                raise ValueError(f"startup storage differs: {name}")
            if (read(image, registration, 4) != struct.pack("<I", initializer) or
                    highlow_offsets(image, registration, 4) != {0}):
                raise ValueError(f"startup CRT slot differs: {name}")
            if (highlow_offsets(image, address, size) != {absolute} or
                    struct.unpack_from("<I", body, absolute)[0] != obj or
                    body[relative - 1] != 0xe8 or
                    address + relative + 4 + struct.unpack_from("<i", body, relative)[0] != target):
                raise ValueError(f"startup constructor binding differs: {name}")
        struct.pack_into("<I", observed, absolute, native_data)
        struct.pack_into("<i", observed, relative, native_ctor - (native_entry + relative + 4))
        if original != observed:
            raise ValueError(f"startup initializer bytes differ: {name}")
    if not all(a[0] < b[0] and a[1] < b[1] for a, b in zip(slots, slots[1:])):
        raise ValueError("random stream and lock registry CRT order differs")
    print("parent startup: 52/52 initializer bytes, 12/12 CRT slot bytes; RNG/lock relative order matches")


def verify_linked_laser_factory(native, candidate, unit_targets, globals_by_name, map_symbols):
    """Replay the existing exact factory unit in the actual parent link context."""
    unit = tomllib.loads((ROOT / "config/match-units.toml").read_text())["units"]["laser_controller_create_laser"]
    native_start, size = unit["target_address"], unit["compare_size"]
    if (native_start, unit["size"], size) != (0x004D47F0, 474, 492):
        raise ValueError("unexpected native laser factory extent")

    def linked(symbol):
        addresses = [a for a, names in map_symbols.items() if symbol in names]
        if len(addresses) != 1:
            raise ValueError(f"missing or ambiguous laser factory owner: {symbol}")
        return addresses[0]

    def read(image, address, length):
        data = image.get_data(address - image.OPTIONAL_HEADER.ImageBase, length)
        if len(data) != length:
            raise ValueError(f"truncated laser factory data at {address:#x}")
        return data

    allocator = "?process_allocator@th20@@3PAVDiagnosticAllocator@1@A"
    native_allocator = 0x005B8894
    if (unit_targets.get(allocator) != {native_allocator} or
            globals_by_name.get("process_allocator") != {native_allocator}):
        raise ValueError("laser allocator pointer ownership differs")
    linked_allocator = linked(allocator)
    for image, address in ((native, native_allocator), (candidate, linked_allocator)):
        if initial_data(image, address, 4) != (bytes(4), True) or highlow_offsets(image, address, 4):
            raise ValueError("laser allocator pointer must be writable null storage before startup")

    candidate_start = linked(unit["symbol"])
    original = read(native, native_start, size)
    observed = bytearray(read(candidate, candidate_start, size))
    relocations = unit["relocations"]
    absolute = {r["offset"] for r in relocations if r["type"] == "DIR32"}
    relative = {r["offset"] - 1 for r in relocations if r["type"] == "REL32"}
    if (len(absolute) != 13 or len(relative) != 8 or
            highlow_offsets(native, native_start, size) != absolute or
            highlow_offsets(candidate, candidate_start, size) != absolute):
        raise ValueError("laser factory HIGHLOW fields differ")
    # Indirect virtual initialization calls are part of the ordinary bytes;
    # only the eight direct E8 fields are relocated.
    for image, start, body in ((native, native_start, original),
                                (candidate, candidate_start, observed)):
        decoder = Cs(CS_ARCH_X86, CS_MODE_32)
        calls = {i.address - start for i in decoder.disasm(bytes(body[:unit["size"]]), start)
                 if i.mnemonic == "call" and i.size == 5 and i.bytes[0] == 0xe8}
        if calls != relative:
            raise ValueError("laser factory direct-call offsets differ")

    strings = 0
    for relocation in relocations:
        offset, symbol, target = (relocation[k] for k in ("offset", "symbol", "target"))
        if relocation["type"] == "REL32":
            old_target = native_start + offset + 4 + struct.unpack_from("<i", original, offset)[0]
            new_target = candidate_start + offset + 4 + struct.unpack_from("<i", observed, offset)[0]
            if old_target != target or new_target != linked(symbol):
                raise ValueError(f"laser factory call owner differs at +{offset:#x}")
            struct.pack_into("<i", observed, offset, target - (native_start + offset + 4))
        elif relocation["type"] == "DIR32":
            old_target = struct.unpack_from("<I", original, offset)[0]
            new_target = struct.unpack_from("<I", observed, offset)[0]
            if old_target != target:
                raise ValueError(f"laser factory native operand differs at +{offset:#x}")
            if symbol.startswith("$LN"):
                expected = candidate_start + target - native_start
            elif symbol.startswith("$SG"):
                # Compare complete NUL-terminated literals, not merely their
                # four-byte addresses. The native anchors are in the old unit.
                text = native.get_string_at_rva(target - native.OPTIONAL_HEADER.ImageBase)
                if not text or read(candidate, new_target, len(text) + 1) != text + b"\0":
                    raise ValueError(f"laser factory diagnostic string differs at +{offset:#x}")
                expected = new_target
                strings += 1
            else:
                expected = linked(symbol)
            if new_target != expected:
                raise ValueError(f"laser factory data owner differs at +{offset:#x}")
            struct.pack_into("<I", observed, offset, target)
        else:
            raise ValueError("unsupported laser factory relocation")
    if strings != 4 or observed != original:
        raise ValueError("linked laser factory contribution differs")
    print("linked laser factory: 492/492 bytes; 13 HIGHLOW, 8 REL32, 4 strings; allocator initially null")


def verify_linked_cancel_handles(native, candidate, map_symbols):
    """Check the actual cancellation caller and its two handle accessors."""
    units = tomllib.loads((ROOT / "config/match-units.toml").read_text())["units"]

    def linked(symbol):
        addresses = [a for a, names in map_symbols.items() if symbol in names]
        if len(addresses) != 1:
            raise ValueError(f"missing or ambiguous cancellation owner: {symbol}")
        return addresses[0]

    def read(image, address, length):
        body = image.get_data(address - image.OPTIONAL_HEADER.ImageBase, length)
        if len(body) != length:
            raise ValueError(f"truncated cancellation body at {address:#x}")
        return body

    # The original array subscript is folded with Vector3's four-byte element
    # accessor; the linked array specialization must implement that same body.
    subscript = "??A?$array@UAnimationHandle@th20@@$0HNB@@std@@QAEAAUAnimationHandle@th20@@I@Z"
    subscript_start = linked(subscript)
    if (read(native, 0x00414580, 22) != read(candidate, subscript_start, 22) or
            highlow_offsets(native, 0x00414580, 22) or
            highlow_offsets(candidate, subscript_start, 22)):
        raise ValueError("linked cancellation array subscript differs")

    caller = units["bullet_cancel"]
    native_start = caller["target_address"]
    candidate_start = linked(caller["symbol"])
    native_body = read(native, native_start, caller["size"])
    candidate_body = read(candidate, candidate_start, caller["size"])

    for unit_name, caller_offset in (("bullet_store_cancel_handle", 0xF0),
                                     ("bullet_get_cancel_handle", 0x12C)):
        unit = units[unit_name]
        original_start, size = unit["target_address"], unit["size"]
        actual_start = linked(unit["symbol"])
        original = read(native, original_start, size)
        actual = bytearray(read(candidate, actual_start, size))
        for body, start, target in ((native_body, native_start, original_start),
                                    (candidate_body, candidate_start, actual_start)):
            if (body[caller_offset - 1] != 0xE8 or
                    start + caller_offset + 4 + struct.unpack_from("<i", body, caller_offset)[0] != target):
                raise ValueError(f"{unit_name}: cancellation caller target differs")
        relocation = unit["relocations"]
        if relocation != [{"offset": 0x1C, "type": "REL32", "symbol": subscript,
                           "target": 0x00414580}]:
            raise ValueError(f"{unit_name}: unexpected relocation roles")
        if (direct_call_targets(original, original_start) != {0x1B: 0x00414580} or
                direct_call_targets(actual, actual_start) != {0x1B: subscript_start} or
                highlow_offsets(native, original_start, size) or
                highlow_offsets(candidate, actual_start, size)):
            raise ValueError(f"{unit_name}: linked array call differs")
        struct.pack_into("<i", actual, 0x1C, 0x00414580 - (original_start + 0x20))
        if actual != original:
            raise ValueError(f"{unit_name}: linked body differs")
    print("linked cancellation handles: 91/91 accessor bytes, 22/22 array subscript bytes; both actual caller targets match")



def verify_linked_animation_vm(native, candidate, map_symbols, receipt):
    """Replay the actual VM contribution using its independently anchored COFF relocations."""
    units = tomllib.loads((ROOT / "config/match-units.toml").read_text())["units"]
    view = units["native_view_index_owner_set"]
    event = units["card_hud_animation_vm_event_34"]
    vm = units["animation_update_vm_39470"]

    def linked(symbol):
        addresses = [a for a, names in map_symbols.items() if symbol in names]
        if len(addresses) != 1:
            raise ValueError(f"missing or ambiguous VM owner: {symbol}")
        return addresses[0]

    def read(image, address, length):
        data = image.get_data(address - image.OPTIONAL_HEADER.ImageBase, length)
        if len(data) != length:
            raise ValueError(f"truncated VM chain body at {address:#x}")
        return data

    starts = {u["symbol"]: linked(u["symbol"]) for u in (view, event, vm)}
    native_starts = {u["symbol"]: u["target_address"] for u in (view, event, vm)}
    edges = 0
    for caller in (units["bullet_cancel"], units["bullet_emitter_whole_3735"], event):
        ns, cs = caller["target_address"], linked(caller["symbol"])
        a, b = read(native, ns, caller["size"]), read(candidate, cs, caller["size"])
        for r in caller["relocations"]:
            symbol, offset = r["symbol"], r["offset"]
            if symbol not in starts:
                continue
            if r["type"] != "REL32" or r["target"] != native_starts[symbol]:
                raise ValueError("unexpected VM chain relocation role")
            for body, start, dest in ((a, ns, r["target"]), (b, cs, starts[symbol])):
                if (body[offset - 1] != 0xE8 or
                        start + offset + 4 + struct.unpack_from("<i", body, offset)[0] != dest):
                    raise ValueError(f"VM chain call target differs: {caller['symbol']} +{offset:#x}")
            edges += 1
    if edges != 5:
        raise ValueError(f"unexpected view/event/VM chain edge count: {edges}")

    for unit in (view, event):
        ns, cs, size = unit["target_address"], starts[unit["symbol"]], unit["size"]
        original, actual = read(native, ns, size), bytearray(read(candidate, cs, size))
        if highlow_offsets(native, ns, size) or highlow_offsets(candidate, cs, size):
            raise ValueError("unexpected HIGHLOW in linked view/event")
        for r in unit["relocations"]:
            struct.pack_into("<i", actual, r["offset"], r["target"] - ns - r["offset"] - 4)
        if actual != original:
            raise ValueError(f"linked view/event body differs: {unit['symbol']}")
    print("linked view/event: 59/59 bytes, 5 actual cancellation/emission/VM call edges match")

    verify_linked_coff_contribution(native, candidate, map_symbols, receipt, vm, "VM")


def verify_linked_coff_contribution(native, candidate, map_symbols, receipt, unit, label):
    """Replay a receipt-bound ordinary COFF body and all its owned contributions."""
    def linked(symbol):
        addresses = [a for a, names in map_symbols.items() if symbol in names]
        if len(addresses) != 1:
            raise ValueError(f"missing or ambiguous linked COFF owner: {symbol}")
        return addresses[0]

    def read(image, address, length):
        data = image.get_data(address - image.OPTIONAL_HEADER.ImageBase, length)
        if len(data) != length:
            raise ValueError(f"truncated linked COFF contribution at {address:#x}")
        return data

    ns, cs, size = unit["target_address"], linked(unit["symbol"]), unit.get("compare_size", unit["size"])
    original, actual = read(native, ns, size), read(candidate, cs, size)
    relocations = unit["relocations"]
    absolute = {r["offset"] for r in relocations if r["type"] == "DIR32"}
    if highlow_offsets(native, ns, size) != absolute or highlow_offsets(candidate, cs, size) != absolute:
        raise ValueError("linked COFF HIGHLOW offsets differ")
    mask = {i for r in relocations for i in range(r["offset"], r["offset"] + 4)}
    if any(a != b for i, (a, b) in enumerate(zip(original, actual)) if i not in mask):
        raise ValueError("linked COFF non-relocation bytes differ")

    # The compiler's original relocation addends are independent of the
    # native and linked fields being compared. Never solve an addend from
    # the native address under comparison.
    deps = [d for d in receipt["dependencies"] if d["provider"] == unit["object"]]
    if len(deps) != 1:
        raise ValueError("missing actual linked COFF COFF input")
    spec = importlib.util.spec_from_file_location(
        "linked_coff", ROOT / "scripts" / "compare-coff-function.py")
    coff = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(coff)
    code, records = coff.object_function(ROOT / deps[0]["path"], unit["symbol"], size)
    by_offset = {r["offset"]: r for r in records}
    if len(records) != len(relocations) or set(by_offset) != {r["offset"] for r in relocations}:
        raise ValueError("linked COFF COFF relocation extent differs")
    if any(a != b for i, (a, b) in enumerate(zip(code, actual)) if i not in mask):
        raise ValueError("linked COFF ordinary bytes differ from the actual input object")

    internal = mapped = 0
    replayed = bytearray(actual)
    for r in relocations:
        off, sym, target = r["offset"], r["symbol"], r["target"]
        co = by_offset[off]
        if co["type"] != r["type"]:
            raise ValueError(f"linked COFF COFF relocation kind differs at +{off:#x}")
        addend = co["addend"]
        if sym.startswith("$LN"):
            delta = co["section_delta"]
            if (not coff.numbered_label(co["symbol"], "$LN") or delta is None or
                    target != ns + delta or not 0 <= delta < size):
                raise ValueError(f"linked COFF internal anchor differs at +{off:#x}")
            linked_target = cs + delta
            internal += 1
        else:
            if co["symbol"] != sym:
                raise ValueError(f"linked COFF COFF symbol differs at +{off:#x}")
            linked_target = linked(sym)
            mapped += 1
        old = (target + addend) & 0xffffffff
        new = (linked_target + addend) & 0xffffffff
        if r["type"] == "REL32":
            old = (old - ns - off - 4) & 0xffffffff
            new = (new - cs - off - 4) & 0xffffffff
        elif r["type"] != "DIR32":
            raise ValueError(f"unexpected VM relocation kind at +{off:#x}")
        if (struct.unpack_from("<I", original, off)[0] != old or
                struct.unpack_from("<I", actual, off)[0] != new):
            raise ValueError(f"linked COFF relocation target differs at +{off:#x}: {sym}")
        struct.pack_into("<I", replayed, off, old)
    if replayed != original:
        raise ValueError("complete linked COFF contribution differs after replay")
    print(f"linked {label}: {size}/{size} bytes after replay; {internal} internal and "
          f"{mapped} external relocation roles verified with actual COFF addends; "
          f"{len(absolute)} HIGHLOW offsets")



def verify_linked_animation_draw(native, candidate, map_symbols, receipt):
    units = tomllib.loads((ROOT / "config/match-units.toml").read_text())["units"]
    verify_linked_coff_contribution(native, candidate, map_symbols, receipt,
                                    units["animation_draw_boss_5993"], "Animation draw")
    verify_linked_coff_contribution(native, candidate, map_symbols, receipt,
                                    units["bullet_controller_draw_groups"], "Bullet six-group draw")
    verify_linked_coff_contribution(native, candidate, map_symbols, receipt,
                                    units["window_state_constructor"], "WindowState constructor")
    verify_linked_coff_contribution(native, candidate, map_symbols, receipt,
                                    units["animation_renderer_classification_action_806"], "Renderer layer classification")
    verify_linked_coff_contribution(native, candidate, map_symbols, receipt,
                                    units["graphics_set_render_state"], "Graphics render-state setter")
    verify_linked_coff_contribution(native, candidate, map_symbols, receipt,
                                    units["animation_draw_queue_flush_192"], "Animation draw queue flush")

    def linked(symbol):
        addresses = [a for a, names in map_symbols.items() if symbol in names]
        if len(addresses) != 1:
            raise ValueError(f"missing or ambiguous WindowState owner: {symbol}")
        return addresses[0]

    def read(image, address, size):
        return image.get_data(address - image.OPTIONAL_HEADER.ImageBase, size)

    obj = linked("?window_state@th20@@3UWindowState@1@A")
    ctor = linked("??0WindowState@th20@@QAE@XZ")
    init = linked("??__Ewindow_state@th20@@YAXXZ")
    slot = linked("?window_state$initializer$@th20@@3P6AXXZA")
    for image, address in ((native, 0x005B6758), (candidate, obj)):
        if (initial_data(image, address, 0x2138) != (bytes(0x2138), True) or
                highlow_offsets(image, address, 0x2138)):
            raise ValueError("WindowState storage differs before initialization")
    for image, address, entry in ((native, 0x0056C3AC, 0x00401090), (candidate, slot, init)):
        if (read(image, address, 4) != struct.pack("<I", entry) or
                highlow_offsets(image, address, 4) != {0}):
            raise ValueError("WindowState CRT registration differs")
    a = read(native, 0x00401090, 31)
    b = bytearray(read(candidate, init, 16))
    if (direct_call_targets(a, 0x00401090) != {13: 0x0040C080, 23: 0x00418AC0} or
            highlow_offsets(native, 0x00401090, 31) != {9, 19} or
            struct.unpack_from("<I", a, 4)[0] != 0x2138 or
            struct.unpack_from("<I", a, 9)[0] != 0x005B6758 or
            struct.unpack_from("<I", a, 19)[0] != 0x005B6758):
        raise ValueError("native WindowState clear and constructor roles differ")
    if (direct_call_targets(b, init) != {8: ctor} or
            highlow_offsets(candidate, init, 16) != {4} or
            struct.unpack_from("<I", b, 4)[0] != obj):
        raise ValueError("linked WindowState initializer roles differ")
    struct.pack_into("<I", b, 4, 0x005B6758)
    struct.pack_into("<i", b, 9, 0x00418AC0 - (0x00401090 + 28))
    if b != a[:3] + a[18:]:
        raise ValueError("WindowState startup differs beyond the explicit native clear")
    print("WindowState lifetime: 8504-byte zero storage, real CRT/constructor binding; "
          "startup 16 vs native 31 bytes (explicit clear not emitted)")


def verify_graphics_lifetime(native, candidate, map_symbols):
    """Bind the actual static Graphics object, constructor and exit callback."""
    def linked(symbol):
        matches = [a for a, names in map_symbols.items() if symbol in names]
        if len(matches) != 1:
            raise ValueError(f"missing or ambiguous Graphics owner: {symbol}")
        return matches[0]

    def read(image, start, size):
        return image.get_data(start - image.OPTIONAL_HEADER.ImageBase, size)

    obj = linked("?process_graphics@th20@@3UGraphics@1@A")
    ctor = linked("??0Graphics@th20@@QAE@XZ")
    dtor = linked("??1Graphics@th20@@QAE@XZ")
    worker = linked("??1Worker@th20@@QAE@XZ")
    init = linked("??__Eprocess_graphics@th20@@YAXXZ")
    fini = linked("??__Fprocess_graphics@th20@@YAXXZ")
    slot = linked("?process_graphics$initializer$@th20@@3P6AXXZA")
    atexit = linked("_atexit")
    for image, address in ((native, 0x005C4D40), (candidate, obj)):
        if (initial_data(image, address, 0xde8) != (bytes(0xde8), True) or
                highlow_offsets(image, address, 0xde8)):
            raise ValueError("Graphics storage differs before initialization")
    for image, address, entry in ((native, 0x0056C3F4, 0x0040AA10), (candidate, slot, init)):
        if (read(image, address, 4) != struct.pack("<I", entry) or
                highlow_offsets(image, address, 4) != {0}):
            raise ValueError("Graphics CRT registration differs")
    original = read(native, 0x0040AA10, 43)
    observed = read(candidate, init, 28)
    if (original[:4] != bytes.fromhex("558bec68") or
            struct.unpack_from("<I", original, 4)[0] != 0xde8 or
            struct.unpack_from("<I", original, 9)[0] != 0x005C4D40 or
            direct_call_targets(original, 0x0040AA10) !=
            {13: 0x0040C080, 23: 0x004D8990, 33: 0x005429D9} or
            highlow_offsets(native, 0x0040AA10, 43) != {9, 19, 29}):
        raise ValueError("native Graphics zero/construct/register roles differ")
    if (direct_call_targets(observed, init) != {8: ctor, 18: atexit} or
            highlow_offsets(candidate, init, 28) != {4, 14} or
            struct.unpack_from("<I", observed, 4)[0] != obj or
            struct.unpack_from("<I", observed, 14)[0] != fini):
        raise ValueError("linked Graphics constructor or exit registration differs")
    normalized = bytearray(observed)
    struct.pack_into("<I", normalized, 4, 0x005C4D40)
    struct.pack_into("<i", normalized, 9, 0x004D8990 - (0x0040AA10 + 28))
    struct.pack_into("<I", normalized, 14, 0x0056B3F0)
    struct.pack_into("<i", normalized, 19, 0x005429D9 - (0x0040AA10 + 38))
    if bytes(normalized) != original[:3] + original[18:]:
        raise ValueError("Graphics initializer differs beyond the explicit native clear")
    for image, entry, target, storage in ((native, 0x0056B3F0, 0x004D8DA0, 0x005C4D40),
                                           (candidate, fini, dtor, obj)):
        body = read(image, entry, 16)
        if (body[:4] != bytes.fromhex("558becb9") or body[13:] != bytes.fromhex("905dc3") or
                struct.unpack_from("<I", body, 4)[0] != storage or
                direct_call_targets(body, entry) != {8: target} or
                highlow_offsets(image, entry, 16) != {4}):
            raise ValueError("Graphics exit callback differs")
    original_dtor = read(native, 0x004D8DA0, 40)
    linked_dtor = bytearray(read(candidate, dtor, 40))
    if (direct_call_targets(original_dtor, 0x004D8DA0) != {0x10: 0x0040B980, 0x1e: 0x0040B980} or
            direct_call_targets(linked_dtor, dtor) != {0x10: worker, 0x1e: worker} or
            highlow_offsets(native, 0x004D8DA0, 40) or highlow_offsets(candidate, dtor, 40)):
        raise ValueError("Graphics Worker destruction roles differ")
    for off in (0x11, 0x1f):
        struct.pack_into("<i", linked_dtor, off, 0x0040B980 - (0x004D8DA0 + off + 4))
    if linked_dtor != original_dtor:
        raise ValueError("Graphics linked destructor differs")
    print("Graphics lifetime: 3560-byte zero storage, constructor and CRT/exit bindings; "
          "40/40 destructor bytes; startup 28 vs native 43 bytes (explicit clear not emitted)")




def verify_linked_bullet_draw(native, candidate, map_symbols, unit_targets, functions):
    """Replay the entire draw loop with independently identified callee/data owners."""
    def linked(symbol):
        addresses = [a for a, names in map_symbols.items() if symbol in names]
        if len(addresses) != 1:
            raise ValueError(f"missing or ambiguous Bullet draw owner: {symbol}")
        return addresses[0]

    ns, size = 0x0047DB70, 273
    cs = linked("?draw_group@BulletController@th20@@QAEHH@Z")
    a = native.get_data(ns - native.OPTIONAL_HEADER.ImageBase, size)
    b = bytearray(candidate.get_data(cs - candidate.OPTIONAL_HEADER.ImageBase, size))
    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    for body, start in ((a, ns), (b, cs)):
        ins = list(decoder.disasm(bytes(body), start))
        if (sum(i.size for i in ins) != size or
                [(i.address - start, i.op_str) for i in ins if i.mnemonic == "ret"] != [(size - 3, "4")]):
            raise ValueError("Bullet draw extent differs")
    calls = (
        (0x83, "??BAngle@th20@@QBEMXZ", 0x004292E0),
        (0x8c, "?add_angles@th20@@YAMMM@Z", 0x00438600),
        (0xa5, "?set_rotation@Animation@th20@@QAEXM@Z", 0x00450590),
        (0xe1, "?set_scale_58@Animation@th20@@QAEXMM@Z", 0x004864F0),
        (0xf4, "?draw@AnimationPoolOwner@th20@@QAEHPAVAnimation@2@@Z", 0x00443880),
    )
    if direct_call_targets(a, ns) != {off - 1: target for off, _, target in calls}:
        raise ValueError("native Bullet draw call roles differ")
    if direct_call_targets(b, cs) != {off - 1: linked(sym) for off, sym, _ in calls}:
        raise ValueError("linked Bullet draw call roles differ")
    for off, symbol, target in calls:
        if target not in unit_targets.get(symbol, ()) and functions.get(symbol) != target:
            raise ValueError(f"independent Bullet draw call anchor differs: {symbol}")
        struct.pack_into("<i", b, off, target - ns - off - 4)
    data = (
        (0x67, "?native_pi@th20@@3MB", 0x0056E0F0, False),
        (0x6f, "?native_two@th20@@3MB", 0x0056C8D0, False),
        (0xef, "?current_animation_pool@th20@@3PAUAnimationPoolOwner@1@A", 0x005C0028, True),
    )
    if highlow_offsets(native, ns, size) != {r[0] for r in data} or highlow_offsets(candidate, cs, size) != {r[0] for r in data}:
        raise ValueError("Bullet draw HIGHLOW fields differ")
    for off, symbol, target, writable in data:
        dest = linked(symbol)
        if unit_targets.get(symbol) != {target}:
            raise ValueError(f"independent Bullet draw data anchor differs: {symbol}")
        if struct.unpack_from("<I", a, off)[0] != target or struct.unpack_from("<I", b, off)[0] != dest:
            raise ValueError(f"Bullet draw data target differs: {symbol}")
        expected = initial_data(native, target, 4)
        if expected[1] != writable or initial_data(candidate, dest, 4) != expected:
            raise ValueError(f"Bullet draw data differs: {symbol}")
        struct.pack_into("<I", b, off, target)
    if b != a:
        raise ValueError("complete linked Bullet draw body differs")
    print("linked Bullet draw group: 273/273 bytes; 5 REL32 and 3 HIGHLOW fields")

def verify_linked_laser_rectangle_hits(native, candidate, map_symbols, functions, unit_targets):
    """Replay the full two derived methods and their real virtual dispatch slots."""
    def linked(symbol):
        addresses = [address for address, names in map_symbols.items() if symbol in names]
        if len(addresses) != 1:
            raise ValueError(f"missing or ambiguous rectangle owner: {symbol}")
        return addresses[0]

    def anchored(address):
        names = map_symbols.get(address, [])
        targets = {target for name in names for target in unit_targets.get(name, ())}
        targets.update(functions[name] for name in names if name in functions)
        if len(targets) != 1:
            raise ValueError(f"unbound rectangle relocation: {address:#x} {names} {targets}")
        return next(iter(targets))

    def read(image, address, size):
        result = image.get_data(address - image.OPTIONAL_HEADER.ImageBase, size)
        if len(result) != size:
            raise ValueError(f"truncated rectangle contribution at {address:#x}")
        return result

    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    for family, ns, size, expected_calls, expected_data, native_vtable in (
        ("LaserLineInf", 0x004CBFA0, 1772, 37, 36, 0x00571148),
        ("LaserInfiniteInf", 0x004CB970, 1570, 34, 29, 0x005712E8),
    ):
        symbol = f"?count_rectangle_hits@{family}@th20@@UAEHABUVector3@2@0MHHPAH@Z"
        cs = linked(symbol)
        original, actual = read(native, ns, size), read(candidate, cs, size)
        for body, start in ((original, ns), (actual, cs)):
            ins = list(decoder.disasm(body, start))
            if (not ins or sum(i.size for i in ins) != size or
                    [(i.address - start, i.op_str) for i in ins if i.mnemonic == "ret"] !=
                    [(size - 3, "0x18")]):
                raise ValueError(f"{family}: complete native return extent differs")
        native_calls = direct_call_targets(original, ns)
        linked_calls = direct_call_targets(actual, cs)
        if len(native_calls) != expected_calls or native_calls.keys() != linked_calls.keys():
            raise ValueError(f"{family}: direct call offsets differ")
        native_data = highlow_offsets(native, ns, size)
        linked_data = highlow_offsets(candidate, cs, size)
        if len(native_data) != expected_data or native_data != linked_data:
            raise ValueError(f"{family}: HIGHLOW offsets differ")

        replayed = bytearray(actual)
        for offset, address in linked_calls.items():
            target = anchored(address)
            if target != native_calls[offset]:
                raise ValueError(f"{family}: call target differs at +{offset:#x}")
            struct.pack_into("<i", replayed, offset + 1, target - (ns + offset + 5))
        for offset in linked_data:
            address = struct.unpack_from("<I", actual, offset)[0]
            target = anchored(address)
            if target != struct.unpack_from("<I", original, offset)[0]:
                raise ValueError(f"{family}: data target differs at +{offset:#x}")
            names = map_symbols[address]
            if "___security_cookie" in names:
                if not initial_data(native, target, 4)[1] or not initial_data(candidate, address, 4)[1]:
                    raise ValueError("rectangle security cookie must be writable")
            else:
                length = 16 if any(n.startswith("__xmm@") for n in names) else 4
                expected = initial_data(native, target, length)
                if expected[1] or initial_data(candidate, address, length) != expected:
                    raise ValueError(f"{family}: linked constant differs: {names}")
            struct.pack_into("<I", replayed, offset, target)
        if replayed != original:
            raise ValueError(f"{family}: complete body differs after replay")
        vtable_symbol = f"??_7{family}@th20@@6B@"
        if unit_targets.get(vtable_symbol) != {native_vtable}:
            raise ValueError(f"{family}: independent constructor vtable anchor differs")
        candidate_vtable = linked(vtable_symbol)
        for image, table, method in ((native, native_vtable, ns), (candidate, candidate_vtable, cs)):
            if (read(image, table + 0x28, 4) != struct.pack("<I", method) or
                    highlow_offsets(image, table + 0x28, 4) != {0}):
                raise ValueError(f"{family}: virtual rectangle slot differs")
        print(f"linked {family} rectangle hits: {size}/{size} bytes; "
              f"{expected_calls} REL32, {expected_data} HIGHLOW, virtual slot +0x28")


def resolve_highlow_targets(
    candidate_body: bytes,
    native_body: bytes,
    candidate_image: pefile.PE,
    native_image: pefile.PE,
    candidate_start: int,
    native_start: int,
    offsets: set[int],
    functions: dict[str, int],
    unit_targets: dict[str, set[int]],
    globals_by_name: dict[str, set[int]],
    map_symbols: dict[int, list[str]],
    style_base: int,
    eh_address: int,
) -> dict[int, int]:
    style_symbols = [address for address, names in map_symbols.items()
                     if BULLET_STYLES in names]
    if len(style_symbols) != 1:
        raise ValueError(f"linked bullet_styles symbol must have one address: {style_symbols}")
    candidate_style_base = style_symbols[0]
    verify_style_storage(native_image, style_base)
    verify_style_storage(candidate_image, candidate_style_base)
    direct_data = verify_parent_data(native_image, candidate_image, unit_targets, globals_by_name, map_symbols)
    cookie = int(native_image.DIRECTORY_ENTRY_LOAD_CONFIG.struct.SecurityCookie)
    replayed = {}
    unresolved = []
    mismatches = []

    for offset in sorted(offsets):
        candidate_target = struct.unpack_from("<I", candidate_body, offset)[0]
        native_target = struct.unpack_from("<I", native_body, offset)[0]
        names = map_symbols.get(candidate_target, [])
        expected = None
        reason = ""

        style_addend = candidate_target - candidate_style_base
        if 0 <= style_addend < BULLET_STYLE_SIZE:
            expected = style_base + style_addend
            reason = "linked bullet_styles member"
        elif candidate_target in direct_data:
            expected = direct_data[candidate_target]
            reason = "independently bound direct data owner"
        elif names:
            name = names[0]
            if name.startswith("$LN"):
                expected = native_start + (candidate_target - candidate_start)
                reason = "local label/table"
            elif name.startswith("__ehhandler$"):
                expected = eh_address
                reason = "function EH handler"
            elif name == "___security_cookie":
                expected = cookie
                reason = "native PE security cookie"
            elif name.startswith("__real@"):
                bits = int(name.split("@", 1)[1], 16)
                expected = resolve_float_literal(
                    bits, candidate_image, candidate_target, native_image,
                    unit_targets.get(name, set()),
                )
                reason = "independently located float literal"
            elif name in functions:
                expected = functions[name]
                reason = "function symbol"

        if expected is None:
            unresolved.append((offset, candidate_target, names, native_target))
        elif expected != native_target:
            mismatches.append((offset, candidate_target, expected, native_target, reason))
        else:
            replayed[offset] = expected

    if unresolved or mismatches:
        raise ValueError(
            f"HIGHLOW target replay failed: unresolved={unresolved[:12]}, "
            f"mismatches={mismatches[:12]}"
        )
    return replayed


def verify_eh_contribution(
    native: pefile.PE,
    candidate: pefile.PE,
    native_handler: int,
    functions: dict[str, int],
    unit_targets: dict[str, set[int]],
    map_symbols: dict[int, list[str]],
    aliases: dict[str, int],
) -> None:
    """Replay the parent's compiler-generated EH3 handler, state table and cleanup code."""
    symbol = SYMBOL.decode("ascii")

    def linked(name: str) -> int:
        addresses = [address for address, names in map_symbols.items() if name in names]
        if len(addresses) != 1:
            raise ValueError(f"EH symbol {name} has ambiguous linked addresses: {addresses}")
        return addresses[0]

    def external(name: str) -> tuple[int, int]:
        targets = set(unit_targets.get(name, set()))
        for bindings in (functions, aliases):
            if name in bindings:
                targets.add(bindings[name])
        if len(targets) != 1:
            raise ValueError(f"EH external {name} has ambiguous native anchors: {targets}")
        return next(iter(targets)), linked(name)

    def read(image: pefile.PE, address: int, size: int) -> bytes:
        data = image.get_data(address - image.OPTIONAL_HEADER.ImageBase, size)
        if len(data) != size:
            raise ValueError(f"truncated EH extent at {address:#x}")
        return data

    def word(image: pefile.PE, address: int) -> int:
        return struct.unpack("<I", read(image, address, 4))[0]

    def replay(
        label: str, addresses: tuple[int, int], size: int,
        absolute: dict[int, tuple[int, int]],
        relative: dict[int, tuple[int, int]],
    ) -> None:
        n, c = addresses
        original = read(native, n, size)
        result = bytearray(read(candidate, c, size))
        if highlow_offsets(native, n, size) != set(absolute) or highlow_offsets(candidate, c, size) != set(absolute):
            raise ValueError(f"{label}: unexpected HIGHLOW sites")
        for offset, (n_target, c_target) in absolute.items():
            if struct.unpack_from("<I", result, offset)[0] != c_target:
                raise ValueError(f"{label}: incorrect linked pointer at +{offset:#x}")
            struct.pack_into("<I", result, offset, n_target)
        for offset, (n_target, c_target) in relative.items():
            if result[offset - 1] not in (0xE8, 0xE9):
                raise ValueError(f"{label}: missing direct call/jump at +{offset - 1:#x}")
            if c + offset + 4 + struct.unpack_from("<i", result, offset)[0] != c_target:
                raise ValueError(f"{label}: incorrect linked branch at +{offset:#x}")
            struct.pack_into("<i", result, offset, n_target - (n + offset + 4))
        if result != original:
            raise ValueError(f"{label}: differs after independent EH relocation replay")

    candidate_handler = linked("__ehhandler$" + symbol)
    # MSVC x86 EH3 handler loads FuncInfo into EAX, then transfers to FrameHandler3.
    # Native ownership comes from this handler and its typed state table; the
    # linked side must resolve to the independently named compiler symbols.
    native_info = word(native, native_handler + 0x21)
    candidate_info = linked("__ehfuncinfo$" + symbol)
    if word(native, native_info) != 0x19930522 or word(native, native_info + 4) != 3:
        raise ValueError("unexpected native EH3 FuncInfo version/state count")
    native_table = word(native, native_info + 8)
    candidate_table = linked("__unwindtable$" + symbol)

    checker = external("@__security_check_cookie@4")
    frame_handler = external("___CxxFrameHandler3")
    replay("EH handler", (native_handler, candidate_handler), 42,
           {0x21: (native_info, candidate_info)},
           {0x12: checker, 0x1C: checker, 0x26: frame_handler})
    replay("EH3 FuncInfo", (native_info, candidate_info), 36,
           {8: (native_table, candidate_table)}, {})

    # UnwindMap entries store the previous state followed by a cleanup action.
    # The three actions correspond to the shared metadata owner and the two
    # separately constructed laser parameter objects in opcodes 13 and 27.
    actions = (
        (0, 8, "??1?$shared_ptr@UEtamaArgInf@@@std@@QAE@XZ"),
        (2, 11, "??1LaserType0Parameters@th20@@QAE@XZ"),
        (3, 11, "??1LaserType1Parameters@th20@@QAE@XZ"),
    )
    table_pointers = {}
    for state, (ordinal, size, destructor) in enumerate(actions):
        offset = state * 8 + 4
        n_action = word(native, native_table + offset)
        c_action = linked(f"__unwindfunclet${symbol}${ordinal}")
        table_pointers[offset] = (n_action, c_action)
        replay(f"EH cleanup state {state}", (n_action, c_action), size,
               {}, {size - 4: external(destructor)})
    replay("EH unwind table", (native_table, candidate_table), 24, table_pointers, {})
    print("EH contribution: 132/132 code and data bytes; 3/3 cleanup actions, 5 HIGHLOW, 6 REL32")


def verify_compile_inputs(receipt: dict) -> None:
    """Reject stale included headers or reused dependency compilation receipts."""
    sys.path.insert(0, str(ROOT / "scripts"))
    from project import attest_compiler, load_manifest, source_tree_paths, verify_build_receipt

    groups = receipt["headers"]
    if set(groups) != set(receipt["sources"]):
        raise ValueError("missing focused compile header groups")
    for group in groups.values():
        for name, digest in group.items():
            if sha256(ROOT / name) != digest:
                raise ValueError(f"focused included header changed: {name}")
    lock, _ = attest_compiler()
    units = load_manifest("match-units.toml")["units"]
    expected = {"compiler_hash": lock["files"]["bin/HostX64/x86/cl.exe"],
                "target_hash": load_manifest("target.toml")["target"]["sha256"],
                "source_paths": source_tree_paths()}
    for dependency in receipt["dependencies"]:
        path = ROOT / dependency["path"]
        if sha256(path.with_suffix(".receipt.json")) != dependency["receipt_sha256"]:
            raise ValueError(f"focused dependency receipt changed: {path}")
        owners = [u for u in units.values() if u["object"] == dependency["provider"]]
        if len({(u["source"], tuple(u["profile"])) for u in owners}) != 1:
            raise ValueError(f"ambiguous focused dependency: {path}")
        verify_build_receipt({**owners[0], "object": dependency["path"]}, **expected)


def main() -> int:
    target_manifest = tomllib.loads((ROOT / "config" / "target.toml").read_text())
    expected_target_hash = str(target_manifest["target"]["sha256"]).lower()
    if sha256(NATIVE) != expected_target_hash:
        raise ValueError("native executable hash differs from config/target.toml")

    receipt = json.loads(RECEIPT.read_text())
    inputs = [*receipt["sources"].values(), *receipt["objects"].values(),
              *receipt["dependencies"], *receipt["runtime_libraries"],
              receipt["dll"],
              {"path": receipt["map"], "sha256": receipt["map_sha256"]}]
    for artifact in inputs:
        path = ROOT / artifact["path"]
        if sha256(path) != artifact["sha256"]:
            raise ValueError(f"focused LTCG receipt is stale for {artifact['path']}")
    verify_compile_inputs(receipt)
    candidate_path = ROOT / receipt["dll"]["path"]

    native_image, native_start, native = load_body(NATIVE, TARGET_ADDRESS)
    candidate_image, candidate_start, candidate = load_body(candidate_path, None)
    native_relocs = highlow_offsets(native_image, native_start)
    candidate_relocs = highlow_offsets(candidate_image, candidate_start)
    native_calls = direct_call_targets(native, native_start)
    candidate_calls = direct_call_targets(candidate, candidate_start)
    functions, unit_targets, globals_by_name, map_symbols, aliases, style_base = (
        load_symbol_context(receipt)
    )

    if len(native_relocs) != EXPECTED_HIGHLOW or len(candidate_relocs) != EXPECTED_HIGHLOW:
        raise ValueError(
            f"expected {EXPECTED_HIGHLOW} HIGHLOW fields, got "
            f"{len(native_relocs)} native / {len(candidate_relocs)} candidate"
        )
    if native_relocs != candidate_relocs:
        raise ValueError(
            f"HIGHLOW offsets differ: native-only={sorted(native_relocs-candidate_relocs)}, "
            f"candidate-only={sorted(candidate_relocs-native_relocs)}"
        )
    if len(native_calls) != EXPECTED_CALLS or len(candidate_calls) != EXPECTED_CALLS:
        raise ValueError(
            f"expected {EXPECTED_CALLS} direct calls, got "
            f"{len(native_calls)} native / {len(candidate_calls)} candidate"
        )
    if set(native_calls) != set(candidate_calls):
        raise ValueError(
            f"direct-call offsets differ: native-only={sorted(native_calls.keys()-candidate_calls.keys())}, "
            f"candidate-only={sorted(candidate_calls.keys()-native_calls.keys())}"
        )

    extent = verify_text_extent(native_start, candidate_start, (ROOT / receipt["map"]).read_text())
    call_targets = resolve_call_targets(
        candidate_calls, native_calls, functions, map_symbols, aliases
    )
    switch_entries = verify_switch_tables(
        native_image, candidate_image, native, candidate, native_start, candidate_start
    )
    if switch_entries != sum(count for _, count in SWITCH_TABLES):
        raise ValueError(f"switch-table coverage incomplete: {switch_entries}")
    verify_native_minus_990(native_image)
    eh_address = native_eh_handler(native_image, NATIVE.read_bytes())
    highlow_targets = resolve_highlow_targets(
        candidate,
        native,
        candidate_image,
        native_image,
        candidate_start,
        native_start,
        native_relocs,
        functions,
        unit_targets,
        globals_by_name,
        map_symbols,
        style_base,
        eh_address,
    )

    replayed = bytearray(candidate)
    for offset, target in highlow_targets.items():
        struct.pack_into("<I", replayed, offset, target)
    for offset, target in call_targets.items():
        displacement = target - (native_start + offset + 5)
        if not -(1 << 31) <= displacement < (1 << 31):
            raise ValueError(f"REL32 target out of range at +{offset:#x}")
        struct.pack_into("<i", replayed, offset + 1, displacement)

    differences = [
        (offset, native[offset], replayed[offset])
        for offset in range(BODY_SIZE)
        if native[offset] != replayed[offset]
    ]
    if differences:
        preview = ", ".join(
            f"{offset:#x}:{left:02x}!={right:02x}"
            for offset, left, right in differences[:16]
        )
        raise ValueError(f"{len(differences)} bytes differ after relocation replay: {preview}")

    units = tomllib.loads((ROOT / "config/match-units.toml").read_text())["units"]
    verify_linked_coff_contribution(native_image, candidate_image, map_symbols, receipt,
                                    units["bullet_run_extended_commands"], "Bullet command interpreter")
    verify_eh_contribution(
        native_image, candidate_image, eh_address, functions, unit_targets, map_symbols, aliases,
    )
    verify_initialized_styles(native_image, candidate_image, globals_by_name, map_symbols, style_base)
    verify_sound_cooldown_table(native_image, candidate_image, unit_targets, map_symbols)
    verify_timer_clock_data(native_image, candidate_image, unit_targets, globals_by_name, map_symbols)
    verify_linked_laser_factory(native_image, candidate_image, unit_targets, globals_by_name, map_symbols)
    verify_linked_bullet_draw(native_image, candidate_image, map_symbols, unit_targets, functions)
    verify_linked_laser_rectangle_hits(native_image, candidate_image, map_symbols, functions, unit_targets)
    verify_linked_cancel_handles(native_image, candidate_image, map_symbols)
    verify_linked_animation_vm(native_image, candidate_image, map_symbols, receipt)
    verify_linked_animation_draw(native_image, candidate_image, map_symbols, receipt)
    verify_graphics_lifetime(native_image, candidate_image, map_symbols)
    verify_parent_startup(native_image, candidate_image, functions, unit_targets, globals_by_name, map_symbols)
    print(f"native/candidate body: {BODY_SIZE}/{BODY_SIZE} bytes")
    print(f"HIGHLOW targets replayed: {len(highlow_targets)}/{EXPECTED_HIGHLOW}")
    print(f"REL32 call targets replayed: {len(call_targets)}/{EXPECTED_CALLS}")
    print(f"switch-table destinations verified: {switch_entries}/53")
    print("native_minus_990: 0x0056FD74 = -990.0f (0xC4778000)")
    print(f"full body: {BODY_SIZE}/{BODY_SIZE} bytes exact after relocation replay")
    print(f"complete contiguous text contribution: {extent}/{extent} bytes (body + switch tables)")
    print("PASS: complete linked parent body and owned switch tables match after native relocation replay")
    print("Focused link diagnostics are separate from ordinary COFF ledger acceptance.")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (AssertionError, OSError, KeyError, TypeError, ValueError, struct.error) as error:
        print(f"FAIL: {error}")
        raise SystemExit(1)
