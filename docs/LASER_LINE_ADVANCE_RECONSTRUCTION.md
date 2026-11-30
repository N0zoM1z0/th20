# Line Laser command draining, motion and culling

`LaserLineInf::slot_18` at `0x004D7750` matches its complete 1,484-byte native
contribution under pinned MSVC 19.44.35211, C++20 /Od /Ob0 /GS /Gy /Zl
/arch:SSE2 /fp:strict /sdl /EHsc. Native Line vtable `0x00571148 + 0x18`
independently identifies the entry. All 427 instruction heads, the 0xA0
frame, GS check and RET are included; this owner has no trailing table.

## Commands and motion

Flag bit 5 suppresses repeated work. A first call sets it, clears bit 6 and
runs the command interpreter. Like Curve, the method accumulates transition
counts and retries while a command advances. The Line-specific active mask
includes bit 21 for slot +0x58 (`advance_command10`) and omits Curve's bit 31
and bit 8 steppers. Its other families use slots +0x50, +0x54, +0x5C,
+0x60/+0x64/+0x68, +0x6C and +0x70. Command bit 30 clears at timer <= 0
and increments the transition count, or post-decrements the timer. The
+0x6CC counter decreases only inside the active-mask branch.

Before reaching Type0 `length`, +0x74 grows by speed times the default clock
and float scales +0x84/+0x88, clamped to the requested length. Afterwards
+0x80 advances by the same product, and position advances through three
successive Vector3 scalar products with clock and both scales. With a
positive `length_limit`, crossing that limit sets both +0x74 and Type0
`length` to `length_limit - field_80`; a nonpositive remainder returns one.
The native operand order and each separate clock/conversion call are retained.

Culling starts when both timers +0x6AC/+0x6BC are at most zero. It builds the
other endpoint with a polar vector and the current position, then returns
one only when both endpoints are outside the screen. The second predicate
is conditional on the first. During the grace phase, each strictly positive
timer post-decrements independently; a nonpositive timer is left alone.

## Complete proof and affected scope

The first candidate matches all 1,368 ordinary bytes and all 24 REL32 plus
five DIR32 fields. The proof uses only previously established canonical
helper/data roles, and the DIR32 positions equal the entire PE HIGHLOW set.
Every direct branch stays on a head within the complete body. The command
retry form follows the exact Curve owner; scalar product spelling follows
the reload-order finding from the exact Infinite advance owner. The chained
length assignment naturally preserves the native shared result temporary.

The sole new unit passes strict canonical replay from its just-completed
pinned build. The changed Line header's captured closure contains 14 existing
units across seven sources, all of which pass cold replay. The combined
result is 15/15 units across eight fresh objects. Replay also covers the Line command
interpreter and separate EH code contributions; the root EH metadata is
checked independently on the rebuilt object. The constructor vtable is
checked for its 34 entries and new +0x18 method.

Private evidence is `.analysis/gpt61-line-advance/`: `advance.asm`,
`advance.c`, `accept_advance.py`, `acceptance.log`, `{new,consumer}-replay.log`,
`line-metadata-check.log`, `vtable-check.txt` and the affected-source/unit lists.
The canonical object and receipt are `build/gpt61-line-advance/Advance.obj`
and the adjacent receipt. Related findings are in
[Curve sample rebuild](LASER_CURVE_SAMPLE_REBUILD_RECONSTRUCTION.md),
[Infinite advance](LASER_INFINITE_ADVANCE_RECONSTRUCTION.md) and
[Line initialization](LASER_LINE_INITIALIZE_RECONSTRUCTION.md).
