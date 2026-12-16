# Laser parameter flag views and exact copy assignments

The Type0, Type1 and Type3 Laser parameter assignments now match in full
when their flag unions expose a four-byte aggregate view as well as the raw
32-bit word. Their existing C++ assignment bodies need no changes. Under
pinned MSVC 19.44.35211, C++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise
/sdl /EHsc, all three complete contributions and their canonical vector
relocations agree:

| Native entry | Owner | Bytes | Instruction heads | Flag offset |
|---|---|---:|---:|---:|
| `0x004C8FE0` | Type0 assignment | 236 | 82 | +0x34 |
| `0x004C8E90` | Type1 assignment | 324 | 112 | +0x5C |
| `0x004C8C90` | Type3 assignment | 216 | 76 | +0x38 |

## Finding and failed control

Each native body copies its flag word twice. The first copy reads the source
word before obtaining the destination pointer; the second follows the ordinary
scalar member schedule. Modeling both views as `uint32_t` preserved both stores
but produced six different instruction bytes in each function. The mismatch
was shared type information, rather than a missing copy or different extent.

A private full-width 32-bit bitfield control did read the source first, but
also emitted a destination read, AND with zero, OR and another pointer load.
For Type0 it produced 247 bytes instead of 236, so that hypothesis was rejected.
A trivial four-byte `LaserParameterFlags` aggregate reproduces the first
copy's schedule without those extra operations. The next raw-word assignment
then reproduces the second schedule. All 776 function bytes match across
three independently identified native owners; the aggregate probe also
matches under /fp:strict.

The aggregate is a source-level inference supported by the native copy pattern
and compiler results. Its original type name and bit meanings are unresolved.
The union offsets, object sizes, raw masks and existing source protocol are
unchanged. The already exact Type2 parameter assignment retains its separate
flag record and by-value return ABI.

## Complete comparison and validation

Each complete COFF contribution ends in RET 4 and includes its full native
instruction inventory. There is no shortened prefix, trailing table, GS field
or owned alignment in these three contributions. Each has one REL32 relocation
to the independently established PMR BulletCommand vector assignment at
`0x0047C570`, and no PE HIGHLOW fields. The comparisons cover the duplicate
stores, PMR assignment, trailing fields and reference return.

The canonical object is the existing
`build/gpt61-player-state-canonical/LaserParameters.obj`, rebuilt from the
public source and changed header with its original /fp:precise profile. The
three new units share this object with its 12 existing exact units; no duplicate
provider or source body is introduced. The captured header closure contains
79 existing units across 41 sources. The 15 units in this provider use the
fresh object; the other 67 existing units pass scoped cold builds. All 82/82
units pass across 41 fresh objects. Independent Line/Curve root EH metadata
and all three reconstructed +0x18 vtable checks also pass.

Private evidence is `.analysis/gpt61-laser-param-flags/`: the three attested
native listings, old source/header, rejected bitfield control, aggregate
probe, `accept_assignments.py`, `acceptance.log`, the affected-source/unit
lists and `{provider,consumer}-replay.log`. The constructor and command
interpreter metadata/vtable checks are retained alongside those logs.
The original object receipt remains beside the canonical object; current
receipts are produced only by fresh compiler runs.
