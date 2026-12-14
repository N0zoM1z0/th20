#!/usr/bin/env python3
"""Compare deterministic state traces written by run-game.py --trace.

Each trace is a sequence of stable (PlayerRecord, script_random) states,
sampled from outside the process, so either side may miss states. Two runs
follow the same deterministic path when:

- states seen by both appear in the same order, and
- after the first shared state with a score (the title phase before the
  demo depends on wall-clock time), every state seen by only one side lies
  between its neighbouring common
  states: its minstd_rand engine is reachable from the previous common state
  and reaches the next one, and its score lies between theirs. States
  between two shared states whose score drops belong to a demo change
  (reseeded engine, reset score) and are counted separately.

usage: scripts/repo-python scripts/compare-game-traces.py REFERENCE OTHER...
       (names of build/game/run/<name>/trace.json)
"""
from __future__ import annotations

import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
MODULUS, MULTIPLIER = 0x7FFFFFFF, 48271
MAX_STEPS = 200_000


def load(name: str) -> list[tuple[str, str]]:
    states: list[tuple[str, str]] = []
    for sample in json.loads((ROOT / "build/game/run" / name / "trace.json").read_text()):
        state = (sample["player_record"], sample["script_random"])
        if not states or states[-1] != state:
            states.append(state)
    return states


def score(state) -> int:
    return struct.unpack("<Q", bytes.fromhex(state[0])[:8])[0]


def engine(state) -> int:
    return struct.unpack("<7I", bytes.fromhex(state[1]))[1]


def steps(start: int, goal: int) -> int | None:
    value = start
    for count in range(MAX_STEPS + 1):
        if value == goal:
            return count
        value = value * MULTIPLIER % MODULUS
    return None


def between(previous, state, following) -> bool:
    a = steps(engine(previous), engine(state)) if previous else 0
    b = steps(engine(state), engine(following)) if following else 0
    low = score(previous) if previous else 0
    high = score(following) if following else score(state)
    return a is not None and b is not None and low <= score(state) <= high


def check(reference: list, other: list) -> dict:
    position = {state: index for index, state in enumerate(reference)}
    common = [state for state in other if state in position]
    ordered = all(position[a] < position[b] for a, b in zip(common, common[1:]))
    first = next((s for s in common if score(s)), None)
    last = common[-1] if common else None
    report = {"reference_states": len(reference), "states": len(other), "common": len(common),
              "common_in_order": ordered,
              "common_score_range": [score(first) if first else 0, score(last) if last else 0]}
    for side, sequence, counterpart in (("reference_only", reference, set(other)),
                                         ("other_only", other, set(reference))):
        unexplained = []
        boundary = 0
        # The title phase before the demo depends on wall-clock time; compare
        # from the first shared state with a score.
        start = sequence.index(first) if first in sequence else len(sequence)
        for index, state in enumerate(sequence):
            if index < start or state in counterpart:
                continue
            previous = next((sequence[i] for i in range(index - 1, -1, -1) if sequence[i] in counterpart), None)
            following = next((sequence[i] for i in range(index + 1, len(sequence)) if sequence[i] in counterpart), None)
            if previous is None or following is None:
                continue  # outside the shared window
            if score(following) < score(previous):
                # A demo ended between the two shared states: the engine is
                # reseeded and the score reset, so no chain links them.
                boundary += 1
                continue
            if not between(previous, state, following):
                unexplained.append(index)
        report[side + "_demo_boundary_states"] = boundary
        report[side + "_unexplained"] = len(unexplained)
        report[side + "_first_unexplained"] = unexplained[:5]
    return report


def main() -> int:
    if len(sys.argv) < 3:
        print(__doc__)
        return 2
    reference = load(sys.argv[1])
    failed = False
    for name in sys.argv[2:]:
        report = check(reference, load(name))
        print(name, json.dumps(report))
        failed |= not report["common_in_order"] or report["reference_only_unexplained"] \
            or report["other_only_unexplained"]
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
