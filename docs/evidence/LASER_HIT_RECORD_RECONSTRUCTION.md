# Laser hit-record construction and virtual output protocol

The complete Curve, Infinite and Line hit-record builders now match at
`0x004D5C00` (582 bytes), `0x004D5E50` (579 bytes) and `0x004D60A0` (573
bytes). Their native vtables independently name these entries at +0x10.
They receive a nullable `LaserRuntimeState*` output buffer and return a signed
32-bit record count, ending with RET 4. The shared declaration replaces the
previous unimplemented no-argument `void slot_10()` hypothesis.

The runtime-state constructor at `0x004C8240` also matches all 118 bytes.
Together these four units cover 1,852 bytes and 51 independently bound
relocation fields under pinned MSVC 19.44.35211, C++20 /Od /Ob0 /GS /Gy
/Zl /arch:SSE2 /fp:strict /sdl /EHsc.

## Native record and flag evidence

The 0x3C record has two Vector3 members, a Vector2 extent, float lanes
+0x20/+0x24/+0x28/+0x2C, two neutral words at +0x30/+0x34 and aggregate
flags at +0x38. The constructor's final `XOR EAX; ADD ECX,0x38; MOV [ECX],EAX`
clears the aggregate. A raw integer initializer generated a different ten-byte
sequence; the aggregate initializer recovers the original full contribution.

The record producers independently identify that last word as flags: they
clear bits zero and one, set bit two, and in Line/Infinite manipulate bit
three. Their actual writes support the integer aggregate view. A separate
native consumer at `0x004D2750` iterates records with a 0x3C stride, passes
the center/extent/direction to collision logic and selects a record for the
later graze operation. Its attested decompile is retained as context; the
720-byte consumer is now covered by
[the collision-consumer reconstruction](LASER_PLAYER_COLLISION_RECONSTRUCTION.md).

## Three concrete builders

Infinite and Line first set Laser flag bit six and clear record flag bit
three. Both require state four or two and length greater than 16. Infinite
emits a rectangle using 95% of the length, a width-dependent inset, and an
extra inset when Laser flag bit seven is set. Line additionally requires
width greater than three; parameter flag bit one selects full length rather
than four-fifths length. Both center the record at the polar half-length
position, set the two direction lanes, restore record bits two/three and
write the two extents. Infinite clears the +0x2C float, while Line copies its
current speed into that lane.

Both builders increment the local count only when emitting a record and
copy the complete 0x3C record when an output pointer is supplied. They return
zero or one without storing Curve's +0x6E0 count field.

Curve walks the first `count - 1` path samples with signed loop bounds.
It accumulates sample distance and starts emitting records at distance 16;
the original accumulator is not reset after emission. The two polar
calculations use the sample direction and the Laser direction respectively,
and both resulting offsets remain in the source. Each emitted record uses
1.1 times the segment length and the half-width scaled by +0x131C. Curve
stores the total at +0x6E0 and conditionally copies the entire populated
record span to the output. It also restores the +0x84 float scale to one.

## Complete comparison and compiler findings

The constructor and builders contain 36, 161, 158 and 157 native instruction
heads respectively. Attested Ghidra listings cover every head. The complete
COFF contributions have no owned trailing tables or extra alignment; all
direct branches remain within their full native bodies. The three builders
retain their original GS checks, and the two scalar-record copies naturally
emit REP MOVSD with saved ESI/EDI.

Curve matched all ordinary bytes in its first candidate. The first Line and
Infinite candidates used `count = 1` and were each two bytes shorter. The
native counter increments reproduce both full contributions and local-slot
placement. Reversing the equivalent Line length-selection ternary restores
its original conditional edge. No padding or shaping locals are needed.

All helper/data roles use existing canonical anchors. The 0.95 literal is
independently identified as the third value of the unique read-only
0.55/0.75/0.95 triplet at `0x00571784`. All PE HIGHLOW positions match.
The four new units use their just-completed fresh pinned objects; the five
changed headers' captured closure contains 82 existing units across 41
sources; all 86/86 units pass across 45 fresh objects. Both Line/Curve root
EH metadata and the three constructor vtables also pass. The vtable checks
retain 34 entries and confirm the new +0x10 and existing +0x18 signatures.

Private evidence is `.analysis/gpt61-laser-runtime/`: `constructor.asm`,
`record-builders.asm`, `runtime-users{.txt,.c}`, `line-infinite-records.c`,
`accept_records.py`, `acceptance.log`, `{new,consumer}-replay.log`, captured
affected-source/unit lists, source controls and metadata/vtable check logs.
The four canonical objects and receipts are
`build/gpt61-laser-runtime/{Runtime,Curve,Infinite,Line}.obj` and their adjacent
receipts. The allocation factory remains an open, separate boundary described
in [the runtime-state note](LASER_RUNTIME_STATE_RECONSTRUCTION.md).
