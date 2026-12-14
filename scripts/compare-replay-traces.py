#!/usr/bin/env python3
"""Compare two capture-replay.py traces frame by frame.

Both captures record every gameplay calculation frame of the same replay, so
the sequences must be equal record for record: PlayerRecord (score and
counters), script_random and the player's float and fixed-point position,
compared as raw bytes. progress_random is recorded but not compared. The report gives the shared length, any
first difference with decoded context, and whether one trace ends early.

usage: scripts/repo-python scripts/compare-replay-traces.py REFERENCE CANDIDATE
       (names under build/game/replay/)
"""
from __future__ import annotations

import gzip
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
# progress_random also feeds title and menu animation, so its state at the
# first gameplay frame depends on wall-clock time; replays do not depend on it.
FIELDS = ("record", "script_random", "player")


def frames(name: str):
    with gzip.open(ROOT / "build/game/replay" / name / "frames.jsonl.gz", "rt") as stream:
        for line in stream:
            try:
                yield json.loads(line)
            except json.JSONDecodeError:
                return  # a capture stopped while writing its last line


def describe(frame: dict) -> dict:
    record = bytes.fromhex(frame["record"])
    player = bytes.fromhex(frame["player"])
    return {"score": struct.unpack("<Q", record[:8])[0],
            "script_engine": struct.unpack("<7I", bytes.fromhex(frame["script_random"]))[1],
            "progress_engine": struct.unpack("<7I", bytes.fromhex(frame["progress_random"]))[1],
            "position": struct.unpack("<3f", player[:12]), "fixed": struct.unpack("<2i", player[12:20])}


def main() -> int:
    if len(sys.argv) != 3:
        print(__doc__)
        return 2
    reference, candidate = sys.argv[1], sys.argv[2]
    count, difference, last = 0, None, None
    for a, b in zip(frames(reference), frames(candidate)):
        if any(a[f] != b[f] for f in FIELDS):
            fields = [f for f in FIELDS if a[f] != b[f]]
            difference = {"frame": count, "fields": fields, "reference": describe(a),
                          "candidate": describe(b), "previous": describe(last) if last else None}
            break
        last = a
        count += 1
    lengths = {name: sum(1 for _ in frames(name)) for name in (reference, candidate)}
    report = {"equal_frames": count, "lengths": lengths, "first_difference": difference,
              "final": describe(last) if last else None}
    print(json.dumps(report, indent=1))
    return 1 if difference else 0


if __name__ == "__main__":
    sys.exit(main())
