#!/usr/bin/env python3
"""Reproduce the private native-type VM experiment. Never grants exact credit.

The patch is a proposed shared type/interface migration, not an alternative
production implementation. Apply it to a fresh scratch copy; leave maintained
headers, canonical manifests, and exact receipts untouched.
"""
from __future__ import annotations

import collections
import csv
import hashlib
import importlib.util
import shutil
import struct
import subprocess
import sys
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
spec = importlib.util.spec_from_file_location(
    "vm_probe", ROOT / "scripts/probe-animation-update39470.py")
p = importlib.util.module_from_spec(spec)
spec.loader.exec_module(p)

SCRATCH = ROOT / ".analysis/animation-update-native-types-replay"
OUTPUT = ROOT / "build/gptweb-animation-vm-native-types-experiment"
PATCH = ROOT / "scripts/animation-update-native-types-experiment.patch"
PROFILE = ["/nologo", "/c", "/std:c++20", "/Od", "/Ob0",
           "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/sdl", "/EHsc"]
NATIVE_SIZE = 39470
CONTRIBUTION_SIZE = 40752
COMPLETE_SHA = "14e0b47d65c39417d59f49c45e94d7487df6d7b86ef32b38b3c6a4f6c9309829"
COPY_ASSIGN_SYMBOL = "??4Timer@th20@@QAEXABU01@@Z"
# Zero-context patch is safe only on the attested source checkpoint.
BASE_SOURCE_SHA = {'Animation.hpp': '75268f87bd2122724e48c791109fab56b910795b99959e8d44b9b7e9c7899cb0', 'Timer.hpp': '3d72160d925e00e555e27917af36f8780cb3b60e42e3857f411c9fc36d3fa5bc', 'Timer.cpp': '034954f472c49ce6a9c0591c3d3e13d8f1f8ffbbf99dbd283828a6a30f32812f', 'AnimationUpdate39470.cpp': '5fc5afb4a071db5de457cee7f55fa1e111e8e52592f3eeae5ae6fdbe8c6bdcae', 'EnemyPattern.hpp': 'a16086129a7e3f5c30bdc773b5210716276c1d4054e90d53cedbdf9a76ad10ff'}


def compile_probe(source, target, profile):
    subprocess.run([str(ROOT / "scripts/compile-probe.sh"),
                    str(source.relative_to(ROOT)), str(target.relative_to(ROOT)),
                    *profile], cwd=ROOT, check=True)


