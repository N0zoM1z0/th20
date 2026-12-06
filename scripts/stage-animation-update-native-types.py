#!/usr/bin/env python3
"""Replay one native VM migration provider without replacing the accepted graph.

This uses the original source and object paths (MSVC lambda names can depend
on them) and the existing strict comparator. Complete passing object/receipt
pairs are saved at their original relative paths for the eventual migration.
"""
from __future__ import annotations

import argparse
import collections
import json
import os
from pathlib import Path
import shutil
import signal
import subprocess
import sys
import tomllib

from project import ROOT, digest

BASE = ROOT / ".analysis/native-vm-migration-staging"
ACTIVE = BASE / "active"
VALIDATED = BASE / "validated"
PATCHES = [
    ROOT / "scripts/animation-update-native-types-experiment.patch",
    ROOT / "scripts/animation-update-native-types-manifest.patch",
]
HEADERS = {"Animation.hpp", "Timer.hpp", "EnemyPattern.hpp"}


def run(*args):
    subprocess.run(args, cwd=ROOT, check=True)


def read_units():
    with (ROOT / "config/match-units.toml").open("rb") as f:
        return tomllib.load(f)["units"]


def scope():
    groups = collections.defaultdict(list)
    for name, unit in read_units().items():
        groups[unit["object"]].append((name, unit))
    affected = {}
    for obj, group in groups.items():
        receipt = ROOT / Path(obj).with_suffix(".receipt.json")
        data = json.loads(receipt.read_text())
        if any(Path(path).parent == ROOT / "src" and Path(path).name in HEADERS
               for path in data["headers"]):
            affected[obj] = group
    return affected


def list_scope():
    groups = scope()
    done = []
    pending = []
    for obj, group in groups.items():
        staged_obj = VALIDATED / obj
        staged_receipt = staged_obj.with_suffix(".receipt.json")
        if (staged_obj.is_file() and staged_receipt.is_file() and
                json.loads(staged_receipt.read_text())["object_sha256"] == digest(staged_obj)):
            done.append(group)
        else:
            pending.append(group)
    print(f"Staged existing providers: {len(done)}/{len(groups)} objects, "
          f"{sum(map(len, done))}/{sum(map(len, groups.values()))} units")
    print("Presence/hash only: use strict canonical unit comparison to validate receipts and relocations.")
    for group in sorted(pending, key=lambda g: (-len(g), g[0][1]["source"])):
        print(group[0][1]["source"], len(group))


def backup(path, existed):
    if path.is_file():
        dest = ACTIVE / "original" / path.relative_to(ROOT)
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(path, dest)
        existed[str(path.relative_to(ROOT))] = True
    else:
        existed[str(path.relative_to(ROOT))] = False


def restore():
    if not ACTIVE.exists():
        raise ValueError("no interrupted migration stage")
    state = json.loads((ACTIVE / "paths.json").read_text())
    # Preserve a subsequent independent edit instead of overwriting it.
    for name, hashes in state["input_hashes"].items():
        path = ROOT / name
        if digest(path) not in hashes:
            raise ValueError(f"migration recovery input changed: {name}; reconcile manually")
    for name, existed in state["paths"].items():
        path = ROOT / name
        if existed:
            path.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(ACTIVE / "original" / name, path)
        else:
            path.unlink(missing_ok=True)
    shutil.rmtree(ACTIVE)
    print("RESTORED original source inputs and protected canonical artifacts", flush=True)


def stage(source):
    if ACTIVE.exists():
        raise ValueError("interrupted stage exists; inspect and use --recover")
    source = source.removeprefix("./")
    if not source.startswith(("src/", "probes/")):
        source = "src/" + source
    if source != "src/AnimationUpdate39470.cpp" and not any(
            group[0][1]["source"] == source for group in scope().values()):
        raise ValueError(f"source is outside captured migration scope: {source}")
    inputs = sorted({ROOT / line[6:] for patch in PATCHES
                     for line in patch.read_text().splitlines() if line.startswith("--- a/")})
    for patch in PATCHES:
        run("git", "apply", "--check", "--unidiff-zero", str(patch))
    # Checkpoint only touched inputs; never reset the worktree.
    ACTIVE.mkdir(parents=True)
    state = {"paths": {}, "input_hashes": {}}
    for path in inputs:
        backup(path, state["paths"])
        state["input_hashes"][str(path.relative_to(ROOT))] = [digest(path)]
    state_path = ACTIVE / "paths.json"
    state_path.write_text(json.dumps(state, indent=2))
    try:
        for patch in PATCHES:
            run("git", "apply", "--unidiff-zero", str(patch))
            for path in inputs:
                hashes = state["input_hashes"][str(path.relative_to(ROOT))]
                value = digest(path)
                if value not in hashes:
                    hashes.append(value)
            state_path.write_text(json.dumps(state, indent=2))
        units = read_units()
        group = {name: unit for name, unit in units.items() if unit["source"] == source}
        assert group and len({u["object"] for u in group.values()}) == 1
        obj = ROOT / next(iter(group.values()))["object"]
        receipt = obj.with_suffix(".receipt.json")
        for path in (obj, receipt):
            backup(path, state["paths"])
        state_path.write_text(json.dumps(state, indent=2))
        run(sys.executable, "scripts/build.py", "--unit", next(iter(group)))
        for name in group:
            run(sys.executable, "scripts/compare-coff-function.py", "--unit", name)
        for path in (obj, receipt):
            dest = VALIDATED / path.relative_to(ROOT)
            dest.parent.mkdir(parents=True, exist_ok=True)
            shutil.copy2(path, dest)
        print(f"STAGED CANONICAL {source}: {len(group)} units", flush=True)
    finally:
        restore()


def interrupted(signum, _frame):
    raise SystemExit(128 + signum)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument("--source")
    group.add_argument("--list", action="store_true")
    group.add_argument("--recover", action="store_true")
    args = parser.parse_args()
    os.chdir(ROOT)
    for sig in (signal.SIGINT, signal.SIGTERM, signal.SIGHUP):
        signal.signal(sig, interrupted)
    if args.list:
        if ACTIVE.exists():
            raise ValueError("interrupted stage exists; recover before listing")
        list_scope()
    elif args.recover:
        restore()
    else:
        stage(args.source)


if __name__ == "__main__":
    main()
