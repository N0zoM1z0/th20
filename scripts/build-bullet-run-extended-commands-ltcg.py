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
SOURCES = {
    "helper": ROOT / "src/BulletRunExtendedCommandsCxx14.cpp",
    "parent": ROOT / "src/BulletRunExtendedCommands.cpp",
    "reflection": ROOT / "src/BulletReflection.cpp",
    "bullet_draw": ROOT / "src/BulletDrawGroup.cpp",
    "bullet_draw_helper": ROOT / "src/BulletDrawRotationCxx14.cpp",
    "laser_rectangle_helper": ROOT / "src/LaserRectanglePolarCxx14.cpp",
    "laser_line_rectangle": ROOT / "src/LaserLineRectangleHits.cpp",
    "laser_infinite_rectangle": ROOT / "src/LaserInfiniteRectangleHits.cpp",
    "polygon_widths": ROOT / "src/AnimationPolygonWidths8.cpp",
    "native_floats": ROOT / "src/NativeFloatGlobals.cpp",
    "native_game_globals": ROOT / "src/NativeGameGlobals.cpp",
    "bullet_style_data": ROOT / "src/BulletStyleData.cpp",
    "sound_loading": ROOT / "src/SoundLoading.cpp",
}

# LTCG must see the same live callers/callees and COMDAT owners as the focused
# native parent. Compiling only the six focused TUs is targeted; omitting
# these already-built dependency objects from the link changes C2/LTCG's
# inlining, register allocation, and even the parent body length.
DEPENDENCIES = [
    ROOT / "build/core1052-canonical/GlyphMaskComposite2245.obj",
    ROOT / "build/core1114-canonical/GameFileExists157.obj",
    ROOT / "build/core141-canonical/BulletStyle.obj",
    ROOT / "build/core141-canonical/BulletValues.obj",
    ROOT / "build/core141-canonical/LockRegistry.obj",
    ROOT / "build/core141-canonical/DiagnosticAllocator.obj",
    ROOT / "build/core141-canonical/DebugMemoryResource.obj",
    ROOT / "build/core141-canonical/ShotMetadata.obj",
    ROOT / "build/core141-canonical/Timer.obj",
    ROOT / "build/core141-canonical/ClockScalar.obj",
    ROOT / "build/core238-canonical/TimerFloat.obj",
    ROOT / "build/core141-canonical/Vector3.obj",
    ROOT / "build/core145-canonical/GameRandom.obj",
    ROOT / "build/core145-canonical/GameRandomStream.obj",
    ROOT / "build/gptweb-rng-range/GameRandomRange.obj",
    ROOT / "build/core167-canonical/SoundEffects.obj",
    ROOT / "build/core195-canonical/LaserFactory.obj",
    ROOT / "build/core194-canonical/LaserRegistration.obj",
    ROOT / "build/gpt61-player-state-canonical/LaserLineConstructor.obj",
    ROOT / "build/gpt61-player-state-canonical/LaserInfiniteConstructor.obj",
    ROOT / "build/gpt61-player-state-canonical/LaserBeamConstructor.obj",
    ROOT / "build/gpt61-player-state-canonical/LaserCurveConstructor.obj",
    ROOT / "build/core577-canonical/ShotSharedPtrMoveLegacy.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/BulletEmitter.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/MotionMath.obj",
    ROOT / "build/core154-canonical/CollisionGeometry.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/Easing.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/ScalarMath.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/GeometryMetrics.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/PlayerDirection.obj",
    ROOT / "build/gpt61-player-state-canonical/Angle.obj",
    ROOT / "build/gpt61-player-state-canonical/Animation.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationBinding.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationCallback.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationFileScriptLoad.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationHandleRetire.obj",
    ROOT / "build/gpt61-player-state-canonical/BulletAimSelector.obj",
    ROOT / "build/gpt61-player-state-canonical/BulletCancel.obj",
    ROOT / "build/gptweb-bullet-cancel-handles/BulletCancelHandles.obj",
    ROOT / "build/gpt61-player-state-canonical/CardHudSpellCleanup71.obj",
    ROOT / "build/gpt61-player-state-canonical/BulletLifecycle.obj",
    ROOT / "build/gpt61-player-state-canonical/BulletController.obj",
    ROOT / "build/core178-canonical/EffectParameters.obj",
    ROOT / "build/gpt61-player-state-canonical/BulletDrops.obj",
    ROOT / "build/gpt61-player-state-canonical/BulletCollisionAnimationHelpers.obj",
    ROOT / "build/gpt61-player-state-canonical/ItemLifecycleAccess.obj",
    ROOT / "build/gpt61-player-state-canonical/EffectQueue.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationPoolAllocate.obj",
    ROOT / "build/native-view-index-owner/NativeViewIndexOwner.obj",
    ROOT / "build/gptweb-animation-vm-boss/AnimationUpdate39470-exact.obj",
    ROOT / "build/gptweb-drawboss-session/AnimationDrawBoss-exact.obj",
    ROOT / "build/core1139-canonical/GraphicsViewportClip284.obj",
    ROOT / "build/core1141-canonical/GraphicsPrepareDevice194.obj",
    ROOT / "build/core790-canonical/AnimationDrawFlush.obj",
    ROOT / "build/core986-canonical/AnimationGraphicsViewportSwitch280.obj",
    ROOT / "build/core987-canonical/AnimationGraphicsViewportForward30.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/GraphicsCameraMatrixBoss846.obj",
    ROOT / "build/gptweb-render-state-set/GraphicsRenderStateSet.obj",
    ROOT / "build/core141-canonical/WindowState.obj",
    ROOT / "build/core785-canonical/GraphicsDrawRenderStates.obj",
    ROOT / "build/core858-canonical/AnimationShapeOutline240.obj",
    ROOT / "build/core869-canonical/AnimationShapePoint375.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/AnimationShapeEllipticFan863.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/AnimationShapeEllipticLine660.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/AnimationShapeLineStrip2169.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/AnimationShapeRect1980.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/AnimationShapeRotatedRing1001.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/AnimationShapeTriangle1601.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/AnimationShapeTwoPoint1116.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationDrawAccess.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationDrawMesh2425.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationDrawMode6.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationDrawMode7.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationDrawMode8.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationDrawQuadModes.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationDrawStripMode11.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationDrawStripMode9.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationQuadTextureStates.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationRendererClassificationAction806.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationShapeAlternateFan809.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationShapeAlternateLine583.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationShapeAlternating899.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationShapePolarStrip766.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationShapeRing1468.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationShapeRoundedFan1174.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationShapeRoundedLine971.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationShapeSimpleFan755.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationShapeSimpleLine541.obj",
    ROOT / "build/gptweb-window-ctor/WindowLifetime.obj",
    ROOT / "build/gpt61-player-state-canonical/BulletDrawGroups.obj",
    ROOT / "build/gpt61-curve-rectangle/EnemyAnimation.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationSpriteAccess.obj",
    ROOT / "build/gpt61-player-state-canonical/RectangleCollisions.obj",
    ROOT / "build/gptweb-graphics-lifetime/GraphicsLifetime.obj",
    ROOT / "build/core180-canonical/Graphics.obj",
    ROOT / "build/core164-canonical/Worker.obj",
    ROOT / "build/core141-canonical/Configuration.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationFileSpawnChild604.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationFileSpawnChildUpdate619.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationFileSpriteApply.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationCornerProjectionDispatch244.obj",
    ROOT / "build/gpt61-player-state-canonical/BulletCollisionHandle.obj",
    ROOT / "build/gpt61-ascii-transition/Transition.obj",
    ROOT / "build/gpt61-player-state-canonical/TextLine.obj",
    ROOT / "build/gpt61-player-state-canonical/GameController.obj",
    ROOT / "build/gpt61-player-state-canonical/ParticleEffectInfoLookup26.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationParameters.obj",
    ROOT / "build/gpt61-origin-tangent-canonical/GraphicsCameraTanAdapter35.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationOperands.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationHandleRefresh118.obj",
    ROOT / "build/core1153-canonical/AnimationVector2CoordinateNormalize95.obj",
    ROOT / "build/gpt61-player-state-canonical/Motion.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationGeometry.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationColorConfig274.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationRGBInterpolation96.obj",
    ROOT / "build/core141-canonical/IntegerTriple.obj",
    ROOT / "build/core141-canonical/Color3.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationUpdates.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationFadeConfig86.obj",
    ROOT / "build/gpt61-player-state-canonical/AnimationVector2ConfigLeaves153.obj",
    ROOT / "build/core1170-canonical/TimerUnscaledAdvance59.obj",
    ROOT / "build/core141-canonical/Vector2.obj",
    ROOT / "build/core145-canonical/GameRandomAngle.obj",
    ROOT / "build/gpt61-player-state-canonical/BulletCommandAnimationHelpers.obj",
    ROOT / "build/gpt61-player-state-canonical/BulletFire.obj",
    ROOT / "build/gpt61-player-state-canonical/Bullet.obj",
    ROOT / "build/gpt61-player-state-canonical/Context.obj",
    ROOT / "build/gpt61-player-state-canonical/Session.obj",
    ROOT / "build/gpt61-player-state-canonical/Player.obj",
    ROOT / "build/gpt61-player-state-canonical/Enemy.obj",
    ROOT / "build/gpt61-player-state-canonical/EnemyVariables.obj",
    ROOT / "build/gpt61-player-state-canonical/EnemyResourceSelection.obj",
    ROOT / "build/gpt61-player-state-canonical/EnemySpawn.obj",
    ROOT / "build/gpt61-player-state-canonical/EnemySpawning.obj",
    ROOT / "build/gpt61-player-state-canonical/Interpolation.obj",
    ROOT / "build/gpt61-player-state-canonical/LaserParameters.obj",
    ROOT / "build/gpt61-player-state-canonical/MeshResourceAccess.obj",
]


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def capture_headers(probe, output: str) -> dict[str, str]:
    headers = {}
    for line in output.splitlines():
        if line.startswith("Note: including file:"):
            path = probe.native_include_path(line.split("Note: including file:", 1)[1].strip())
            headers[str(path.relative_to(ROOT) if path.is_relative_to(ROOT) else path)] = sha256(path)
    return headers


