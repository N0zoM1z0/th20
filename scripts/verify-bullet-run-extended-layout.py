#!/usr/bin/env python3
"""Verify the focused Bullet dispatcher layout against the native PE.

This is a targeted structural/codegen diagnostic. It checks the parent body,
direct-call sites, stack references, and all three switch tables; it does not
replay COFF relocations or award canonical byte-exact credit.
"""
from __future__ import annotations

import struct
from pathlib import Path

import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32, CS_OP_IMM, CS_OP_MEM

ROOT = Path(__file__).resolve().parents[1]
NATIVE_PATH = ROOT / "resources/th20.exe"
CANDIDATE_PATH = ROOT / "build/bullet-run-extended-commands-ltcg/BulletRunExtendedCommands-ltcg.dll"
SYMBOL = b"?run_extended_commands@Bullet@th20@@QAEXXZ"
NATIVE_START = 0x0047DCF0
NATIVE_SIZE = 12140
TABLES = ((0x00480C5C, 34), (0x00480CE4, 8), (0x00480D04, 11))


def function_export(pe: pefile.PE) -> int:
    for symbol in pe.DIRECTORY_ENTRY_EXPORT.symbols:
        if symbol.name == SYMBOL:
            return pe.OPTIONAL_HEADER.ImageBase + symbol.address
    raise RuntimeError(f"candidate does not export {SYMBOL!r}")


def decode(pe: pefile.PE, start: int, limit: int):
    raw = pe.get_data(start - pe.OPTIONAL_HEADER.ImageBase, limit)
    decoder = Cs(CS_ARCH_X86, CS_MODE_32)
    decoder.detail = True
    return list(decoder.disasm(raw, start))


def body(instructions, start: int):
    returns = [ins for ins in instructions if ins.mnemonic == "ret"]
    if not returns:
        raise RuntimeError("function return was not decoded")
    # The caller supplied a small look-ahead window, so the next function may
    # contribute another RET. The first RET terminates this dispatcher body.
    ret = returns[0]
    return [ins for ins in instructions if ins.address <= ret.address], ret.address + ret.size - start


def call_sites(instructions, start: int):
    return [ins.address - start for ins in instructions
            if ins.mnemonic == "call" and ins.size == 5 and ins.bytes[0] == 0xE8]


def stack_references(instructions, start: int):
    result = []
    for ins in instructions:
        for operand in ins.operands:
            if operand.type != CS_OP_MEM or not operand.mem.base:
                continue
            base = ins.reg_name(operand.mem.base)
            if base in ("ebp", "esp"):
                result.append((ins.address - start, base, operand.mem.disp))
    return result


def indirect_switches(instructions):
    return [ins for ins in instructions
            if ins.mnemonic == "jmp" and ins.operands
            and ins.operands[0].type == CS_OP_MEM
            and ins.operands[0].mem.index and ins.operands[0].mem.scale == 4]


def internal_branch_targets(instructions, start: int, size: int):
    result = []
    for ins in instructions:
        if ins.mnemonic == "call" or not ins.operands:
            continue
        if ins.mnemonic != "jmp" and not ins.mnemonic.startswith("j") and not ins.mnemonic.startswith("loop"):
            continue
        operand = ins.operands[0]
        if operand.type != CS_OP_IMM:
            continue
        target = operand.imm & 0xFFFFFFFF
        if start <= target < start + size:
            result.append((ins.address - start, target - start))
    return result


def table_entries(pe: pefile.PE, address: int, count: int):
    raw = pe.get_data(address - pe.OPTIONAL_HEADER.ImageBase, count * 4)
    if len(raw) != count * 4:
        raise RuntimeError(f"truncated switch table at {address:#x}")
    return struct.unpack("<" + "I" * count, raw)


