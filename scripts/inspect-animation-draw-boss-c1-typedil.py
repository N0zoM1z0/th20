#!/usr/bin/env python3
"""Inspect captured MSVC C1 typed-IL segments for AnimationPoolOwner::draw.

This is intentionally a structural inspector, not a decoder for the opaque
C1 expression bytecode. It reports symbol offsets and candidate segment-2
references found in the identifier records without assigning opcode meaning.
"""
from __future__ import annotations

import argparse
from pathlib import Path
import struct

DEFAULT_NAMES = (
    "adjusted_scale", "quad_count", "second_color", "aux_half",
    "shape_width", "inherited_scale", "first_color",
)
TARGET_SYMBOL = b"?draw@AnimationPoolOwner@th20@@QAEHPAVAnimation@2@@Z"


def read_segments(directory: Path) -> list[bytes]:
    return [(directory / f"segment{i}.bin").read_bytes() for i in range(5)]


def candidate_references(record: bytes, segment2_size: int) -> list[tuple[int, int]]:
    result: list[tuple[int, int]] = []
    for offset in range(max(0, len(record) - 3)):
        value = struct.unpack_from("<I", record, offset)[0]
        if 0x10000 <= value < segment2_size:
            result.append((offset, value))
    return result


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path, help="directory containing segment0.bin..segment4.bin")
    parser.add_argument("--name", action="append", dest="names", help="identifier to inspect; repeatable")
    args = parser.parse_args()

    segments = read_segments(args.directory)
    print("C1 typed-IL segment sizes:", " ".join(f"{len(data):#x}" for data in segments))
    symbol_at = segments[0].find(TARGET_SYMBOL)
    print("AnimationPoolOwner::draw symbol:", f"segment0+{symbol_at:#x}" if symbol_at >= 0 else "not found")

    names = args.names or list(DEFAULT_NAMES)
    for name in names:
        needle = name.encode("ascii") + b"\x00"
        start = 0
        found = False
        while True:
            position = segments[1].find(needle, start)
            if position < 0:
                break
            found = True
            tail_start = position + len(needle)
            tail = segments[1][tail_start:tail_start + 32]
            refs = candidate_references(tail, len(segments[2]))
            if refs:
                relative, value = refs[-1]
                formatted = f"last candidate record+{relative:#x}->segment2+{value:#x}"
            else:
                formatted = "no candidate segment-2 reference"
            print(f"{name}: segment1+{position:#x}: {formatted}")
            start = position + 1
        if not found:
            print(f"{name}: not present in segment1")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