def select_dependencies(probe, lock: dict) -> list[dict]:
    """Reuse fresh canonical objects; refresh stale ones in the focused cache."""
    from project import load_manifest, source_tree_paths, verify_build_receipt

    units = load_manifest("match-units.toml")["units"]
    expected = {"compiler_hash": lock["files"]["bin/HostX64/x86/cl.exe"],
                "target_hash": load_manifest("target.toml")["target"]["sha256"],
                "source_paths": source_tree_paths()}
    selected = []
    for original in DEPENDENCIES:
        provider = str(original.relative_to(ROOT))
        owners = [unit for unit in units.values() if unit["object"] == provider]
        if len({(u["source"], tuple(u["profile"])) for u in owners}) != 1:
            raise ValueError(f"ambiguous focused dependency provider: {provider}")
        unit = owners[0]
        try:
            verify_build_receipt(unit, **expected)
            obj = original
        except (OSError, ValueError):
            obj = OUT / "dependencies" / original.name
            refreshed = {**unit, "object": str(obj.relative_to(ROOT))}
            try:
                verify_build_receipt(refreshed, **expected)
            except (OSError, ValueError):
                print(f"refreshing stale focused dependency: {unit['source']}", flush=True)
                probe.compile_probe(ROOT / unit["source"], obj, unit["profile"])
                verify_build_receipt(refreshed, **expected)
        selected.append({"path": str(obj.relative_to(ROOT)),
                         "provider": provider, "bytes": obj.stat().st_size,
                         "sha256": sha256(obj),
                         "receipt_sha256": sha256(obj.with_suffix(".receipt.json"))})
    return selected