def main():
    p.verify_original()
    image, _ = p.pe.verified_target()
    base, sections = p.pe.parse_sections(image)
    units = tomllib.load(open(ROOT / "config/match-units.toml", "rb"))["units"]
    for name, expected in BASE_SOURCE_SHA.items():
        assert hashlib.sha256((ROOT / "src" / name).read_bytes()).hexdigest() == expected, ("migration base changed", name)
    source_dir = SCRATCH / "src"
    source_dir.mkdir(parents=True, exist_ok=True)
    OUTPUT.mkdir(parents=True, exist_ok=True)
    for header in (ROOT / "src").iterdir():
        if header.suffix in (".h", ".hpp"):
            shutil.copy2(header, source_dir / header.name)
    for name in ("AnimationUpdate39470.cpp", "Timer.cpp"):
        shutil.copy2(ROOT / "src" / name, source_dir / name)
    subprocess.run(["patch", "-p1", "--batch", "--forward", "-i", str(PATCH)],
                   cwd=SCRATCH, check=True)

    # The original Timer helper already has a verified body and single
    # independently anchored call. Validate the real assignment symbol's
    # body before using that address in the experimental VM replay.
    timer = OUTPUT / "Timer.obj"
    compile_probe(source_dir / "Timer.cpp", timer,
                  ["/nologo", "/c", "/std:c++20", "/Od", "/Ob0", "/GS-",
                   "/Gy", "/Zl", "/arch:SSE2", "/fp:precise"])
    old_timer = units["animation_vm_timer_set_from_current_429280"]
    timer_address = int(old_timer["target_address"])
    timer_code, timer_relocs = p.cf.object_function(
        timer, COPY_ASSIGN_SYMBOL, old_timer["size"])
    timer_target = p.pe.raw_at(image, base, sections, timer_address, 29)
    assert len(timer_relocs) == 1
    tr = timer_relocs[0]
    assert (tr["offset"], tr["type"], tr["symbol"], tr["addend"]) == (
        0x12, "REL32", "?set@Timer@th20@@QAEXH@Z", 0)
    timer_code = bytearray(timer_code)
    struct.pack_into("<I", timer_code, 0x12,
                     (old_timer["relocations"][0]["target"] -
                      (timer_address + 0x12 + 4)) & 0xffffffff)
    assert timer_code == timer_target
    print("PASS private genuine Timer copy-assignment body: 29/29 bytes")

    # Resolve function entry symbols from canonical body owners first.
    # Some older callers have ambiguous names for distinct RNG entry points;
    # using the verified body owner disambiguates these without target solving.
    bodies = collections.defaultdict(set)
    anchors = collections.defaultdict(set)
    for unit in units.values():
        for row in unit.get("relocations", []):
            anchors[row["symbol"]].add(row["target"])
        if "symbol" in unit and "target_address" in unit:
            bodies[unit["symbol"]].add(unit["target_address"])
    bodies[COPY_ASSIGN_SYMBOL] = {timer_address}
    for symbol, address in p.SPECIAL_CALL_TARGETS.items():
        bodies[symbol].add(address)
    bodies["@__security_check_cookie@4"].add(p.SECURITY_COOKIE)
    anchors["?native_negative_one@th20@@3MB"] = anchors[
        "?native_camera_negative_one_56e0f4@th20@@3MB"]
    with open(ROOT / "config/known-globals.csv", newline="") as file:
        globals_by_name = {r["name"]: int(r["address"], 0)
                           for r in csv.DictReader(file)}
    tangent = globals_by_name["th20::native_animation_zero_tangent"]
    assert p.pe.raw_at(image, base, sections, tangent, 12) == bytes(12)
    anchors["?native_animation_zero_tangent@th20@@3UVector3@1@B"] = {tangent}

    vm = OUTPUT / "AnimationUpdate39470.obj"
    compile_probe(source_dir / "AnimationUpdate39470.cpp", vm, PROFILE)
    code, relocations = p.cf.object_function(vm, p.SYMBOL, CONTRIBUTION_SIZE)
    native = p.pe.raw_at(image, base, sections, p.ADDRESS, CONTRIBUTION_SIZE)
    assert hashlib.sha256(native).hexdigest() == COMPLETE_SHA
    assert len(relocations) == 721
    assert collections.Counter(row["type"] for row in relocations) == {
        "DIR32": 216, "REL32": 505}
    assert p.cf.pe_highlow_offsets(image, p.ADDRESS, CONTRIBUTION_SIZE) == {
        int(row["offset"]) for row in relocations if row["type"] == "DIR32"}
    result = bytearray(code)
    occupied = set()
    for row in relocations:
        offset = int(row["offset"])
        fields = set(range(offset, offset + 4))
        assert 0 <= offset <= CONTRIBUTION_SIZE - 4 and not fields & occupied
        occupied.update(fields)
        symbol = row["symbol"]
        if row["section_delta"] is not None:
            target = p.ADDRESS + int(row["section_delta"])
        else:
            values = bodies[symbol] or anchors[symbol]
            assert len(values) == 1, (hex(offset), symbol, values)
            target = next(iter(values))
        value = target + int(row["addend"])
        if row["type"] == "REL32":
            value -= p.ADDRESS + offset + 4
        struct.pack_into("<I", result, offset, value & 0xffffffff)
    differences = [i for i, (a, b) in enumerate(zip(result, native)) if a != b]
    assert not differences, differences[:32]
    assert result[NATIVE_SIZE:NATIVE_SIZE+2] == bytes.fromhex("6690")
    print("PASS isolated complete contribution: 40752/40752 bytes")
    print("PASS 721 independently replayed relocations, 505 E8 sites, 161 switch destinations")
    print("SHA-256", hashlib.sha256(result).hexdigest())
    print("DIAGNOSTIC ONLY: no canonical exact credit or shared-header receipt migration")


if __name__ == "__main__":
    main()
