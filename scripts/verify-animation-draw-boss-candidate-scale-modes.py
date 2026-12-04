#!/usr/bin/env python3
"""Compare all four scalar-adjusted Draw-Boss mode blocks with the native PE."""
from __future__ import annotations

import argparse
import importlib.util
from pathlib import Path
import struct
import sys

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))


def load_report():
    spec = importlib.util.spec_from_file_location(
        "draw_boss_candidate_report", ROOT / "scripts/report-animation-draw-boss-candidate.py")
    module = importlib.util.module_from_spec(spec)
    assert spec.loader is not None
    spec.loader.exec_module(module)
    return module


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("object", type=Path)
    args = parser.parse_args()
    report = load_report()
    image = report.COFF.verified_target()
    native = report.COFF.pe_bytes_at(image, report.HEAD, report.SIZE)
    body, relocations = report.candidate_body(args.object)
    native_ins = list(Cs(CS_ARCH_X86, CS_MODE_32).disasm(native, report.HEAD))
    candidate_ins = list(Cs(CS_ARCH_X86, CS_MODE_32).disasm(bytes(body), report.HEAD))
    candidate_by_offset = {ins.address - report.HEAD: ins for ins in candidate_ins}

    base, sections = report.ORIGINAL.parse_sections(image)
    native_highlow = {address - report.HEAD
                      for address in report.ORIGINAL.physical_highlow(image, base, sections)
                      if report.HEAD <= address < report.HEAD + report.SIZE}
    candidate_relocs = {int(row["offset"]): row for row in relocations}
    candidate_dir32 = {offset for offset, row in candidate_relocs.items()
                       if row["type"] == "DIR32" and offset < len(body)}
    candidate_rel32 = {offset - 1: row for offset, row in candidate_relocs.items()
                       if row["type"] == "REL32"}

    ranges = ((0x0FC5, 0x10B2, "mode35", 52),
              (0x10B2, 0x11A3, "mode36", 53),
              (0x159A, 0x1679, "mode45", 49),
              (0x1679, 0x1757, "mode46", 49))
    branch_deltas = []
    for start, end, label, expected_count in ranges:
        native_block = [ins for ins in native_ins if start <= ins.address - report.HEAD < end]
        candidate_block = [ins for ins in candidate_ins if start <= ins.address - report.HEAD < end]
        if len(native_block) != expected_count or len(candidate_block) != expected_count:
            raise SystemExit(f"{label}: instruction census differs: "
                             f"native={len(native_block)} candidate={len(candidate_block)}")
        if [ins.address for ins in native_block] != [ins.address for ins in candidate_block]:
            raise SystemExit(f"{label}: instruction addresses differ")

        for native_insn, candidate_insn in zip(native_block, candidate_block):
            offset = native_insn.address - report.HEAD
            if (native_insn.size != candidate_insn.size
                    or native_insn.mnemonic != candidate_insn.mnemonic):
                raise SystemExit(f"{label} +{offset:#x}: instruction form differs")
            left = bytearray(native_insn.bytes)
            right = bytearray(candidate_insn.bytes)

            if native_insn.bytes[:1] == b"\xe8":
                left[1:5] = b"\0" * 4
                right[1:5] = b"\0" * 4
                symbol = candidate_rel32.get(offset, {}).get("symbol", "")
                destination = (native_insn.address + 5
                               + struct.unpack_from("<i", native_insn.bytes, 1)[0]) & 0xFFFFFFFF
                expected_symbol = {
                    0x00445880: "animation_inherited_aux_scale_x",
                    0x004456C0: "animation_draw_color_494",
                    0x004456E0: "animation_draw_color_490",
                    0x0043C780: "draw_shape_43c780",
                    0x0043DF30: "draw_shape_43df30",
                }.get(destination)
                if expected_symbol is None or expected_symbol not in symbol:
                    raise SystemExit(f"{label} +{offset:#x}: wrong call target "
                                     f"{destination:#x} -> {symbol}")
            elif native_insn.mnemonic == "jmp" and native_insn.bytes[:1] == b"\xe9":
                left[1:5] = b"\0" * 4
                right[1:5] = b"\0" * 4
                native_target = (native_insn.address + 5
                                 + struct.unpack_from("<i", native_insn.bytes, 1)[0])
                candidate_target = (candidate_insn.address + 5
                                    + struct.unpack_from("<i", candidate_insn.bytes, 1)[0])
                branch_deltas.append(candidate_target - native_target)
            else:
                for site in range(offset, offset + native_insn.size):
                    if site in native_highlow or site in candidate_dir32:
                        begin = max(site, offset) - offset
                        finish = min(site + 4, offset + native_insn.size) - offset
                        left[begin:finish] = b"\0" * (finish - begin)
                        right[begin:finish] = b"\0" * (finish - begin)
            if left != right:
                raise SystemExit(f"{label} +{offset:#x}: non-relocation bytes differ "
                                 f"({left.hex()} != {right.hex()})")

        native_sites = {site for site in native_highlow if start <= site < end}
        candidate_sites = {site for site in candidate_dir32 if start <= site < end}
        if native_sites != candidate_sites:
            raise SystemExit(f"{label}: HIGHLOW/DIR32 sites differ: "
                             f"native={sorted(native_sites)} candidate={sorted(candidate_sites)}")
        print(f"PASS {label}: {expected_count} instruction heads, E8 targets, "
              "relocation sites and instruction bytes match")

    if branch_deltas != [0, 0, 0]:
        raise SystemExit(f"shared-epilogue branch deltas unexpected: {branch_deltas}")
    for offset in (0x0FCD, 0x10BA):
        ins = candidate_by_offset.get(offset)
        if not ins or ins.mnemonic != "fstp" or ins.op_str != "dword ptr [ebp - 0x160]":
            raise SystemExit(f"first getter's dead-result store missing at +{offset:#x}")
    expected_ops = {
        0x1031: ("addss", "xmm0, xmm1"),
        0x1075: ("addss", "xmm0, dword ptr [ebp - 0x1c]"),
        0x111E: ("subss", "xmm0, xmm1"),
        0x1167: ("subss", "xmm1, xmm0"),
        0x15F0: ("movss", "xmm1, dword ptr [ebp - 0x1d8]"),
        0x15F8: ("addss", "xmm0, xmm1"),
        0x164A: ("addss", "xmm0, dword ptr [ebp - 0x1c]"),
        0x16CF: ("movss", "xmm1, dword ptr [ebp - 0x1f0]"),
        0x16D7: ("subss", "xmm0, xmm1"),
        0x1729: ("movss", "xmm1, dword ptr [ebp - 0x1c]"),
        0x172E: ("subss", "xmm1, xmm0"),
    }
    for offset, expected in expected_ops.items():
        ins = candidate_by_offset.get(offset)
        if not ins or (ins.mnemonic, ins.op_str) != expected:
            raise SystemExit(f"expected native SSE operation missing at +{offset:#x}")
    print("PASS all four modes: two dead-result fstp m32 stores and eleven native SSE operations")
    print(f"shared-epilogue branch deltas: {branch_deltas}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
