#!/usr/bin/env python3
"""Compare two captured MSVC C1 typed-IL five-segment objects byte-for-byte."""
from __future__ import annotations

import argparse
import hashlib
from pathlib import Path


def load(directory: Path) -> list[bytes]:
    return [(directory / f"segment{i}.bin").read_bytes() for i in range(5)]


def runs(left: bytes, right: bytes) -> list[tuple[int, int]]:
    limit = min(len(left), len(right))
    result: list[tuple[int, int]] = []
    offset = 0
    while offset < limit:
        if left[offset] == right[offset]:
            offset += 1
            continue
        start = offset
        while offset < limit and left[offset] != right[offset]:
            offset += 1
        result.append((start, offset))
    return result


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("left", type=Path, help="directory containing segment0.bin..segment4.bin")
    parser.add_argument("right", type=Path, help="second captured segment directory")
    parser.add_argument("--max-runs", type=int, default=32, help="maximum byte-difference runs to print")
    args = parser.parse_args()
    if args.max_runs < 0:
        parser.error("--max-runs must be non-negative")

    left, right = load(args.left), load(args.right)
    for index, (a, b) in enumerate(zip(left, right)):
        ah = hashlib.sha256(a).hexdigest()
        bh = hashlib.sha256(b).hexdigest()
        if a == b:
            print(f"segment{index}: identical size={len(a):#x} sha256={ah}")
            continue
        changes = runs(a, b)
        changed = sum(end - start for start, end in changes)
        print(
            f"segment{index}: DIFFERENT sizes={len(a):#x}/{len(b):#x} "
            f"changed_bytes={changed} runs={len(changes)} "
            f"sha256={ah}/{bh}"
        )
        for start, end in changes[:args.max_runs]:
            print(
                f"  [{start:#x},{end:#x}) len={end-start:#x} "
                f"left={a[start:min(end, start+16)].hex()} "
                f"right={b[start:min(end, start+16)].hex()}"
            )
        if len(changes) > args.max_runs:
            print(f"  ... {len(changes)-args.max_runs} more runs")
        if len(a) != len(b):
            print(f"  common-length comparison ended at {min(len(a), len(b)):#x}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
