#!/usr/bin/env python3
"""Compare captured C2 local-node graphs after normalizing process pointers.

This is a structural diagnostic, not an exactness oracle. Pointer values that
refer to captured nodes are rewritten to stable node IDs; other process-heap
pointers are collapsed to an opaque external-pointer marker. Scalar fields,
node kinds, graph order, and pointer topology among captured nodes remain
visible in the comparison.
"""
from __future__ import annotations

import argparse
from collections import Counter
from dataclasses import dataclass
from pathlib import Path
import re
import struct

NODE_LINE = re.compile(r"^(\s*)(0x[0-9a-fA-F]+)\s+kind=(0x[0-9a-fA-F]+)\s*$")
GRAPH_FILE = re.compile(r"graph-(\d+)-([0-9a-fA-F]+)-([0-9a-fA-F]+)\.bin$")
EXTERNAL_POINTER = 0x7FFEFFFFFFFFFFFF
NODE_POINTER_BASE = 0x7FFF000000000000


@dataclass(frozen=True)
class Node:
    address: int
    depth: int
    kind: int
    data: bytes


def load_graph(directory: Path) -> list[Node]:
    graph_text = (directory / "node-graph.txt").read_text(encoding="utf-8")
    ordered: list[tuple[int, int, int]] = []
    seen: set[int] = set()
    for line in graph_text.splitlines():
        match = NODE_LINE.match(line)
        if not match:
            continue
        address = int(match.group(2), 16)
        if address in seen:
            continue
        seen.add(address)
        depth = len(match.group(1)) // 2
        kind = int(match.group(3), 16)
        ordered.append((address, depth, kind))

    files: dict[int, tuple[int, int, bytes]] = {}
    for path in directory.glob("graph-*.bin"):
        match = GRAPH_FILE.fullmatch(path.name)
        if not match:
            continue
        depth, kind, address = (int(value, 16) if index else int(value)
                                for index, value in enumerate(match.groups()))
        files[address] = (depth, kind, path.read_bytes())

    missing = [address for address, _, _ in ordered if address not in files]
    if missing:
        raise ValueError(
            f"{directory}: missing graph captures for "
            + ", ".join(hex(address) for address in missing)
        )

    address_to_id = {address: index for index, (address, _, _) in enumerate(ordered)}
    result: list[Node] = []
    for address, depth, kind in ordered:
        file_depth, file_kind, raw = files[address]
        if file_kind != kind:
            raise ValueError(
                f"{directory}: node {address:#x} kind mismatch "
                f"(graph text {kind:#x}, file {file_kind:#x})"
            )
        normalized = bytearray(raw)
        for offset in range(0, len(normalized) - 7, 8):
            value = struct.unpack_from("<Q", normalized, offset)[0]
            if value in address_to_id:
                struct.pack_into(
                    "<Q", normalized, offset,
                    NODE_POINTER_BASE | address_to_id[value],
                )
            elif 0x700000000000 <= value < 0x800000000000:
                struct.pack_into("<Q", normalized, offset, EXTERNAL_POINTER)
        result.append(Node(address, depth, kind, bytes(normalized)))
    return result


def differing_ranges(left: bytes, right: bytes) -> list[tuple[int, int]]:
    ranges: list[tuple[int, int]] = []
    limit = min(len(left), len(right))
    offset = 0
    while offset < limit:
        if left[offset] == right[offset]:
            offset += 1
            continue
        start = offset
        while offset < limit and left[offset] != right[offset]:
            offset += 1
        ranges.append((start, offset))
    if len(left) != len(right):
        ranges.append((limit, max(len(left), len(right))))
    return ranges


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("left", type=Path, help="first C2 local-nodes capture directory")
    parser.add_argument("right", type=Path, help="second C2 local-nodes capture directory")
    parser.add_argument("--max-nodes", type=int, default=40,
                        help="maximum differing nodes to print")
    args = parser.parse_args()
    if args.max_nodes < 0:
        parser.error("--max-nodes must be non-negative")

    left, right = load_graph(args.left), load_graph(args.right)
    print(f"node counts: {len(left)} / {len(right)}")
    print(f"left kinds:  {dict(Counter(node.kind for node in left))}")
    print(f"right kinds: {dict(Counter(node.kind for node in right))}")

    differences = 0
    for index in range(max(len(left), len(right))):
        if index >= len(left) or index >= len(right):
            differences += 1
            node = left[index] if index < len(left) else right[index]
            print(f"node#{index}: missing on one side (kind={node.kind:#06x})")
            continue
        a, b = left[index], right[index]
        if (a.depth, a.kind) != (b.depth, b.kind):
            differences += 1
            print(
                f"node#{index}: identity mismatch "
                f"left=({a.depth},{a.kind:#06x}) "
                f"right=({b.depth},{b.kind:#06x})"
            )
            continue
        ranges = differing_ranges(a.data, b.data)
        if not ranges:
            continue
        differences += 1
        if differences > args.max_nodes:
            continue
        print(
            f"node#{index} depth={a.depth} kind={a.kind:#06x} "
            f"left={a.address:#x} right={b.address:#x} "
            f"different_ranges={len(ranges)} "
            f"bytes={sum(end-start for start, end in ranges)}"
        )
        for start, end in ranges[:12]:
            print(
                f"  +{start:#04x}..{end:#04x}: "
                f"{a.data[start:min(end, start+16)].hex(' ')} -> "
                f"{b.data[start:min(end, start+16)].hex(' ')}"
            )
        if len(ranges) > 12:
            print(f"  ... {len(ranges)-12} more ranges")
    print(f"differing nodes: {differences}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
