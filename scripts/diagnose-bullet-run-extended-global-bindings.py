#!/usr/bin/env python3
"""Diagnose target-global operands collapsed to the LTCG image base.

This is deliberately not an exactness oracle. It compares absolute operands
at matching instruction offsets in the native and linked parent, and reports
known native data addresses that the candidate has unresolved to ImageBase.
"""
from __future__ import annotations

import sys
from pathlib import Path

import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
from capstone.x86_const import X86_OP_IMM, X86_OP_MEM

ROOT = Path(__file__).resolve().parents[1]
NATIVE_PATH = ROOT / "resources/th20.exe"
CANDIDATE_PATH = ROOT / "build/bullet-run-extended-commands-ltcg/BulletRunExtendedCommands-ltcg.dll"
NATIVE_START = 0x0047DCF0
BODY_SIZE = 12140
EXPORT = b"?run_extended_commands@Bullet@th20@@QAEXXZ"
# Native absolute operands and xrefs identify these process/global owners.
# This is a focused unresolved-external check, not a complete data exactness oracle.
KNOWN_NATIVE_DATA = {
    0x005BA830,  # process_sound
    0x005BA4A8,  # script_random
    0x0056FC08,  # native_zero_position
    0x0056FD80,  # native_selector_min
    0x0056FD4C,  # native_990
    0x0056FD54,  # native_selector_player_lo
    0x0056FD58,  # native_selector_player_hi
}


def absolute_operands(insn, candidate_base: int, candidate_end: int) -> list[int]:
    values: list[int] = []
    for operand in insn.operands:
        if operand.type == X86_OP_IMM:
            value = operand.imm & 0xFFFFFFFF
        elif operand.type == X86_OP_MEM and operand.mem.base == 0 and operand.mem.index == 0:
            value = operand.mem.disp & 0xFFFFFFFF
        else:
            continue
        if 0x00400000 <= value < 0x00600000 or candidate_base <= value < candidate_end:
            values.append(value)
    return values


def main() -> int:
    if not NATIVE_PATH.is_file() or not CANDIDATE_PATH.is_file():
        print("missing native or focused LTCG candidate image", file=sys.stderr)
        return 2
    native = pefile.PE(str(NATIVE_PATH))
    candidate = pefile.PE(str(CANDIDATE_PATH))
    candidate_base = candidate.OPTIONAL_HEADER.ImageBase
    candidate_end = candidate_base + candidate.OPTIONAL_HEADER.SizeOfImage
    candidate_start = next(
        candidate_base + symbol.address
        for symbol in candidate.DIRECTORY_ENTRY_EXPORT.symbols
        if symbol.name == EXPORT
    )
    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    decoder.detail = True
    native_insns = list(decoder.disasm(
        native.get_data(NATIVE_START - native.OPTIONAL_HEADER.ImageBase, BODY_SIZE),
        NATIVE_START,
    ))
    candidate_insns = list(decoder.disasm(
        candidate.get_data(candidate_start - candidate_base, BODY_SIZE),
        candidate_start,
    ))
    native_by_offset = {insn.address - NATIVE_START: insn for insn in native_insns}
    candidate_by_offset = {insn.address - candidate_start: insn for insn in candidate_insns}
    if set(native_by_offset) != set(candidate_by_offset):
        print("instruction-head offsets differ; run the layout verifier first")
        return 2

    unresolved = []
    observed = []
    for offset in sorted(native_by_offset):
        native_insn = native_by_offset[offset]
        candidate_insn = candidate_by_offset[offset]
        native_values = absolute_operands(native_insn, candidate_base, candidate_end)
        candidate_values = absolute_operands(candidate_insn, candidate_base, candidate_end)
        for native_value in native_values:
            if native_value not in KNOWN_NATIVE_DATA:
                continue
            observed.append((offset, native_value, candidate_values, native_insn, candidate_insn))
            if candidate_base in candidate_values:
                unresolved.append((offset, native_value, native_insn, candidate_insn))

    print(f"native data-reference sites checked: {len(observed)}")
    print(f"candidate ImageBase collapses: {len(unresolved)}")
    for offset, native_value, native_insn, candidate_insn in unresolved:
        print(
            f"+0x{offset:04X}: native {native_value:#010x} "
            f"({native_insn.mnemonic} {native_insn.op_str}) -> "
            f"candidate {candidate_base:#010x} "
            f"({candidate_insn.mnemonic} {candidate_insn.op_str})"
        )
    if unresolved:
        print("BLOCKED: unresolved global-data ownership; linked parent is not exact")
        return 1
    print("PASS: no known native data reference collapsed to candidate ImageBase")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
