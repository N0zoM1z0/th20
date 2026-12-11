#!/usr/bin/env python3
"""Verify the two compiler-runtime leaves linked by the focused Bullet build."""
from __future__ import annotations

import json
import re
import struct
from pathlib import Path

import pefile
from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = Path(__file__).resolve().parents[1]
NATIVE_PATH = ROOT / "resources/th20.exe"
OUT = ROOT / "build/bullet-run-extended-commands-ltcg"
DLL_PATH = OUT / "BulletRunExtendedCommands-ltcg.dll"
MAP_PATH = OUT / "BulletRunExtendedCommands-ltcg.map"
RECEIPT_PATH = OUT / "receipt.json"

NATIVE_PARENT = 0x0047DCF0
NATIVE_SECURITY_CHECK = 0x005429EE
NATIVE_GS_REPORT = 0x00542A5A
NATIVE_ALLSHL = 0x005432F0
NATIVE_COOKIE = 0x005B25C0
NATIVE_COOKIE_COMPLEMENT = 0x005B2600
PARENT_SIZE = 12140
SECURITY_CHECK_SIZE = 14
ALLSHL_SIZE = 31
CALL_OFFSETS = {0x00FC: "__allshl", 0x2F60: "@__security_check_cookie@4"}


def map_symbols() -> tuple[dict[str, int], dict[str, str]]:
    addresses: dict[str, int] = {}
    owners: dict[str, str] = {}
    for line in MAP_PATH.read_text(errors="replace").splitlines():
        parts = line.split()
        if len(parts) >= 3 and ":" in parts[0] and len(parts[2]) == 8:
            try:
                addresses[parts[1]] = int(parts[2], 16)
                owners[parts[1]] = " ".join(parts[4:]) if len(parts) >= 5 else ""
            except ValueError:
                pass
    return addresses, owners


def direct_call_target(pe: pefile.PE, function: int, offset: int) -> int:
    address = function + offset
    raw = pe.get_data(address - pe.OPTIONAL_HEADER.ImageBase, 5)
    if len(raw) != 5 or raw[0] != 0xE8:
        raise RuntimeError(f"expected rel32 CALL at {address:#010x}")
    return (address + 5 + struct.unpack_from("<i", raw, 1)[0]) & 0xFFFFFFFF


