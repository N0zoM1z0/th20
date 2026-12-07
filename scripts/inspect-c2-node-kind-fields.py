#!/usr/bin/env python3
"""Print selected fields from captured C2 local-node graph records."""
from __future__ import annotations

import argparse
from pathlib import Path
import re
import struct

GRAPH_FILE = re.compile(r"graph-(\d+)-([0-9a-fA-F]+)-([0-9a-fA-F]+)\.bin$")
DEFAULT_FIELDS = (0x08, 0x0C, 0x20, 0x30, 0x38, 0x40, 0x48, 0x50,
                  0x58, 0x60, 0x68, 0x70, 0x78, 0x80, 0x88, 0x90,
                  0x98, 0xA0, 0xA8, 0xB0)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("directory", type=Path, help="C2 local-nodes capture directory")
    parser.add_argument("--kind", action="append", type=lambda value: int(value, 0),
                        help="node kind to print (repeatable; defaults to 0x0932 and 0x0933)")
    parser.add_argument("--fields", help="comma-separated hexadecimal field offsets")
    args = parser.parse_args()
    kinds = set(args.kind or (0x0932, 0x0933))
    fields = tuple(int(value, 0) for value in args.fields.split(",")) if args.fields else DEFAULT_FIELDS

    paths = []
    for path in args.directory.glob("graph-*.bin"):
        match = GRAPH_FILE.fullmatch(path.name)
        if not match:
            continue
        depth, kind, address = (int(match.group(1)), int(match.group(2), 16), int(match.group(3), 16))
        if kind in kinds:
            paths.append((depth, kind, address, path))

    if not paths:
        print("no matching graph nodes")
        return 1

    for depth, kind, address, path in sorted(paths):
        data = path.read_bytes()
        values = []
        for offset in fields:
            if offset + 8 <= len(data):
                value = struct.unpack_from("<Q", data, offset)[0]
                values.append(f"+{offset:03x}={value:#018x}")
        print(f"depth={depth} kind={kind:#06x} address={address:#x} {path.name}")
        print("  " + " ".join(values))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
