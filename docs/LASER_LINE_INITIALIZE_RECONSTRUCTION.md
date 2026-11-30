# Line Laser initialization

`LaserLineInf::initialize_laser` at `0x004D4150` now matches its complete
1,284-byte contribution under pinned MSVC 19.44.35211, C++20 /Od /Ob0 /GS
/Gy /Zl /arch:SSE2 /fp:strict /sdl /EHsc. The native Line vtable at
`0x00571148` names this entry at +0x14. Its 332 instruction heads, 0x4C stack
frame, GS check and RET 4 are all included.

## Initialization and corrections

The method copies the Type0 parameter block at +0x6F8 and configures three
Animation subobjects at +0x74C, +0xD30 and +0x1314. The first uses the shared
Infinite callback and type-to-script mapping; the second binds `color + 0x3A`.
For signed type <= 0x11 or type == 0x26, the third binds `color + 0x5D` and
sets its flag byte; other types bind `color + 0x55`. Each binding obtains the
file through its own context/controller query, as in the native body.

The previous candidate used a constant width, tested the wrong length field,
added radial displacement to Z, converted the trailing float scales to integer
words and wrote a handle that this function never sets. The corrected source
reads width from Type0 +0x1C, adds only radial X/Y, compares `field_74` with
Type0 `length` at +0x10, and sets the float views at Laser +0x88 then +0x84.
The native `COMISS/JBE` selects zero on the <= or unordered branch; the source
uses `if (field_74 > parameters.length)` for the 0.01 branch.

The existing timer, optional sound, velocity and command-index protocol is
retained. The method allocates one 0x3C runtime-state object, stores it at
+0x6D8 and sets +0x6DC to one without adding a null-result branch.

## Complete comparison and reusable compiler findings

A single-case switch retains the native cancel-color branch. The color row
uses the same explicit byte-offset expression as the exact Curve initializer.
The first corrected candidate already matched 1,282 of 1,284 bytes: spelling
the signed third-script boundary as `< 0x12` emitted `CMP 0x12/JL`.
The equivalent `<= 0x11` recovers the native `CMP 0x11/JLE`.

All 1,120 ordinary bytes and all 32 REL32 plus nine DIR32 fields now match.
The DIR32 positions equal the full PE HIGHLOW set. Existing canonical helper
and data roles supply the bindings; the separately reviewed Type0 assignment
and runtime-state factory supply their own entry identities. A fresh attested
listing of the latter confirms its 0x3C request, preclear and constructor call.
The source label at `0x00571598` is located by unique read-only string content.
No comparison field is used to solve a relocation destination.

The one affected unit passes strict canonical replay using the just-completed
fresh pinned build. No shared headers changed; the replay scope is one source,
one object and one unit. Its canonical object and receipt are
`build/gpt61-line-init/Initialize.obj` and the adjacent receipt. Private evidence
is `.analysis/gpt61-line-init/{initialize.asm,initialize.c,runtime-factory.asm,
accept_initialize.py,acceptance.log,replay.log}`; the old and first corrected
candidates remain there. The allocator and Type0 assignment retain their
separate reconstruction status, described in
[the runtime-state note](LASER_RUNTIME_STATE_RECONSTRUCTION.md) and
[the parameter-copy note](LASER_TYPE0_PARAMETERS_COPY_RECONSTRUCTION.md).