def main() -> int:
    native = pefile.PE(str(NATIVE_PATH))
    candidate = pefile.PE(str(DLL_PATH))
    base = candidate.OPTIONAL_HEADER.ImageBase
    symbols, owners = map_symbols()
    receipt = json.loads(RECEIPT_PATH.read_text())

    required = (
        "@__security_check_cookie@4",
        "__allshl",
        "___report_gsfailure",
        "___security_cookie",
        "___security_cookie_complement",
    )
    missing = [name for name in required if name not in symbols]
    if missing:
        raise RuntimeError("missing linked CRT symbols: " + ", ".join(missing))

    runtime_paths = {Path(row["path"]).name for row in receipt["runtime_libraries"]}
    if runtime_paths != {"libcmt.lib", "libvcruntime.lib", "libucrt.lib"}:
        raise RuntimeError(f"unexpected runtime library receipt: {sorted(runtime_paths)}")
    if "libcmt:secchk.obj" not in owners["@__security_check_cookie@4"]:
        raise RuntimeError("security checker is not owned by libcmt:secchk.obj")
    if "libcmt:llshl.obj" not in owners["__allshl"]:
        raise RuntimeError("64-bit shift helper is not owned by libcmt:llshl.obj")

    native_checker = native.get_data(NATIVE_SECURITY_CHECK - native.OPTIONAL_HEADER.ImageBase,
                                     SECURITY_CHECK_SIZE)
    candidate_checker_va = symbols["@__security_check_cookie@4"]
    candidate_checker = candidate.get_data(candidate_checker_va - base, SECURITY_CHECK_SIZE)
    if len(candidate_checker) != SECURITY_CHECK_SIZE:
        raise RuntimeError("truncated linked security checker")

    native_normalized = bytearray(native_checker)
    candidate_normalized = bytearray(candidate_checker)
    # The only checker differences are its absolute cookie address and its
    # relative tail branch to the linked GS reporter.
    for start in (2, 10):
        native_normalized[start:start + 4] = b"\0" * 4
        candidate_normalized[start:start + 4] = b"\0" * 4
    if native_normalized != candidate_normalized:
        raise RuntimeError("security-checker instruction bytes differ outside its two relocations")

    native_cookie = struct.unpack_from("<I", native_checker, 2)[0]
    candidate_cookie = struct.unpack_from("<I", candidate_checker, 2)[0]
    native_report = NATIVE_SECURITY_CHECK + SECURITY_CHECK_SIZE + struct.unpack_from("<i", native_checker, 10)[0]
    candidate_report = candidate_checker_va + SECURITY_CHECK_SIZE + struct.unpack_from("<i", candidate_checker, 10)[0]
    if native_cookie != NATIVE_COOKIE or candidate_cookie != symbols["___security_cookie"]:
        raise RuntimeError("security checker does not reference the expected cookie global")
    if native_report != NATIVE_GS_REPORT or candidate_report != symbols["___report_gsfailure"]:
        raise RuntimeError("security checker does not tail-jump to the expected GS reporter")

    native_cookie_value = struct.unpack(
        "<I", native.get_data(NATIVE_COOKIE - native.OPTIONAL_HEADER.ImageBase, 4)
    )[0]
    candidate_cookie_value = struct.unpack(
        "<I", candidate.get_data(symbols["___security_cookie"] - base, 4)
    )[0]
    native_complement = struct.unpack(
        "<I", native.get_data(NATIVE_COOKIE_COMPLEMENT - native.OPTIONAL_HEADER.ImageBase, 4)
    )[0]
    candidate_complement = struct.unpack(
        "<I", candidate.get_data(symbols["___security_cookie_complement"] - base, 4)
    )[0]
    if (native_cookie_value, candidate_cookie_value, native_complement, candidate_complement) != (
        0xBB40E64E, 0xBB40E64E, 0x44BF19B1, 0x44BF19B1
    ):
        raise RuntimeError("linked security-cookie data differs from the native CRT data")

    native_allshl = native.get_data(NATIVE_ALLSHL - native.OPTIONAL_HEADER.ImageBase, ALLSHL_SIZE)
    candidate_allshl_va = symbols["__allshl"]
    candidate_allshl = candidate.get_data(candidate_allshl_va - base, ALLSHL_SIZE)
    if native_allshl != candidate_allshl:
        raise RuntimeError("linked __allshl is not byte-identical to the 31-byte native leaf")

    candidate_parent = next(
        base + symbol.address
        for symbol in candidate.DIRECTORY_ENTRY_EXPORT.symbols
        if symbol.name == b"?run_extended_commands@Bullet@th20@@QAEXXZ"
    )
    for offset, symbol in CALL_OFFSETS.items():
        native_target = direct_call_target(native, NATIVE_PARENT, offset)
        candidate_target = direct_call_target(candidate, candidate_parent, offset)
        expected_native = NATIVE_ALLSHL if symbol == "__allshl" else NATIVE_SECURITY_CHECK
        if native_target != expected_native or candidate_target != symbols[symbol]:
            raise RuntimeError(
                f"parent CALL +{offset:#x} does not resolve to its native/linked {symbol} owner"
            )

    print("PASS __allshl: 31/31 original bytes; libcmt.lib(llshl.obj)")
    print("PASS __security_check_cookie: 14/14 bytes after its two real relocations")
    print("PASS cookie/complement data: both native values and linked owners")
    print("PASS both original parent E8 sites resolve to their linked CRT functions")
    print("DIAGNOSTIC ONLY: parent whole-byte relocation replay remains a separate gate")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