def main() -> int:
    OUT.mkdir(parents=True, exist_ok=True)
    sys.path.insert(0, str(ROOT / "scripts"))
    spec = importlib.util.spec_from_file_location("compile_probe", ROOT / "scripts/compile-probe.py")
    if spec is None or spec.loader is None:
        raise RuntimeError("cannot load scripts/compile-probe.py")
    probe = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(probe)
    lock, vc = probe.attest_compiler()
    _, _, sdk = probe.toolchain_paths()
    env = probe.compiler_environment()
    cl = vc / "bin/HostX64/x86/cl.exe"
    linker = vc / "bin/HostX64/x86/link.exe"
    runtime_libraries = [
        vc / "lib/x86/libvcruntime.lib",
        vc / "lib/x86/libcmt.lib",
        sdk / "Lib" / lock["sdk_version"] / "ucrt/x86/libucrt.lib",
    ]
    missing_runtime_libraries = [path for path in runtime_libraries if not path.is_file()]
    if missing_runtime_libraries:
        raise RuntimeError("missing pinned x86 CRT libraries: " +
                           ", ".join(str(path.relative_to(ROOT)) for path in missing_runtime_libraries))
    dependencies = select_dependencies(probe, lock)

    profiles = {
        "helper": ["/std:c++14", "/Od", "/Ob1", "/GL", "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/EHs-c-"],
        "parent": ["/std:c++20", "/Od", "/Ob0", "/GL", "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/sdl", "/EHsc"],
        "reflection": ["/std:c++20", "/Od", "/Ob0", "/GL", "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/sdl", "/EHsc"],
        "native_floats": ["/std:c++20", "/Od", "/Ob0", "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/sdl", "/EHsc"],
        "native_game_globals": ["/std:c++20", "/Od", "/Ob0", "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/sdl", "/EHsc"],
        "bullet_style_data": ["/std:c++20", "/Od", "/Ob0", "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/sdl", "/EHsc"],
        "sound_loading": ["/std:c++20", "/Od", "/Ob0", "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/sdl", "/EHsc"],
        "role_analysis": ["/std:c++20", "/Od", "/Ob0", "/GS", "/Gy", "/Zl", "/arch:SSE2", "/fp:precise", "/sdl", "/EHsc"],
    }
    profiles["bullet_draw"] = [flag for flag in profiles["parent"] if flag != "/sdl"] + ["/sdl-"]
    profiles["bullet_draw_helper"] = profiles["helper"]
    profiles["laser_rectangle_helper"] = profiles["helper"]
    profiles["laser_line_rectangle"] = profiles["parent"]
    profiles["laser_infinite_rectangle"] = profiles["parent"]
    profiles["polygon_widths"] = profiles["native_floats"]
    objects = {}
    commands = {}
    headers = {}
    sources = {k: {"path": str(v.relative_to(ROOT)), "sha256": sha256(v)} for k, v in SOURCES.items()}
    with (ROOT / ".tools/compiler.lock").open("a+") as lock:
        fcntl.flock(lock, fcntl.LOCK_EX)
        for key, source in SOURCES.items():
            obj = OUT / (source.stem + ".obj")
            pdb = OUT / (source.stem + ".pdb")
            cmd = ["wine", str(cl), "/nologo", "/c", "/showIncludes", *profiles[key], "/I" + probe.wine_path(ROOT / "src"), probe.wine_path(source), "/Fo" + probe.wine_path(obj), "/Fd" + probe.wine_path(pdb)]
            log = OUT / (source.stem + ".compile.log")
            result = subprocess.run(cmd, cwd=ROOT, env=env, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=240)
            log.write_text(result.stdout)
            if result.returncode != 0 or not obj.exists() or obj.stat().st_size == 0:
                raise RuntimeError(f"compile failed for {source.name}; see {log}")
            headers[key] = capture_headers(probe, result.stdout)
            objects[key] = obj
            commands[key] = cmd
            print(f"compiled {source.name}: {obj.stat().st_size} bytes")

        # Keep a conventional COFF view of the same parent for relocation-role
        # analysis. It is deliberately not a link input: the actual candidate
        # still comes from the full-context LTCG build below.
        analysis_obj = OUT / "BulletRunExtendedCommands-analysis.obj"
        analysis_pdb = OUT / "BulletRunExtendedCommands-analysis.pdb"
        analysis_cmd = ["wine", str(cl), "/nologo", "/c", "/showIncludes", *profiles["role_analysis"],
                        "/I" + probe.wine_path(ROOT / "src"),
                        probe.wine_path(SOURCES["parent"]),
                        "/Fo" + probe.wine_path(analysis_obj),
                        "/Fd" + probe.wine_path(analysis_pdb)]
        analysis_log = OUT / "BulletRunExtendedCommands-analysis.compile.log"
        result = subprocess.run(analysis_cmd, cwd=ROOT, env=env, text=True,
                                 stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=240)
        analysis_log.write_text(result.stdout)
        if result.returncode != 0 or not analysis_obj.exists() or analysis_obj.stat().st_size == 0:
            raise RuntimeError(f"role-analysis compile failed; see {analysis_log}")
        headers["role_analysis"] = capture_headers(probe, result.stdout)
        commands["role_analysis"] = analysis_cmd
        print(f"compiled non-LTCG role-analysis parent: {analysis_obj.stat().st_size} bytes")

        dll = OUT / "BulletRunExtendedCommands-ltcg.dll"
        map_file = OUT / "BulletRunExtendedCommands-ltcg.map"
        link_inputs = [objects[k] for k in ("parent", "helper", "reflection", "native_floats", "native_game_globals", "sound_loading", "bullet_style_data", "laser_line_rectangle", "laser_infinite_rectangle", "laser_rectangle_helper", "polygon_widths", "bullet_draw", "bullet_draw_helper")] + [ROOT / d["path"] for d in dependencies] + runtime_libraries
        link_cmd = ["wine", str(linker), "/NOLOGO", "/MACHINE:X86", "/DLL", "/NOENTRY", "/INCREMENTAL:NO", "/LTCG", "/CGTHREADS:1", "/FORCE:UNRESOLVED", "/OPT:REF", "/MAP:" + probe.wine_path(map_file), "/EXPORT:?run_extended_commands@Bullet@th20@@QAEXXZ", "/EXPORT:?draw_group@BulletController@th20@@QAEHH@Z", "/EXPORT:?draw_groups@BulletController@th20@@QAEHXZ", "/EXPORT:?count_rectangle_hits@LaserLineInf@th20@@UAEHABUVector3@2@0MHHPAH@Z", "/EXPORT:?count_rectangle_hits@LaserInfiniteInf@th20@@UAEHABUVector3@2@0MHHPAH@Z", "/OUT:" + probe.wine_path(dll), *[probe.wine_path(path) for path in link_inputs]]
        link_log = OUT / "BulletRunExtendedCommands-ltcg.link.log"
        result = subprocess.run(link_cmd, cwd=ROOT, env=env, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=240)
        link_log.write_text(result.stdout)
        if result.returncode != 0 or not dll.exists() or dll.stat().st_size == 0:
            raise RuntimeError(f"LTCG link failed; see {link_log}")
        commands["link"] = link_cmd
        if any(sha256(ROOT / row["path"]) != row["sha256"] for row in sources.values()):
            raise RuntimeError("focused source changed during compilation")
        if any(sha256(ROOT / name) != digest for group in headers.values() for name, digest in group.items()):
            raise RuntimeError("focused header changed during compilation")
        receipt = {
            "compiler": "MSVC 19.44 / 14.44.35207",
            "helper_language_mode": "C++14",
            "parent_language_mode": "C++20",
            "ltcg": True,
            "sources": sources,
            "headers": headers,
            "objects": {k: {"path": str(v.relative_to(ROOT)), "bytes": v.stat().st_size, "sha256": sha256(v)} for k, v in objects.items()},
            "dependencies": dependencies,
            "runtime_libraries": [{"path": str(v.relative_to(ROOT)), "bytes": v.stat().st_size, "sha256": sha256(v)} for v in runtime_libraries],
            "role_analysis_object": {"path": str(analysis_obj.relative_to(ROOT)),
                                     "bytes": analysis_obj.stat().st_size,
                                     "sha256": sha256(analysis_obj)},
            "dll": {"path": str(dll.relative_to(ROOT)), "bytes": dll.stat().st_size, "sha256": sha256(dll)},
            "map": str(map_file.relative_to(ROOT)),
            "map_sha256": sha256(map_file),
            "commands": commands,
        }
        receipt_path = OUT / "receipt.json"
        receipt_path.write_text(json.dumps(receipt, indent=2) + "\n")
        print(f"linked {dll.relative_to(ROOT)}: {dll.stat().st_size} bytes")
        print(f"receipt {receipt_path.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
