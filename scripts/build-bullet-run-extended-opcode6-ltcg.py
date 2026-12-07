#!/usr/bin/env python3
"""Targeted mixed-language LTCG build for Bullet::run_extended_commands Opcode 6."""
from __future__ import annotations

import hashlib
import importlib.util
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))


def load_script(name: str, path: Path):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    assert spec.loader is not None
    spec.loader.exec_module(module)
    return module


compile_probe = load_script("compile_probe", ROOT / "scripts/compile-probe.py")
overlay_module = load_script("prepare_cxx14_overlay", ROOT / "scripts/prepare-msvc-cxx14-overlay.py")


def digest(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def compile_one(vc: Path, env: dict, source: Path, output: Path, standard: str,
                optimization: str, overlay: Path | None = None) -> None:
    command = [
        "wine", str(vc / "bin/HostX64/x86/cl.exe"), "/nologo", "/c", "/showIncludes",
        standard, "/Od", optimization, "/GL", "/GS", "/Gy", "/Zl",
        "/arch:SSE2", "/fp:precise", "/sdl",
        ("/EHs-c-" if overlay is not None else "/EHsc"),
        "/I" + compile_probe.wine_path(ROOT / "src"),
    ]
    if overlay is not None:
        command += [
            "/D_HAS_CXX17=1", "/wd4984", "/wd5051",
            "/I" + compile_probe.wine_path(overlay),
        ]
    command += [
        compile_probe.wine_path(source),
        "/Fo" + compile_probe.wine_path(output),
        "/Fd" + compile_probe.wine_path(output.with_suffix(".pdb")),
    ]
    result = subprocess.run(command, cwd=ROOT, env=env, text=True,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=180)
    if result.returncode:
        raise RuntimeError(f"compile failed for {source}:\n{result.stdout}")
    print(f"COMPILED {source.relative_to(ROOT)} -> {output.relative_to(ROOT)}")


def parse_instructions(disassembly: str):
    pattern = re.compile(
        r"^\s*([0-9a-fA-F]+):\s+((?:[0-9a-fA-F]{2}\s+)+)\s*"
        r"([a-zA-Z][a-zA-Z0-9.]*)\s*(.*)$"
    )
    for line in disassembly.splitlines():
        match = pattern.match(line)
        if match:
            yield int(match.group(1), 16), len(match.group(2).split()), match.group(3).lower(), match.group(4), line


def find_parent_range(map_file: Path):
    rows = []
    for line in map_file.read_text(errors="replace").splitlines():
        parts = line.split()
        if len(parts) < 4 or not re.fullmatch(r"[0-9a-fA-F]{4}:[0-9a-fA-F]{8}", parts[0]):
            continue
        try:
            address = int(parts[2], 16)
        except ValueError:
            continue
        rows.append((parts[0].split(":", 1)[0], parts[1], address, parts[3:]))
    parent = next((x for x in rows
                   if "run_extended_commands@Bullet@th20" in x[1]), None)
    if parent is None:
        raise RuntimeError("link map does not contain Bullet::run_extended_commands")
    following = next(
        (x for x in rows if x[0] == parent[0] and x[2] > parent[2]
         and "f" in x[3] and not x[1].startswith("$")
         and not x[1].startswith("__unwind")),
        None,
    )
    if following is None:
        raise RuntimeError("link map has no following text function for a bounded extent")
    return parent[2], following[2]


def audit_opcode6(disassembly: str, start: int, end: int):
    instructions = [x for x in parse_instructions(disassembly) if start <= x[0] < end]
    result = {}
    for field, native_home in ((0x18, "-0x358"), (0x1C, "-0x35c")):
        stores = [i for i, x in enumerate(instructions)
                  if x[2] == "movss" and f"[eax+0x{field:x}]" in x[3].lower()
                  and "xmm0" in x[3].lower()]
        matches = []
        for store in stores:
            load = next((j for j in range(store - 1, max(-1, store - 10), -1)
                         if instructions[j][2] == "movss"
                         and "xmm0" in instructions[j][3].lower()
                         and "ds:" in instructions[j][3].lower()), None)
            if load is None:
                continue
            call = next((j for j in range(load - 1, max(-1, load - 12), -1)
                         if instructions[j][2].startswith("call")), None)
            if call is None:
                continue
            push = next((j for j in range(call - 1, max(-1, call - 5), -1)
                         if instructions[j][2] == "push"
                         and re.search(r"(?:0x)?4\b", instructions[j][3])), None)
            if push is None:
                continue
            this_load = next((j for j in range(call - 1, max(-1, call - 8), -1)
                              if instructions[j][2] == "mov"
                              and re.search(r"\becx\s*,.*\[ebp-(0x[0-9a-f]+)\]",
                                            instructions[j][3].lower())), None)
            if this_load is None:
                continue
            load_match = re.search(r"\[ebp-(0x[0-9a-f]+)\]",
                                   instructions[this_load][3].lower())
            if load_match is None:
                continue
            displacement = load_match.group(1)
            home_store = next((j for j in range(this_load - 1, max(-1, call - 10), -1)
                               if instructions[j][2] == "mov"
                               and re.search(rf"\[ebp-{displacement}\]\s*,",
                                             instructions[j][3].lower())), None)
            candidate_home = ("-0x" + displacement[2:]) if home_store is not None else None
            if not call < load < store:
                continue
            matches.append({
                "store": hex(instructions[store][0]),
                "call": hex(instructions[call][0]),
                "global_load": hex(instructions[load][0]),
                "candidate_home": candidate_home,
                "home_match": candidate_home == native_home,
                "pointer_source": ("stack-home" if home_store is not None else "direct-register/this+member-offset"),
                "window": [x[4] for x in instructions[max(0, this_load - 3):store + 1]],
            })
        if len(matches) != 1:
            raise RuntimeError(
                f"Opcode-6 field {field:#x}: expected one at(4)->global-load->store "
                f"window, got {len(matches)}"
            )
        result[field] = {
            "native_home": native_home,
            **matches[0],
        }
    return result, instructions


def main() -> int:
    parent = ROOT / "src/BulletRunExtendedCommands.cpp"
    helper = ROOT / "src/BulletRunExtendedCommandsCxx14.cpp"
    if not parent.exists() or not helper.exists():
        raise RuntimeError("production parent/helper source files are missing")

    lock, vc = compile_probe.attest_compiler()
    env = compile_probe.compiler_environment()
    overlay = overlay_module.prepare_overlay()
    outdir = ROOT / "build/gptweb-bullet-12140-session"
    outdir.mkdir(parents=True, exist_ok=True)

    parent_obj = outdir / "targeted-BulletRunExtendedCommands-ltcg.obj"
    helper_obj = outdir / "targeted-BulletRunExtendedCommandsOpcode6Helpers-ltcg.obj"
    entry_cpp = outdir / "targeted-ltcg-entry.cpp"
    entry_obj = outdir / "targeted-ltcg-entry.obj"
    entry_cpp.write_text('extern "C" void entry() {}\n')

    compile_one(vc, env, helper, helper_obj, "/std:c++14", "/Ob1", overlay)
    compile_one(vc, env, parent, parent_obj, "/std:c++20", "/Ob0")
    compile_one(vc, env, entry_cpp, entry_obj, "/std:c++20", "/Ob0")

    dll = outdir / "targeted-BulletRunExtendedCommands-opcode6-ltcg.dll"
    map_file = outdir / "targeted-BulletRunExtendedCommands-opcode6-ltcg.map"
    command = [
        "wine", str(vc / "bin/HostX64/x86/link.exe"), "/NOLOGO", "/DLL",
        "/MACHINE:X86", "/INCREMENTAL:NO", "/LTCG", "/NODEFAULTLIB",
        "/ENTRY:entry", "/FORCE:UNRESOLVED", "/OPT:NOREF", "/OPT:NOICF",
        "/MAP:" + compile_probe.wine_path(map_file),
        "/OUT:" + compile_probe.wine_path(dll),
        "/EXPORT:?run_extended_commands@Bullet@th20@@QAEXXZ",
        *[compile_probe.wine_path(x) for x in (parent_obj, helper_obj, entry_obj)],
    ]
    linked = subprocess.run(command, cwd=ROOT, env=env, text=True,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=240)
    if linked.returncode:
        raise RuntimeError(f"LTCG link failed:\n{linked.stdout}")

    disassembly = subprocess.check_output(["objdump", "-d", "-Mintel", str(dll)], text=True)
    start, end = find_parent_range(map_file)
    opcode6, instructions = audit_opcode6(disassembly, start, end)
    calls = sum(1 for x in instructions if x[2].startswith("call"))
    frame_lines = [x[4] for x in instructions[:80]
                   if x[2] in ("sub", "and", "add") and "esp" in x[4].lower()]
    receipt = {
        "function": "Bullet::run_extended_commands",
        "native_address": "0x0047DCF0",
        "native_contribution_bytes": 12140,
        "compiler_version": lock.get("version"),
        "linker_version": lock.get("linker_version"),
        "profile_parent": ["/std:c++20", "/Od", "/Ob0", "/GL"],
        "profile_helper": ["/std:c++14", "/Od", "/Ob1", "/GL", "/EHs-c-", "/D_HAS_CXX17=1"],
        "parent_sha256": digest(parent),
        "helper_sha256": digest(helper),
        "linked_dll_sha256": digest(dll),
        "parent_range": [hex(start), hex(end)],
        "parent_range_bytes": end - start,
        "native_size_delta": (end - start) - 12140,
        "decoded_instruction_heads": len(instructions),
        "decoded_call_heads": calls,
        "frame_prologue": frame_lines,
        "frame_size": max((int(m.group(1), 16)
                           for x in frame_lines if "sub" in x.lower()
                           and "esp" in x.lower()
                           for m in [re.search(r"0x([0-9a-fA-F]+)", x)] if m), default=None),
        "native_frame_size": 0x534,
        "frame_size_delta": None,
        "opcode6": opcode6,
        "opcode6_homes_exact": all(x["home_match"] for x in opcode6.values()),
        "full_parent_exact": False,
    }
    if receipt["frame_size"] is not None:
        receipt["frame_size_delta"] = receipt["frame_size"] - receipt["native_frame_size"]
    receipt_path = outdir / "targeted-BulletRunExtendedCommands-opcode6-ltcg.receipt.json"
    receipt_path.write_text(json.dumps(receipt, indent=2) + "\n")
    print(json.dumps(receipt, indent=2))
    print("TARGETED CODEGEN RECORDED: " +
          ("Opcode-6 homes match native" if receipt["opcode6_homes_exact"]
           else "Opcode-6 homes still differ from native"))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
