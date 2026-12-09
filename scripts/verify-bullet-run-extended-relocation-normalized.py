#!/usr/bin/env python3
"""Compare the focused Bullet parent after masking only linked relocation fields.

This is a diagnostic byte-layout check, not canonical relocation replay or an
exactness receipt. It verifies that the pinned LTCG candidate and native
function agree byte-for-byte outside HIGHLOW base-relocation fields and the
displacements of corresponding direct E8 calls.
"""
from __future__ import annotations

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
from capstone import Cs, CS_ARCH_X86, CS_MODE_32


ROOT = Path(__file__).resolve().parents[1]
NATIVE = ROOT / "resources" / "th20.exe"
SOURCE = ROOT / "src" / "BulletRunExtendedCommands.cpp"
RECEIPT = ROOT / "build" / "bullet-run-extended-commands-ltcg" / "receipt.json"
SYMBOL = b"?run_extended_commands@Bullet@th20@@QAEXXZ"
TARGET_ADDRESS = 0x0047DCF0
BODY_SIZE = 12140
EXPECTED_CALLS = 210
EXPECTED_HIGHLOW = 38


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


def highlow_offsets(image: pefile.PE, start: int) -> set[int]:
    base = int(image.OPTIONAL_HEADER.ImageBase)
    result = set()
    for block in getattr(image, "DIRECTORY_ENTRY_BASERELOC", []):
        for entry in block.entries:
            address = int(entry.rva) + base
            if int(entry.type) == 3 and start <= address < start + BODY_SIZE:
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



def native_call_targets() -> tuple[dict[str, int], dict[int, list[str]], dict[str, int]]:
    """Resolve candidate link-map call targets back to native symbol addresses."""
    sys.path.insert(0, str(ROOT / "scripts"))
    role_spec = importlib.util.spec_from_file_location(
        "bullet_candidate_roles", ROOT / "scripts" / "verify-bullet-run-extended-candidate-roles.py"
    )
    if role_spec is None or role_spec.loader is None:
        raise ValueError("cannot load the focused call-role alias map")
    role_module = importlib.util.module_from_spec(role_spec)
    role_spec.loader.exec_module(role_module)

    functions = {}
    with (ROOT / "config" / "functions.csv").open(newline="") as stream:
        for row in csv.DictReader(stream):
            if row.get("signature") and row.get("address"):
                functions[row["signature"]] = int(row["address"], 0)
    with (ROOT / "config" / "match-units.toml").open("rb") as stream:
        units = tomllib.load(stream)["units"]
    for unit in units.values():
        functions[unit["symbol"]] = int(unit["target_address"])

    map_path = ROOT / json.loads(RECEIPT.read_text())["map"]
    by_address: dict[int, list[str]] = {}
    row_pattern = re.compile(
        r"^\s*[0-9A-Fa-f]{4}:[0-9A-Fa-f]{8}\s+(\S+)\s+([0-9A-Fa-f]{8})\s"
    )
    for line in map_path.read_text(errors="replace").splitlines():
        match = row_pattern.match(line)
        if match:
            name = match.group(1)
            address = int(match.group(2), 16)
            by_address.setdefault(address, []).append(name)

    aliases = role_module.ALIASES
    return functions, by_address, aliases


def resolve_candidate_call_targets(
    candidate_calls: dict[int, int],
    native_calls: dict[int, int],
    functions: dict[str, int],
    map_symbols: dict[int, list[str]],
    aliases: dict[str, int],
) -> None:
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
        elif native_calls.get(offset) != next(iter(targets)):
            mismatches.append((offset, candidate_target, next(iter(targets)), native_calls.get(offset)))
    if unresolved or mismatches:
        raise ValueError(
            f"direct-call target replay failed: unresolved={unresolved[:12]}, "
            f"mismatches={mismatches[:12]}"
        )

def main() -> int:
    target_manifest = tomllib.loads((ROOT / "config" / "target.toml").read_text())
    expected_target_hash = str(target_manifest["target"]["sha256"]).lower()
    if sha256(NATIVE) != expected_target_hash:
        raise ValueError("native executable hash differs from config/target.toml")

    receipt = json.loads(RECEIPT.read_text())
    if receipt["sources"]["parent"]["sha256"] != sha256(SOURCE):
        raise ValueError("focused LTCG receipt is stale for the current parent source")
    candidate_path = ROOT / receipt["dll"]["path"]
    if receipt["dll"]["sha256"] != sha256(candidate_path):
        raise ValueError("focused LTCG DLL hash differs from its receipt")

    native_image, native_start, native = load_body(NATIVE, TARGET_ADDRESS)
    candidate_image, candidate_start, candidate = load_body(candidate_path, None)
    native_relocs = highlow_offsets(native_image, native_start)
    candidate_relocs = highlow_offsets(candidate_image, candidate_start)
    native_calls = direct_call_targets(native, native_start)
    candidate_calls = direct_call_targets(candidate, candidate_start)
    functions, map_symbols, aliases = native_call_targets()
    resolve_candidate_call_targets(candidate_calls, native_calls, functions, map_symbols, aliases)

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
            f"direct-call offsets differ: native-only={sorted(native_calls-candidate_calls)}, "
            f"candidate-only={sorted(candidate_calls-native_calls)}"
        )

    masked = set()
    for offset in native_relocs:
        masked.update(range(offset, offset + 4))
    for offset in native_calls:
        if native[offset] != 0xE8 or candidate[offset] != 0xE8:
            raise ValueError(f"direct-call opcode differs at {offset:#x}")
        masked.update(range(offset + 1, offset + 5))
    if len(masked) != (EXPECTED_HIGHLOW + EXPECTED_CALLS) * 4:
        raise ValueError(f"unexpected relocation-mask size: {len(masked)} bytes")

    differences = [
        (offset, native[offset], candidate[offset])
        for offset in range(BODY_SIZE)
        if offset not in masked and native[offset] != candidate[offset]
    ]
    if differences:
        preview = ", ".join(
            f"{offset:#x}:{left:02x}!={right:02x}"
            for offset, left, right in differences[:16]
        )
        raise ValueError(
            f"{len(differences)} non-relocation byte differences remain: {preview}"
        )

    print(f"native/candidate body: {BODY_SIZE}/{BODY_SIZE} bytes")
    print(f"HIGHLOW fields: {len(native_relocs)}/{len(candidate_relocs)} at identical offsets")
    print(f"direct E8 calls: {len(native_calls)}/{len(candidate_calls)} at identical offsets and native targets")
    print(f"masked relocation bytes: {len(masked)}")
    print(f"non-relocation bytes: {BODY_SIZE-len(masked)}/{BODY_SIZE-len(masked)} exact")
    print("PASS: relocation-normalized body bytes match")
    print("DIAGNOSTIC ONLY: relocation target replay and canonical exactness remain separate gates")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (OSError, KeyError, TypeError, ValueError, struct.error) as error:
        print(f"FAIL: {error}")
        raise SystemExit(1)
