#!/usr/bin/env python3
"""Capture every gameplay calculation frame of a TH20 replay under Wine.

A hardware execute breakpoint on the player's per-frame update callback stops
the game once per calculation frame; the tracer then reads deterministic,
pointer-free state with process_vm_readv: the first PlayerRecord (score and
counters), both GameRandom objects and the player's float and fixed-point
position. No executable byte is written. The original resolves these through
its own addresses; a rebuilt executable through its linker map.

The game runs on a private Xvfb display with Mesa's LP_NO_RAST (draw calls
run, pixels are not rasterized), an ALSA null PCM and this game's runtime
prefix. Menu keys go through xdotool. After the first gameplay frame, an
optional preload library (replay-clock.c) scales CLOCK_MONOTONIC_RAW so the
game stops waiting for frame pacing. The capture ends when no gameplay frame
arrives for --idle seconds or the score drops (a new game, such as an attract
demo, has started after the replay).

usage: scripts/repo-python scripts/capture-replay.py --replay FILE.rpy --name NAME
       [--exe build/game/th20.exe] [--clock-rate 64] [--timeout 3600]
"""
from __future__ import annotations

import argparse
import ctypes
import gzip
import hashlib
import json
import os
import re
import shutil
import signal
import subprocess
import sys
import threading
import time
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
GAME_DATA = ROOT.parent / "game_exe"
PREFIX = ROOT / ".tools/wine-runtime"
TARGET_SHA256 = "a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897"
AUDIO_OFF = "winepulse.drv,wineoss.drv,winecoreaudio.drv,winejack.drv=d;winemenubuilder.exe=d"
ALSA_NULL = "pcm.!default { type null }\nctl.!default { type hw card 0 }\n"
MENU_KEYS = "sleep:12,Return,sleep:12,Down,Down,Down,z,sleep:3,z,sleep:3,z"
# Original addresses and the names a linked map gives the same objects.
BOUNDARY = ("?player_state_frame_callback@th20@@YAHPAX@Z", 0x004FEDA0)
STATE = {
    "record": ("?session@th20@@3USession@1@A", 0x005BA568, 0x88, 0xF0),
    "script_random": ("?script_random@th20@@3UGameRandom@1@A", 0x005BA4A8, 0, 0x1C),
    "progress_random": ("?progress_random@th20@@3UGameRandom@1@A", 0x005BA4C4, 0, 0x1C),
}
PLAYER_POSITION = (0x614, 0x14)  # Vector3 position, IntPoint fixed_position

libc = ctypes.CDLL(None, use_errno=True)
libc.ptrace.restype = ctypes.c_long
libc.ptrace.argtypes = (ctypes.c_uint, ctypes.c_int, ctypes.c_void_p, ctypes.c_void_p)
libc.process_vm_readv.restype = ctypes.c_ssize_t
DEBUG_REGISTERS = 848  # offsetof(struct user, u_debugreg) on x86-64


def ptrace(request: int, pid: int, address: int = 0, data: int = 0) -> int:
    ctypes.set_errno(0)
    result = libc.ptrace(request, pid, ctypes.c_void_p(address), ctypes.c_void_p(data))
    if result == -1 and ctypes.get_errno():
        raise OSError(ctypes.get_errno(), f"ptrace request {request}")
    return result


class IOVec(ctypes.Structure):
    _fields_ = [("base", ctypes.c_void_p), ("length", ctypes.c_size_t)]


class Registers(ctypes.Structure):
    _fields_ = [(name, ctypes.c_ulonglong) for name in (
        "r15", "r14", "r13", "r12", "rbp", "rbx", "r11", "r10", "r9", "r8", "rax", "rcx", "rdx",
        "rsi", "rdi", "orig_rax", "rip", "cs", "eflags", "rsp", "ss", "fs_base", "gs_base", "ds", "es",
        "fs", "gs")]


def read(pid: int, address: int, size: int) -> bytes:
    buffer = ctypes.create_string_buffer(size)
    local, remote = IOVec(ctypes.addressof(buffer), size), IOVec(address, size)
    if libc.process_vm_readv(pid, ctypes.byref(local), 1, ctypes.byref(remote), 1, 0) != size:
        raise OSError(ctypes.get_errno(), f"cannot read {size} bytes at {address:#x}")
    return buffer.raw


def addresses(exe: Path) -> tuple[int, dict[str, tuple[int, int]], str]:
    if hashlib.sha256(exe.read_bytes()).hexdigest() == TARGET_SHA256:
        return BOUNDARY[1], {k: (a + o, s) for k, (_, a, o, s) in STATE.items()}, "original"
    symbols = {}
    for line in exe.with_suffix(".map").read_text(errors="replace").splitlines():
        match = re.match(r"^\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\b", line)
        if match:
            symbols.setdefault(match.group(1), int(match.group(2), 16))
    return (symbols[BOUNDARY[0]], {k: (symbols[n] + o, s) for k, (n, _, o, s) in STATE.items()},
            hashlib.sha256(exe.with_suffix(".map").read_bytes()).hexdigest())