def main() -> int:
    native = pefile.PE(str(NATIVE_PATH))
    candidate = pefile.PE(str(CANDIDATE_PATH))
    candidate_start = function_export(candidate)

    native_instructions, native_size = body(
        decode(native, NATIVE_START, NATIVE_SIZE + 0x100), NATIVE_START
    )
    candidate_instructions, candidate_size = body(
        decode(candidate, candidate_start, NATIVE_SIZE + 0x100), candidate_start
    )

    native_calls = call_sites(native_instructions, NATIVE_START)
    candidate_calls = call_sites(candidate_instructions, candidate_start)
    native_branches = internal_branch_targets(native_instructions, NATIVE_START, native_size)
    candidate_branches = internal_branch_targets(candidate_instructions, candidate_start, candidate_size)
    branch_targets_exact = native_branches == candidate_branches
    native_stack = stack_references(native_instructions, NATIVE_START)
    candidate_stack = stack_references(candidate_instructions, candidate_start)

    native_switches = indirect_switches(native_instructions)
    candidate_switches = indirect_switches(candidate_instructions)
    if len(native_switches) != 3 or len(candidate_switches) != 3:
        raise RuntimeError(
            f"expected three native/candidate switch tables, got "
            f"{len(native_switches)}/{len(candidate_switches)}"
        )

    print(f"native body: {native_size} bytes / {len(native_instructions)} i386 heads")
    print(f"candidate body: {candidate_size} bytes / {len(candidate_instructions)} i386 heads")
    print(f"direct calls: {len(native_calls)}/{len(candidate_calls)}; "
          f"same call-site offsets: {native_calls == candidate_calls}")
    print(f"internal direct branches: {len(native_branches)}/{len(candidate_branches)}; "
          f"same target offsets: {branch_targets_exact}")
    if not branch_targets_exact:
        native_branch_map = dict(native_branches)
        candidate_branch_map = dict(candidate_branches)
        for offset in sorted(set(native_branch_map) | set(candidate_branch_map)):
            left = native_branch_map.get(offset)
            right = candidate_branch_map.get(offset)
            if left != right:
                print(f"  branch +{offset:#x}: native={left!r}; candidate={right!r}")
    print(f"stack references: {len(native_stack)}/{len(candidate_stack)}; "
          f"same ordered EBP/ESP references: {native_stack == candidate_stack}")
    native_heads = [ins.address - NATIVE_START for ins in native_instructions]
    candidate_heads = [ins.address - candidate_start for ins in candidate_instructions]
    heads_exact = native_heads == candidate_heads
    print(f"instruction-head offsets identical: {heads_exact}")

    all_tables_exact = True
    for (native_table, count), candidate_jump in zip(TABLES, candidate_switches):
        candidate_table = candidate_jump.operands[0].mem.disp & 0xFFFFFFFF
        native_entries = table_entries(native, native_table, count)
        candidate_entries = table_entries(candidate, candidate_table, count)
        exact = [entry - NATIVE_START == candidate_entry - candidate_start
                 for entry, candidate_entry in zip(native_entries, candidate_entries)]
        matched = sum(exact)
        all_tables_exact &= matched == count
        print(f"switch {native_table:#010x}: {matched}/{count} destinations exact")

    native_frame = [ins.op_str for ins in native_instructions[:32]
                    if ins.mnemonic == "sub" and ins.op_str.startswith("esp,")]
    candidate_frame = [ins.op_str for ins in candidate_instructions[:32]
                       if ins.mnemonic == "sub" and ins.op_str.startswith("esp,")]
    frame_exact = native_frame == candidate_frame
    print(f"stack-frame allocation: native={native_frame}; candidate={candidate_frame}; "
          f"identical={frame_exact}")
    checks = (
        native_size == NATIVE_SIZE,
        candidate_size == native_size,
        len(native_instructions) == len(candidate_instructions),
        heads_exact,
        len(native_calls) == 210 and native_calls == candidate_calls,
        branch_targets_exact,
        len(native_stack) == 1127 and native_stack == candidate_stack,
        all_tables_exact,
        frame_exact,
        "esp, 0x534" in candidate_frame,
    )
    if not all(checks):
        print("FAIL: focused parent layout differs; no exactness credit")
        return 1
    print("PASS: focused parent body/call-site/stack/switch layout aligned")
    print("DIAGNOSTIC ONLY: relocation replay and canonical exactness remain separate gates")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
