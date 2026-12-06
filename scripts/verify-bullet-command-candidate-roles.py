#!/usr/bin/env python3
"""Verify the native call-target and switch-alias frontier for the 12,140B Bullet Boss.

This is a focused compiler-convergence audit, not a parent exactness claim.
It checks a fresh natural-C++ COFF object against original-PE E8 targets and
the three original integer switch tables. It deliberately reports remaining
body/frame/relocation differences rather than crediting partial bytes.
"""
from __future__ import annotations

import argparse
from collections import Counter
import csv
import importlib.util
from pathlib import Path
import runpy
import struct
import sys
import tomllib

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = Path(__file__).resolve().parents[1]
HEAD = 0x0047DCF0
NATIVE_SIZE = 12140
SYMBOL = "?run_extended_commands@Bullet@th20@@QAEXXZ"
TABLES = ((0x00480C5C, 34), (0x00480CE4, 8), (0x00480D04, 11))

sys.path.insert(0, str(ROOT / "scripts"))
spec = importlib.util.spec_from_file_location(
    "bullet_coff_compare", ROOT / "scripts/compare-coff-function.py"
)
COFF = importlib.util.module_from_spec(spec)
assert spec.loader is not None
spec.loader.exec_module(COFF)


def symbol_targets() -> dict[str, int]:
    with (ROOT / "config/match-units.toml").open("rb") as stream:
        units = tomllib.load(stream)["units"]
    result = {str(unit["symbol"]): int(unit["target_address"]) for unit in units.values()}
    with (ROOT / "config/functions.csv").open(newline="", encoding="utf8") as stream:
        for row in csv.DictReader(stream):
            symbol = row.get("mangled_name", "")
            if symbol:
                result[symbol] = int(row["address"], 16)
    # These physical heads are folded aliases or compiler support symbols
    # whose exact source spelling is recorded in the focused reconstruction.
    result.update({
        "?get@?$_Ptr_base@UEtamaArgInf@@@std@@IBEPAUEtamaArgInf@@XZ": 0x0040C300,
        "?__autoclassinit2@?$shared_ptr@UEtamaArgInf@@@std@@QAEXI@Z": 0x0040C080,
        "??$move@AAV?$shared_ptr@UEtamaArgInf@@@std@@@std@@YA$$QAV?$shared_ptr@UEtamaArgInf@@@0@AAV10@@Z": 0x0040B280,
        "?set_start@?$Interpolation@UVector3@th20@@@th20@@QAEXABUVector3@2@@Z": 0x004393F0,
        "?laser_controller@Context@th20@@QAEPAVLaserController@2@XZ": 0x0041CA90,
        "?enemy_controller@Context@th20@@QAEPAUEnemyController@2@XZ": 0x00412730,
        "?bullet_controller@Context@th20@@QAEPAVBulletController@2@XZ": 0x0040C300,
        "?player@Context@th20@@QAEPAVPlayer@2@XZ": 0x0040FF90,
        "?at@BulletExtendedCommands@th20@@QAEAAUExtendedCommand@2@H@Z": 0x0047C680,
        "??A?$vector@UBulletCommand@th20@@V?$polymorphic_allocator@UBulletCommand@th20@@@pmr@std@@@std@@QAEAAUBulletCommand@th20@@I@Z": 0x0047C6C0,
        "?size@?$vector@UBulletCommand@th20@@V?$polymorphic_allocator@UBulletCommand@th20@@@pmr@std@@@std@@QBEIXZ": 0x00486600,
        "??BAngle@th20@@QBEMXZ": 0x004292E0,
        "?signed_unit@GameRandom@th20@@QAEMXZ": 0x004298E0,
        "?add_angles@th20@@YAMMM@Z": 0x00438600,
        "??4Angle@th20@@QAEAAU01@M@Z": 0x00452F20,
        "__allshl": 0x005432F0,
        "@__security_check_cookie@4": 0x005429EE,
    })
    return result


def native_calls(image: bytes, disassembler: Cs) -> list[tuple[int, int]]:
    body = COFF.pe_bytes_at(image, HEAD, NATIVE_SIZE)
    instructions = list(disassembler.disasm(body, HEAD))
    assert len(instructions) == 2490
    assert instructions[-1].address + instructions[-1].size == HEAD + NATIVE_SIZE
    calls = []
    for ins in instructions:
        if len(ins.bytes) == 5 and ins.bytes[0] == 0xE8:
            target = (ins.address + 5 + struct.unpack_from("<i", ins.bytes, 1)[0]) & 0xFFFFFFFF
            calls.append((ins.address, target))
    assert len(calls) == 210
    return calls


