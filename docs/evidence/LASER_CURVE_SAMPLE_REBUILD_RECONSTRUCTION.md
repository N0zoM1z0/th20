# Curve Laser command draining and sample rebuild

`LaserCurveInf::slot_18` at `0x004D6C40` is the native Curve vtable
`0x00571214` entry at +0x18. Its complete 1,600-byte contribution is
reconstructed in `src/LaserCurveRebuildSamples.cpp` under pinned MSVC
19.44.35211, C++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict /sdl /EHsc.
The body has a 0x68 frame, ESI/EDI saves, GS checking and a plain RET.

## Native behavior and virtual return values

Flag bit 5 suppresses a second call; a first call sets that bit and clears bit
6. The method invokes the command interpreter, then advances each active
command family and sums its returned transition count. A nonzero count retries
the interpreter before sampling. The raw count at Laser+0x6CC is decremented
only inside the active-command branch.

The native caller adds EAX from vtable slots +0x50, +0x64, +0x68, +0x6C,
+0x70, +0x78 and +0x7C to a signed 32-bit count. Those previously unresolved
`void` declarations are now correctly integer-returning; slot +0x18 itself
also returns an integer. Their order and calling convention are unchanged.
Existing implemented steppers at +0x54/+0x5C/+0x60 already have that ABI.

When +0x1324 is zero, the method re-evaluates the path samples unless flag
bit 4 freezes them. It retains the preceding-record inputs, two timer-fraction
calls and the first-step/subsequent-step flag protocol recovered in
[the initializer](LASER_CURVE_INITIALIZATION_RECONSTRUCTION.md). The alternate
mode shifts complete 0x20-byte records toward the tail and advances sample
zero with the current velocity, speed and direction.

The final phase returns one only when the grace timer is at most zero,
command bit 8 is clear and every sample is outside the screen. Otherwise it
returns zero; the blocked grace phase also post-decrements the timer.
The original loop constructs a polar offset and adds the Laser position to
it, but passes the actual sample position to the screen predicate. Both the
calculation and that argument choice are retained.

## Whole-body evidence and compiler findings

The complete PE body decodes to 482 instruction heads. The attested Ghidra
range lists 480: it omits the unreachable jumps at `0x004D723E` and
`0x004D7255`, both of which target the common zero-return path. The comparison
includes those bytes. Every direct branch destination is a head within the
full 1,600-byte interval; there is no owned jump table or shortened prefix.

The first complete C++ candidate had the correct size and frame, but a
`do/while` drain loop inverted the active-mask edge and replaced the original
forward conditional plus retry jump with a conditional back edge. Two
`for` variants produced 1,607 and 1,606 bytes. A named `retry_commands` edge
restores the original control flow and every ordinary byte without extra
locals or padding. The counted return values and the sample loops otherwise
matched in the first candidate.

All 16 REL32 and five DIR32 fields use previously established canonical
helper and data bindings. The source's 1,516 ordinary bytes, all relocation
fields and every PE HIGHLOW position agree. The independent whole-contribution
proof is `.analysis/gpt61-curve-rebuild/accept_rebuild.py`; attested original
instructions are in `rebuild.asm` and the source variants remain private.

The new unit passes complete canonical replay from its fresh pinned build.
All 74 existing units in the two changed headers' 36-provider closure pass
cold replay: 75/75 units across 37 fresh objects in total. Both Line and Curve
root EH metadata comparisons pass on their rebuilt objects. The compiler
vtable retains 34 entries and names this integer-returning method at +0x18.
Logs and checks are retained in `new-replay.log`, `consumer-replay.log`,
`{line,curve}-metadata-check.log` and `vtable-check.txt`.
The canonical object and receipt are `build/gpt61-curve-rebuild/Rebuild.obj`
and its adjacent receipt. The original direct-call inventory is empty; the
native vtable establishes the virtual entry independently.