def send_keys(sequence: str, env: dict, stop: threading.Event) -> None:
    for key in [k for k in sequence.split(",") if k]:
        if stop.is_set():
            return
        if key.startswith("sleep:"):
            stop.wait(float(key[6:]))
            continue
        subprocess.run(["xdotool", "keydown", key], env=env, stderr=subprocess.DEVNULL)
        time.sleep(0.15)
        subprocess.run(["xdotool", "keyup", key], env=env, stderr=subprocess.DEVNULL)
        time.sleep(0.6)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--replay", type=Path, required=True)
    parser.add_argument("--name", required=True)
    parser.add_argument("--exe", type=Path, default=ROOT / "build/game/th20.exe")
    parser.add_argument("--clock-rate", type=int, default=64)
    parser.add_argument("--keys", default=MENU_KEYS)
    parser.add_argument("--timeout", type=float, default=3600)
    parser.add_argument("--idle", type=float, default=30)
    parser.add_argument("--first-frame", type=float, default=300,
                        help="give up when no gameplay frame arrives this long after start (menu input missed)")
    parser.add_argument("--display", default=":96")
    args = parser.parse_args()
    if os.uname().machine != "x86_64":
        parser.error("the ptrace register layout requires a Linux x86-64 host")

    exe_source = args.exe.resolve()
    boundary, state, identity = addresses(exe_source)
    attest = expected_bytes(exe_source.read_bytes(), boundary)  # boundary bytes, checked once mapped
    out = ROOT / "build/game/replay" / args.name
    if out.exists():
        shutil.rmtree(out)
    run = out / "run"
    run.mkdir(parents=True)
    for name in ("th20.dat", "thbgm.dat"):
        (run / name).symlink_to(GAME_DATA / name)
    shutil.copyfile(exe_source, run / "th20.exe")
    replays = next(PREFIX.glob("drive_c/users/*/AppData/Roaming/ShanghaiAlice/th20"), None)
    if replays is None:
        raise SystemExit("run scripts/run-game.py once to initialize the runtime prefix")
    (replays / "replay").mkdir(exist_ok=True)
    for old in (replays / "replay").glob("*.rpy"):
        old.unlink()
    shutil.copyfile(args.replay, replays / "replay/th20_01.rpy")
    (out / "asound-null.conf").write_text(ALSA_NULL)
    clock = out / "replay-clock.so"
    subprocess.run(["gcc", "-m32", "-shared", "-fPIC", "-nostdlib", "-O2",
                    str(ROOT / "scripts/replay-clock.c"), "-o", str(clock)], check=True)
    gate = out / "clock-gate"

    from shared_runtime import command as shared_command  # noqa: F401  (documents the shared Wine)
    spec = json.loads((ROOT / ".tools/shared-runtimes.json").read_text())
    wine = Path(subprocess.check_output([sys.executable, "-c",
        "import importlib.util,sys;s=importlib.util.spec_from_file_location('f',sys.argv[1]);"
        "m=importlib.util.module_from_spec(s);s.loader.exec_module(m);print(m.installation('wine'))",
        str(ROOT / ".tools/factory-runtime.py")], text=True).strip()) / "bin/wine"
    env = {k: v for k, v in os.environ.items() if k not in ("DISPLAY", "WAYLAND_DISPLAY", "PULSE_SERVER")}
    env.update(DISPLAY=args.display, WINEPREFIX=str(PREFIX), WINEARCH=spec.get("wine_arch", "win32"),
               WINEDEBUG="-all", WINEDLLOVERRIDES=AUDIO_OFF, ALSA_CONFIG_PATH=str(out / "asound-null.conf"),
               PULSE_SERVER="unix:/nonexistent", LP_NO_RAST="1", GALLIUM_DRIVER="llvmpipe")
    if args.clock_rate > 1:
        env.update(LD_PRELOAD=str(clock), TH20_REPLAY_CLOCK_RATE=str(args.clock_rate),
                   TH20_REPLAY_CLOCK_GATE=str(gate))

    xvfb = subprocess.Popen(["Xvfb", args.display, "-screen", "0", "1280x960x24", "-nolisten", "tcp"],
                            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, start_new_session=True)
    time.sleep(1.5)
    child = subprocess.Popen([str(wine), "th20.exe"], cwd=run, env=env,
                             preexec_fn=lambda: ptrace(0, 0), stdout=(out / "wine.log").open("w"),
                             stderr=subprocess.STDOUT)
    stop = threading.Event()
    keys = threading.Thread(target=send_keys, args=(args.keys, env, stop), daemon=True)
    frames = gzip.open(out / "frames.jsonl.gz", "wt")
    count, installed, start = 0, False, time.monotonic()
    last_frame = None
    last_score = 0
    installed_at = None
    result = "timeout"
    try:
        _, status = os.waitpid(child.pid, 0)
        ptrace(0x4200, child.pid, 0, 0x10 | 0x100000)  # TRACEEXEC | EXITKILL
        ptrace(7, child.pid)
        keys.start()
        while time.monotonic() - start < args.timeout:
            if installed:
                waited, status = os.waitpid(child.pid, os.WNOHANG)
                if not waited:
                    if not count and time.monotonic() - start > args.first_frame:
                        result = "no gameplay frame (menu input missed)"
                        break
                    if last_frame and time.monotonic() - last_frame > args.idle:
                        result = "replay ended"
                        break
                    time.sleep(0.0005)
                    continue
            else:
                time.sleep(0.1)
                waited, status = os.waitpid(child.pid, os.WNOHANG)
                if not waited:
                    os.kill(child.pid, signal.SIGSTOP)
                    _, status = os.waitpid(child.pid, 0)
            if os.WIFEXITED(status) or os.WIFSIGNALED(status):
                result = f"game exited ({os.waitstatus_to_exitcode(status)})"
                break
            stopped = os.WSTOPSIG(status)
            event = status >> 16
            if not installed:
                try:
                    mapped = read(child.pid, boundary, 8) == attest
                except OSError:
                    mapped = False
                if mapped:
                    ptrace(6, child.pid, DEBUG_REGISTERS, boundary)
                    ptrace(6, child.pid, DEBUG_REGISTERS + 7 * 8, 1)  # DR7: local enable, execute
                    installed = True
                    installed_at = round(time.monotonic() - start, 1)
            elif stopped == signal.SIGTRAP and not event:
                dr6 = ptrace(3, child.pid, DEBUG_REGISTERS + 6 * 8)
                registers = Registers()
                ptrace(12, child.pid, 0, ctypes.addressof(registers))
                if dr6 & 1 and registers.rip & 0xFFFFFFFF == boundary:
                    owner = int.from_bytes(read(child.pid, (registers.rsp & 0xFFFFFFFF) + 4, 4), "little")
                    record = {k: read(child.pid, a, s).hex() for k, (a, s) in state.items()}
                    score = int.from_bytes(bytes.fromhex(record["record"])[:8], "little")
                    if score < last_score:
                        # A new game (an attract demo after the replay returned
                        # to the title) has started.
                        result = "replay ended"
                        break
                    last_score = score
                    record["player"] = read(child.pid, owner + PLAYER_POSITION[0], PLAYER_POSITION[1]).hex()
                    frames.write(json.dumps(record) + "\n")
                    count += 1
                    if count == 1:
                        gate.touch()
                    last_frame = time.monotonic()
                    if count % 20000 == 0:
                        print(f"{count} frames", flush=True)
                    ptrace(6, child.pid, DEBUG_REGISTERS + 6 * 8, 0)
                    registers.eflags |= 0x10000  # resume flag: run the trapped instruction once
                    ptrace(13, child.pid, 0, ctypes.addressof(registers))
                    stopped = 0
            ptrace(7, child.pid, 0, 0 if event or stopped in (signal.SIGSTOP, 0) else stopped)
    finally:
        stop.set()
        frames.close()
        if child.poll() is None:
            os.kill(child.pid, signal.SIGKILL)
            try:
                os.waitpid(child.pid, 0)
            except ChildProcessError:
                pass
        subprocess.run([str(wine.with_name("wineserver")), "-k"], env=env,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        os.killpg(xvfb.pid, signal.SIGKILL)
        shutil.rmtree(run, ignore_errors=True)
    metadata = {"executable": str(args.exe), "identity": identity, "replay": str(args.replay),
                "replay_sha256": hashlib.sha256(args.replay.read_bytes()).hexdigest(),
                "clock_rate": args.clock_rate, "breakpoint_installed_at": installed_at,
                "frames": count, "result": result,
                "seconds": round(time.monotonic() - start, 1)}
    (out / "metadata.json").write_text(json.dumps(metadata, indent=1) + "\n")
    print(json.dumps(metadata))
    return 0 if result == "replay ended" and count else 1


def expected_bytes(image: bytes, address: int) -> bytes:
    import pefile
    pe = pefile.PE(data=image, fast_load=True)
    return pe.get_data(address - pe.OPTIONAL_HEADER.ImageBase, 8)


if __name__ == "__main__":
    raise SystemExit(main())
