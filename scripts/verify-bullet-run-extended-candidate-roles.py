#!/usr/bin/env python3
"""Report compiler call-role coverage for the focused Bullet dispatcher probe.

This is diagnostic only: it does not grant exact credit. It compares the
current pinned-MSVC object against original PE E8 targets and explicitly
reports unresolved aliases instead of treating unknown names as matches.
"""
from __future__ import annotations

import collections
import importlib.util
from pathlib import Path
import sys
import tomllib
import struct

from capstone import Cs, CS_ARCH_X86, CS_MODE_32

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
spec = importlib.util.spec_from_file_location("coff_compare", ROOT / "scripts/compare-coff-function.py")
COFF = importlib.util.module_from_spec(spec)
assert spec.loader is not None
spec.loader.exec_module(COFF)

OBJECT = ROOT / "build/bullet-run-extended-commands-ltcg/BulletRunExtendedCommands-analysis.obj"
SYMBOL = "?run_extended_commands@Bullet@th20@@QAEXXZ"
BODY_SIZE = 12140
CONTRIBUTION_SIZE = 12324

ALIASES = {
    # These methods share the same original 16-byte getter bodies.
    "?get@?$_Ptr_base@UEtamaArgInf@@@std@@IBEPAUEtamaArgInf@@XZ": 0x0040C300,
    "?bullet_controller@Context@th20@@QAEPAVBulletController@2@XZ": 0x0040C300,
    "?player@Context@th20@@QAEPAVPlayer@2@XZ": 0x0040FF90,
    "?enemy_controller@Context@th20@@QAEPAUEnemyController@2@XZ": 0x00412730,
    "?laser_controller@Context@th20@@QAEPAVLaserController@2@XZ": 0x0041CA90,
    "??BAngle@th20@@QBEMXZ": 0x004292E0,
    "?at@BulletExtendedCommands@th20@@QAEAAUExtendedCommand@2@H@Z": 0x0047C680,
    "__allshl": 0x005432F0,
    "__security_check_cookie": 0x005429EE,
    # Each explicit screen-extent specialization performs one commands.at(4)
    # access. These are diagnostic COFF call roles, not native function aliases.
    "??$set_default_screen_extent_cxx14@$0A@$1?native_screen_rect_inner_width_384_56cda4@th20@@3MB@th20@@YIXAAUBulletExtendedCommands@0@@Z": 0x0047C680,
    "??$set_default_screen_extent_cxx14@$03$1?native_screen_height_448_56d7c0@th20@@3MB@th20@@YIXAAUBulletExtendedCommands@0@@Z": 0x0047C680,
    # MSVC's shared_ptr local initialization is the native four-byte
    # zero-initialization helper; std::move is the identity-reference leaf.
    "?__autoclassinit2@?$shared_ptr@UEtamaArgInf@@@std@@QAEXI@Z": 0x0040C080,
    "??$move@AAV?$shared_ptr@UEtamaArgInf@@@std@@@std@@YA$$QAV?$shared_ptr@UEtamaArgInf@@@0@AAV10@@Z": 0x0040B280,
    # Vector3 set_start is the native twelve-byte Vector3 copy operation.
    "?set_start@?$Interpolation@UVector3@th20@@@th20@@QAEXABUVector3@2@@Z": 0x004393F0,
    "@__security_check_cookie@4": 0x005429EE,
}


def main() -> None:
    code, relocations = COFF.object_function(OBJECT, SYMBOL, CONTRIBUTION_SIZE)
    with (ROOT / "config/match-units.toml").open("rb") as stream:
        units = tomllib.load(stream)["units"]
    symbol_targets: dict[str, set[int]] = collections.defaultdict(set)
    for unit in units.values():
        symbol_targets[unit["symbol"]].add(int(unit["target_address"]))

    candidate = collections.Counter()
    unknown = collections.Counter()
    for row in relocations:
        if row["type"] != "REL32":
            continue
        name = str(row["symbol"])
        targets = symbol_targets.get(name, set())
        if name in ALIASES:
            candidate[ALIASES[name]] += 1
        elif len(targets) == 1:
            candidate[next(iter(targets))] += 1
        else:
            unknown[name] += 1

    image = COFF.verified_target()
    original = COFF.pe_bytes_at(image, 0x0047DCF0, BODY_SIZE)
    original_calls = collections.Counter()
    for instruction in Cs(CS_ARCH_X86, CS_MODE_32).disasm(original, 0x0047DCF0):
        if instruction.mnemonic == "call" and instruction.size == 5 and instruction.bytes[0] == 0xE8:
            displacement = struct.unpack_from("<i", instruction.bytes, 1)[0]
            original_calls[(instruction.address + 5 + displacement) & 0xFFFFFFFF] += 1

    missing = original_calls - candidate
    extra = candidate - original_calls
    print(f"candidate contribution: {len(code)} bytes; relocations: {len(relocations)}")
    print(f"native direct calls: {sum(original_calls.values())}; candidate REL32: "
          f"{sum(1 for row in relocations if row['type'] == 'REL32')}")
    print(f"mapped candidate calls: {sum(candidate.values())}; unresolved symbol roles: {sum(unknown.values())}")
    print("missing mapped target roles:")
    for address, count in sorted(missing.items()):
        print(f"  {address:#010x}: {count}")
    print("extra mapped target roles:")
    for address, count in sorted(extra.items()):
        print(f"  {address:#010x}: {count}")
    print("unresolved candidate symbols:")
    for name, count in unknown.most_common():
        print(f"  {count:2} {name}")
    print("DIAGNOSTIC ONLY: a zero difference is necessary but not sufficient for canonical exactness.")


if __name__ == "__main__":
    main()
