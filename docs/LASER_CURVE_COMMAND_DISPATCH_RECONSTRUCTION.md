# Curve Laser command dispatcher reconstruction

## Native target and ownership

The Japanese TH20 1.00a Steamless target has a Curve-family virtual at
`0x004D0380` (vtable `0x00571214`, slot `+0x08`). Its native function body is
3,817 bytes. The dispatch is a 34-opcode byte-index table at `0x004D12BC`
feeding a 20-entry address table at `0x004D126C`; the tables and the small
inter-table gaps belong to the compiler contribution and must be compared with
the body, not treated as unrelated padding. The neighboring Curve virtual at
`0x004D3230` (`+0x14`) is a separate 2,665-byte initialization boss.

The Curve path-state object is a 0x3C-byte natural C++ record. Its leading
`next` and `previous` pointers form the native linked path; `field_08` and
`field_0c` are the start/end times; `field_10` selects one of three evaluation
modes; the remaining members hold the path vectors, angle, speed and mode
parameters. The adjacent `LaserCurveInf::field_136c` is not part of that
record. Keeping it separate preserves the 0x1370-byte concrete Curve object
and the native tail boundary.

The following dependencies are represented as ordinary C++ methods and have
independent native evidence in the canonical ledgers:

- `LaserCurvePathState` constructor at `0x004C82C0` (190 bytes)
- path-node allocator at `0x004C7F90` (57 bytes)
- `LaserCurveInf::append_path_node` at `0x004D5A90` (126 bytes)
- `LaserCurvePathState::evaluate` at `0x004D6390` (1,091 bytes)

The append operation links a newly allocated node after the current tail and
publishes the supplied time as the previous node's end and the new node's
start. The evaluator implements the three native path modes and writes the
position, speed and direction outputs. These helpers are useful dependencies
for the larger command interpreter, not substitutes for it.

## Root source frontier

`src/LaserCurveRunCommands.cpp` is the first natural C++ source for the full
`LaserCurveInf::slot_08` command interpreter. It covers the path-segment
commands, timer/velocity commands, animation and sound state, shot metadata
handoff, and the Curve-specific high-word command flags. It deliberately uses
the real path-node methods and ordinary C++ control flow; it contains no inline
assembly or synthetic padding.

**The 3,817-byte root is not yet accepted as exact.** Do not add an exact match
unit or exact credit until the complete function contribution, jump/index
tables, EH/GS data and every relocation replay with zero differences. In
particular, continue to compare the command-index update edges, path-node
lifetimes, float-to-integer operand conversions and the shared-shot cleanup
against the original x86 instructions. Keep the `0x004D3230` initialization
boss open as a separate major target.

## Next compiler investigation

Use the pinned x86 MSVC profile and compare the complete root contribution.
Align the original and candidate instructions by control flow and call targets,
then isolate the first divergence. Vary one real source hypothesis at a time:
path-node pointer reuse, operand conversion, branch orientation, and the
`shared_ptr`/shot-vector lifetime. Re-run only the Curve path providers and
root units affected by each source/header change; never substitute a prefix
comparison for the complete contribution.
