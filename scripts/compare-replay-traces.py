#!/usr/bin/env python3
"""Compare two capture-replay.py traces of the same replay.

Each trace holds every gameplay calculation frame: PlayerRecord (score and
counters), script_random and the player's float and fixed-point position,
compared as raw bytes. progress_random is recorded but not compared: it also
feeds title and menu animation, so its state at the first gameplay frame
depends on wall-clock time; replays do not depend on it.

Two results are reported:

- strict: frames equal from the start, and the first difference;
- runs: both traces collapsed into runs of identical consecutive states. The
  state sequences must be equal. A run whose length differs is listed with its
  frame positions and score. Between stages the player waits with a frozen
  state while the next stage loads on a worker thread; how many of those
  frames precede the stage's RNG seed depends on load timing, so equal state
  sequences with different waiting runs there are the expected outcome.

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
FIELDS = ("record", "script_random", "player")


def frames(name: str) -> list[tuple[str, str, str]]:
    result = []
    with gzip.open(ROOT / "build/game/replay" / name / "frames.jsonl.gz", "rt") as stream:
        for line in stream:
            try:
                frame = json.loads(line)
            except json.JSONDecodeError:
                break  # a capture stopped while writing its last line
            result.append(tuple(frame[f] for f in FIELDS))
    return result


def describe(state) -> dict:
    record, rng, player = (bytes.fromhex(x) for x in state)
    return {"score": struct.unpack("<Q", record[:8])[0], "script_engine": struct.unpack("<7I", rng)[1],
            "position": struct.unpack("<3f", player[:12]), "fixed": struct.unpack("<2i", player[12:20])}


def runs(sequence) -> list[tuple[tuple, int, int]]:
    out: list[list] = []
    for index, state in enumerate(sequence):
        if out and out[-1][0] == state:
            out[-1][1] += 1
        else:
            out.append([state, 1, index])
    return [tuple(r) for r in out]


def main() -> int:
    if len(sys.argv) != 3:
        print(__doc__)
        return 2
    a, b = frames(sys.argv[1]), frames(sys.argv[2])
    strict = next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
    ra, rb = runs(a), runs(b)
    divergence = next((i for i, (x, y) in enumerate(zip(ra, rb)) if x[0] != y[0]), None)
    if divergence is None and len(ra) != len(rb):
        divergence = min(len(ra), len(rb))
    shared = divergence if divergence is not None else len(ra)
    lengths = [{"run": i, "reference_frame": x[2], "candidate_frame": y[2], "reference_length": x[1],
                "candidate_length": y[1], **describe(x[0])}
               for i, (x, y) in enumerate(zip(ra[:shared], rb[:shared])) if x[1] != y[1]]
    report = {
        "frames": {"reference": len(a), "candidate": len(b)},
        "strict_equal_prefix": strict,
        "state_runs": {"reference": len(ra), "candidate": len(rb)},
        "state_sequences_equal": divergence is None,
        "run_length_differences": lengths,
        "divergence": None if divergence is None else {
            "run": divergence,
            "reference": describe(ra[divergence][0]) if divergence < len(ra) else None,
            "candidate": describe(rb[divergence][0]) if divergence < len(rb) else None,
            "reference_frame": ra[divergence][2] if divergence < len(ra) else None},
        "final": describe(a[-1]) if a else None,
    }
    print(json.dumps(report, indent=1))
    return 0 if divergence is None else 1


if __name__ == "__main__":
    sys.exit(main())
