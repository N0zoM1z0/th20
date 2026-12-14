#!/usr/bin/env python3
"""Headless runtime smoke for a TH20 executable under Wine.

The game runs on a private Xvfb display with every Wine audio driver
disabled, in this game's own runtime prefix (.tools/wine-runtime), from a
run directory under build/ that links the original data files. Nothing is
shown on or played through the host. Screenshots of the virtual display are
written next to the log.

usage: scripts/repo-python scripts/run-game.py [--exe build/game/th20.exe]
       [--seconds 40] [--shots 4] [--keys z,z,z] [--name built]
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import shutil
import signal
import subprocess
import sys
import time
from pathlib import Path

from shared_runtime import command as shared_command

ROOT = Path(__file__).resolve().parents[1]
GAME_DATA = ROOT.parent / "game_exe"
PREFIX = ROOT / ".tools/wine-runtime"
# Only the ALSA driver stays enabled, and ALSA_CONFIG_PATH routes its default
# PCM to the null plugin: DirectSound gets a working device that discards
# every sample, so nothing reaches the host's audio.
AUDIO_OFF = "winepulse.drv,wineoss.drv,winecoreaudio.drv,winejack.drv=d"
ALSA_NULL = "pcm.!default { type null }\nctl.!default { type hw card 0 }\n"


# Deterministic, pointer-free game state: the first PlayerRecord inside
# Session::table and both GameRandom objects. Original addresses are the
# reference executable's; a rebuilt image resolves the same names in its map.
TRACE = {
    "player_record": ("?session@th20@@3USession@1@A", 0x005BA568, 0x88, 0xF0),
    "script_random": ("?script_random@th20@@3UGameRandom@1@A", 0x005BA4A8, 0, 0x1C),
    "progress_random": ("?progress_random@th20@@3UGameRandom@1@A", 0x005BA4C4, 0, 0x1C),
}
TARGET_SHA256 = "a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897"


def trace_addresses(exe: Path, table=None) -> dict[str, tuple[int, int]]:
    table = TRACE if table is None else table
    if hashlib.sha256(exe.read_bytes()).hexdigest() == TARGET_SHA256:
        return {name: (native + offset, size) for name, (_, native, offset, size) in table.items()}
    symbols = {}
    for line in exe.with_suffix(".map").read_text(errors="replace").splitlines():
        match = re.match(r"^\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\b", line)
        if match:
            symbols.setdefault(match.group(1), int(match.group(2), 16))
    return {name: (symbols[symbol] + offset, size) for name, (symbol, _, offset, size) in table.items()}


def find_game_process(run: Path) -> int | None:
    for entry in Path("/proc").iterdir():
        if not entry.name.isdigit():
            continue
        try:
            cmdline = (entry / "cmdline").read_bytes()
            environ = (entry / "environ").read_bytes()
        except OSError:
            continue
        if b"th20.exe" in cmdline and str(PREFIX).encode() in environ and b"wineserver" not in cmdline:
            try:
                with open(entry / "mem", "rb", buffering=0) as mem:
                    if os.pread(mem.fileno(), 2, 0x400000) == b"MZ":
                        return int(entry.name)
            except OSError:
                continue
    return None


def trace_state(pid: int, addresses: dict[str, tuple[int, int]], until: float) -> list[dict[str, str]]:
    samples: list[dict[str, str]] = []
    last = None
    with open(f"/proc/{pid}/mem", "rb", buffering=0) as mem:
        fd = mem.fileno()
        while time.monotonic() < until:
            try:
                first = tuple(os.pread(fd, size, address) for address, size in addresses.values())
                second = tuple(os.pread(fd, size, address) for address, size in addresses.values())
            except OSError:
                break
            if first == second and first != last:
                samples.append({name: value.hex() for name, value in zip(addresses, first)})
                last = first
            time.sleep(0.0005)
    return samples


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--exe", type=Path, default=ROOT / "build/game/th20.exe")
    parser.add_argument("--name", default="built")
    parser.add_argument("--seconds", type=float, default=40)
    parser.add_argument("--shots", type=int, default=4)
    parser.add_argument("--keys", default="", help="comma-separated xdotool keys sent after the first shot; sleep:N waits N seconds, down:K/up:K hold and release K, shot captures the display")
    parser.add_argument("--display", default=":97")
    parser.add_argument("--snapshot", action="append", default=[], metavar="SYMBOL:NATIVE:SIZE",
                        help="after the first shot, save SIZE bytes of SYMBOL (original: NATIVE) to snapshot.json")
    parser.add_argument("--trace", action="store_true",
                        help="after the key sequence, sample deterministic game state into trace.json")
    args = parser.parse_args()

    run = ROOT / "build/game/run" / args.name
    run.mkdir(parents=True, exist_ok=True)
    for name in ("th20.dat", "thbgm.dat"):
        link = run / name
        if not link.exists():
            link.symlink_to(GAME_DATA / name)
    exe = run / "th20.exe"
    shutil.copyfile(args.exe.resolve(), exe)
    for old in run.glob("shot*.png"):
        old.unlink()

    alsa = run / "asound-null.conf"
    alsa.write_text(ALSA_NULL)
    env = {k: v for k, v in os.environ.items() if k not in ("DISPLAY", "WAYLAND_DISPLAY", "PULSE_SERVER")}
    env.update(ALSA_CONFIG_PATH=str(alsa), PULSE_SERVER="unix:/nonexistent", DISPLAY=args.display, WINEDEBUG="-all", WINEDLLOVERRIDES=AUDIO_OFF + ";winemenubuilder.exe=d",
               WINEPREFIX=str(PREFIX), SDL_AUDIODRIVER="dummy")
    xvfb = subprocess.Popen(["Xvfb", args.display, "-screen", "0", "1280x960x24", "-nolisten", "tcp"],
                            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, start_new_session=True)
    time.sleep(1.5)
    log = (run / "wine.log").open("w")
    game = None
    try:
        game = subprocess.Popen(shared_command("wine", exe, prefix=PREFIX), cwd=run, env=env,
                                stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
        keys = [k for k in args.keys.split(",") if k]
        interval = args.seconds / max(args.shots, 1)
        for shot in range(args.shots):
            time.sleep(interval)
            if game.poll() is not None:
                print(f"process exited with {game.returncode} after {shot * interval + interval:.0f}s")
                break
            png = run / f"shot-{shot}.png"
            subprocess.run(f"xwd -root -display {args.display} | convert xwd:- {png}", shell=True,
                           env=env, stderr=subprocess.DEVNULL)
            print(f"screenshot {png.relative_to(ROOT)}")
            if shot == 0 and keys:
                for step, key in enumerate(keys):
                    if key == "shot":
                        png = run / f"shot-step{step:02d}.png"
                        subprocess.run(f"xwd -root -display {args.display} | convert xwd:- {png}", shell=True,
                                       env=env, stderr=subprocess.DEVNULL)
                        continue
                    if key.startswith("sleep:"):
                        time.sleep(float(key[6:]))
                        continue
                    if key.startswith(("down:", "up:")):
                        action, name = key.split(":", 1)
                        subprocess.run(["xdotool", "key" + action, name], env=env, stderr=subprocess.DEVNULL)
                        continue
                    subprocess.run(["xdotool", "keydown", key], env=env, stderr=subprocess.DEVNULL)
                    time.sleep(0.15)
                    subprocess.run(["xdotool", "keyup", key], env=env, stderr=subprocess.DEVNULL)
                    time.sleep(1.0)
            if shot == 0 and args.snapshot:
                pid = find_game_process(run)
                table = {}
                for item in args.snapshot:
                    symbol, native, size = item.rsplit(":", 2)
                    table[symbol] = (symbol, int(native, 16), 0, int(size, 0))
                saved = {}
                with open(f"/proc/{pid}/mem", "rb", buffering=0) as mem:
                    for name, (address, size) in trace_addresses(args.exe.resolve(), table).items():
                        saved[name] = {"address": hex(address), "bytes": os.pread(mem.fileno(), size, address).hex()}
                (run / "snapshot.json").write_text(json.dumps(saved, indent=1) + "\n")
                print(f"snapshot: {len(saved)} objects from pid {pid}")
            if shot == 0 and args.trace:
                pid = find_game_process(run)
                if pid is None:
                    print("trace: game process not found")
                else:
                    deadline = time.monotonic() + args.seconds - interval
                    samples = trace_state(pid, trace_addresses(args.exe.resolve()), deadline)
                    (run / "trace.json").write_text(json.dumps(samples) + "\n")
                    print(f"trace: {len(samples)} distinct states from pid {pid}")
                    break
        else:
            print(f"process still running after {args.seconds:.0f}s")
    finally:
        if game and game.poll() is None:
            os.killpg(game.pid, signal.SIGKILL)
        subprocess.run(shared_command("wineserver", "-k", prefix=PREFIX), env=env,
                       stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        os.killpg(xvfb.pid, signal.SIGKILL)
        log.close()
    print(f"log {(run / 'wine.log').relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.path.insert(0, str(ROOT / "scripts"))
    raise SystemExit(main())
