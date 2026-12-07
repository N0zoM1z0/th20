#!/usr/bin/env python3
"""Build only the Bullet extended-command parent and its C++14 sequencing TU.

This is a targeted compiler/codegen diagnostic, not a full game replay.  The
parent is C++20; BulletRunExtendedCommandsCxx14.cpp must remain C++14 so MSVC
LTCG imports the legacy assignment sequencing into the parent.
"""
from __future__ import annotations

import fcntl
import hashlib
import importlib.util
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build" / "bullet-run-extended-commands-ltcg"
OVERLAY = ROOT / ".tools/msvc/VC/Tools/MSVC/14.44.35207/include/gptweb-cxx14-overlay"
SOURCES = {
    "helper": ROOT / "src/BulletRunExtendedCommandsCxx14.cpp",
    "parent": ROOT / "src/BulletRunExtendedCommands.cpp",
    "reflection": ROOT / "src/BulletReflection.cpp",
    "native_floats": ROOT / "src/NativeFloatGlobals.cpp",
}


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def main() -> int:
    OUT.mkdir(parents=True, exist_ok=True)
    sys.path.insert(0, str(ROOT / "scripts"))
    spec = importlib.util.spec_from_file_location("compile_probe", ROOT / "scripts/compile-probe.py")
    if spec is None or spec.loader is None:
        raise RuntimeError("cannot load scripts/compile-probe.py")
    probe = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(probe)
    _, vc = probe.attest_compiler()
    env = probe.compiler_environment()
    cl = vc / "bin/HostX64/x86/cl.exe"
    linker = vc / "bin/HostX64/x86/link.exe"
    if not OVERLAY.is_dir():
        raise RuntimeError(f"missing C++14 compatibility overlay: {OVERLAY}")

    profiles = {
        "helper": ["/std:c++14", "/D_HAS_CXX17=1", "/wd4984", "/wd5051", "/Od", "/Ob1", "/GL", "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/EHs-c-", "/I" + probe.wine_path(OVERLAY)],
        "parent": ["/std:c++20", "/Od", "/Ob0", "/GL", "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/sdl", "/EHsc"],
        "reflection": ["/std:c++20", "/Od", "/Ob0", "/GL", "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/sdl", "/EHsc"],
        "native_floats": ["/std:c++20", "/Od", "/Ob0", "/GL", "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/sdl", "/EHsc"],
    }
    objects = {}
    commands = {}
    with (ROOT / ".tools/compiler.lock").open("a+") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        for key, source in SOURCES.items():
            obj = OUT / (source.stem + ".obj")
            pdb = OUT / (source.stem + ".pdb")
            cmd = ["wine", str(cl), "/nologo", "/c", *profiles[key], "/I" + probe.wine_path(ROOT / "src"), probe.wine_path(source), "/Fo" + probe.wine_path(obj), "/Fd" + probe.wine_path(pdb)]
            log = OUT / (source.stem + ".compile.log")
            result = subprocess.run(cmd, cwd=ROOT, env=env, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=240)
            log.write_text(result.stdout)
            if result.returncode != 0 or not obj.exists() or obj.stat().st_size == 0:
                raise RuntimeError(f"compile failed for {source.name}; see {log}")
            objects[key] = obj
            commands[key] = cmd
            print(f"compiled {source.name}: {obj.stat().st_size} bytes")

        dll = OUT / "BulletRunExtendedCommands-ltcg.dll"
        map_file = OUT / "BulletRunExtendedCommands-ltcg.map"
        link_cmd = ["wine", str(linker), "/NOLOGO", "/MACHINE:X86", "/DLL", "/NOENTRY", "/INCREMENTAL:NO", "/LTCG", "/FORCE:UNRESOLVED", "/OPT:REF", "/MAP:" + probe.wine_path(map_file), "/EXPORT:?run_extended_commands@Bullet@th20@@QAEXXZ", "/OUT:" + probe.wine_path(dll), *[probe.wine_path(objects[k]) for k in ("parent", "helper", "reflection", "native_floats")]]
        link_log = OUT / "BulletRunExtendedCommands-ltcg.link.log"
        result = subprocess.run(link_cmd, cwd=ROOT, env=env, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=240)
        link_log.write_text(result.stdout)
        if result.returncode != 0 or not dll.exists() or dll.stat().st_size == 0:
            raise RuntimeError(f"LTCG link failed; see {link_log}")
        commands["link"] = link_cmd
        receipt = {
            "compiler": "MSVC 19.44 / 14.44.35207",
            "helper_language_mode": "C++14",
            "parent_language_mode": "C++20",
            "ltcg": True,
            "sources": {k: {"path": str(v.relative_to(ROOT)), "sha256": sha256(v)} for k, v in SOURCES.items()},
            "objects": {k: {"path": str(v.relative_to(ROOT)), "bytes": v.stat().st_size, "sha256": sha256(v)} for k, v in objects.items()},
            "dll": {"path": str(dll.relative_to(ROOT)), "bytes": dll.stat().st_size, "sha256": sha256(dll)},
            "map": str(map_file.relative_to(ROOT)),
            "commands": commands,
        }
        receipt_path = OUT / "receipt.json"
        receipt_path.write_text(json.dumps(receipt, indent=2) + "\n")
        print(f"linked {dll.relative_to(ROOT)}: {dll.stat().st_size} bytes")
        print(f"receipt {receipt_path.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
