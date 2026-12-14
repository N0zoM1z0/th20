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
import os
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


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--exe", type=Path, default=ROOT / "build/game/th20.exe")
    parser.add_argument("--name", default="built")
    parser.add_argument("--seconds", type=float, default=40)
    parser.add_argument("--shots", type=int, default=4)
    parser.add_argument("--keys", default="", help="comma-separated xdotool keys sent after the first shot; sleep:N waits N seconds, down:K/up:K hold and release K")
    parser.add_argument("--display", default=":97")
    args = parser.parse_args()

    run = ROOT / "build/game/run" / args.name
    run.mkdir(parents=True, exist_ok=True)
    for name in ("th20.dat", "thbgm.dat"):
        link = run / name
        if not link.exists():
            link.symlink_to(GAME_DATA / name)
    exe = run / "th20.exe"
    shutil.copyfile(args.exe.resolve(), exe)
    for old in run.glob("shot-*.png"):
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
                for key in keys:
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