def verify_switch_tables(image: bytes, code: bytearray, relocations: list[dict[str, object]],
                        body_end: int, instructions: list) -> None:
    table_rows = sorted(
        (row for row in relocations if row["type"] == "DIR32" and int(row["offset"]) >= body_end),
        key=lambda row: int(row["offset"]),
    )
    assert len(table_rows) == 53, len(table_rows)
    instruction_offsets = {ins.address - HEAD for ins in instructions}
    cursor = 0
    for table_address, count in TABLES:
        rows = table_rows[cursor:cursor + count]
        assert len(rows) == count
        candidate_symbols = [str(row["symbol"]) for row in rows]
        candidate_targets = [row.get("section_delta") for row in rows]
        native_targets = struct.unpack(
            "<" + "I" * count, COFF.pe_bytes_at(image, table_address, count * 4)
        )
        assert all(target is not None and int(target) in instruction_offsets for target in candidate_targets)
        for left in range(count):
            for right in range(left + 1, count):
                assert (native_targets[left] == native_targets[right]) == (
                    candidate_symbols[left] == candidate_symbols[right]
                ), (hex(table_address), left, right)
        cursor += count
    assert cursor == len(table_rows)
    print("PASS all 53 native switch entries and their alias partitions: 34 + 8 + 11")


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("object", type=Path)
    args = parser.parse_args()
    object_path = args.object.resolve()
    object_path.relative_to(ROOT)
    expected_size = None
    # The current function is emitted as one COMDAT section without a
    # function auxiliary size record; the section contribution includes
    # the real compiler switch tables after RET.
    data = object_path.read_bytes()
    machine, section_count, _, symbol_offset, symbol_count, optional_size, _ = struct.unpack_from(
        "<HHIIIHH", data, 0
    )
    assert machine == 0x14C and optional_size == 0
    sections = []
    for index in range(section_count):
        fields = struct.unpack_from("<8sIIIIIIHHI", data, 20 + index * 40)
        sections.append({"size": fields[3]})
    strings_offset = symbol_offset + symbol_count * 18
    strings_size = struct.unpack_from("<I", data, strings_offset)[0]
    strings = data[strings_offset:strings_offset + strings_size]
    symbols = []
    raw_index = 0
    while raw_index < symbol_count:
        offset = symbol_offset + raw_index * 18
        raw_name, value, section_number, type_id, storage, aux_count = struct.unpack_from(
            "<8sIhHBB", data, offset
        )
        name = COFF.coff_name(raw_name, strings)
        aux = data[offset + 18:offset + 18 * (aux_count + 1)]
        symbols.append({"name": name, "value": value, "section": section_number,
                        "type": type_id, "aux_count": aux_count, "aux": aux})
        raw_index += 1 + aux_count
    matches = [row for row in symbols if row["name"] == SYMBOL and row["section"] > 0]
    assert len(matches) == 1
    symbol = matches[0]
    section = sections[int(symbol["section"]) - 1]
    if int(symbol["aux_count"]) >= 1 and len(symbol["aux"]) >= 8:
        expected_size = struct.unpack_from("<I", symbol["aux"], 4)[0]
    else:
        following = [int(row["value"]) for row in symbols
                     if row["section"] == symbol["section"] and row["type"] == 0x20
                     and int(row["value"]) > int(symbol["value"])]
        expected_size = min(following, default=int(section["size"])) - int(symbol["value"])
    code, relocations = COFF.object_function(object_path, SYMBOL, expected_size)
    disassembler = Cs(CS_ARCH_X86, CS_MODE_32)
    all_instructions = list(disassembler.disasm(bytes(code), HEAD))
    returns = [ins for ins in all_instructions if ins.mnemonic == "ret"]
    assert len(returns) == 1, [(hex(ins.address), ins.op_str) for ins in returns]
    body_end = returns[0].address - HEAD + returns[0].size
    body_instructions = list(disassembler.disasm(bytes(code[:body_end]), HEAD))
    candidate_rel32 = [row for row in relocations if row["type"] == "REL32"]
    candidate_calls = Counter()
    candidate_call_sites = []
    mapping = symbol_targets()
    unmapped = []
    for row in candidate_rel32:
        name = str(row["symbol"])
        target = mapping.get(name)
        if target is None:
            unmapped.append((int(row["offset"]), name))
        else:
            candidate_calls[target] += 1
            candidate_call_sites.append((int(row["offset"]) - 1, target))
    assert not unmapped, unmapped
    image = COFF.verified_target()
    native = native_calls(image, disassembler)
    native_counter = Counter(target for _, target in native)
    candidate_call_sites.sort()
    assert len(candidate_rel32) == len(native) == 210
    assert candidate_calls == native_counter, {
        "missing": native_counter - candidate_calls,
        "extra": candidate_calls - native_counter,
    }
    assert [target for _, target in candidate_call_sites] == [target for _, target in native], {
        "native": [(hex(site), hex(target)) for site, target in native],
        "candidate": [(hex(site), hex(target)) for site, target in candidate_call_sites],
    }
    print("PASS candidate E8 call-site order: 210/210 original target sequence")
    verify_switch_tables(image, code, relocations, body_end, body_instructions)
    source = (ROOT / "src/BulletRunExtendedCommands.cpp").read_text(encoding="utf8")
    verifier = runpy.run_path(str(ROOT / "scripts/verify-bullet-command-call-coverage.py"))
    cases = verifier["primary_switch_case_ids"](source)
    assert cases == set(range(34)), sorted(cases)
    body_dir32 = sum(row["type"] == "DIR32" and int(row["offset"]) < body_end for row in relocations)
    native_highlow = len(COFF.pe_highlow_offsets(image, HEAD, NATIVE_SIZE))
    frame = max(
        int(ins.op_str.split(",", 1)[1].strip(), 0)
        for ins in body_instructions[:32]
        if ins.mnemonic == "sub" and ins.op_str.startswith("esp,")
    )
    print("PASS natural-C++ primary opcode coverage: 34/34")
    print(f"DIAGNOSTIC body: {body_end}/12140 bytes, {len(body_instructions)}/2490 instructions")
    print(f"DIAGNOSTIC stack frame: candidate 0x{frame:X}; native 0x534")
    print(f"DIAGNOSTIC in-body DIR32: candidate {body_dir32}; native PE HIGHLOW {native_highlow}")
    print("PARENT REMAINS NONEXACT: call/table structure is verified; body bytes and relocation positions are not accepted.")


if __name__ == "__main__":
    main()
