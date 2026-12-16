# Infinite Laser initialization

`LaserInfiniteInf::initialize_laser` at `0x004D3D70` now matches its complete
986-byte contribution under pinned MSVC 19.44.35211, C++20 /Od /Ob0 /GS
/Gy /Zl /arch:SSE2 /fp:strict /sdl /EHsc. The Infinite vtable at `0x005712E8`
names this entry at +0x14. The comparison includes all 251 instructions,
the 0x3C stack frame, GS check and RET 4.

The method copies the 0x74-byte Type1 parameter block at +0x6F8, sets state
three and family one, selects context and cancel color, and configures its
Animation subobjects at +0x770 and +0xD54. They use the same Infinite callback,
type-to-script mapping and second-script `color + 0x3A` protocol as
[the exact Line initializer](LASER_LINE_INITIALIZE_RECONSTRUCTION.md).
The single-case cancel-color switch and explicit color-row byte offset also
match that owner. Direct Animation calls and context/controller expressions
replace the old candidate's reused pointer and script temporaries.

After the optional sound request, native initialization copies the position
and adds only the radial X/Y displacement. It installs Type1 length and
growth speed, a fixed width of 2, angle, command index and then handle.
It resets timer +0x38, clears +0x76C, allocates one shared 0x3C runtime state
and sets +0x6DC to one. Type 0x26 additionally sets bit 7 in Laser flags at
+0x1C. The original allocation result is stored without a new null branch.

The old candidate additionally computed a length threshold and velocity,
and added the radial Z component. The complete native instruction listing
contains none of those operations. Infinite also does not initialize the
Line/Curve float scales at +0x84/+0x88 or the Line grace timers here.
Removing these incorrect operations recovers all 866 ordinary bytes.

The 23 REL32 and seven DIR32 fields use independently established helper and
data identities; the separately reviewed Type1 assignment binds to
`0x004C8E90`. The runtime-state factory at `0x004C7FD0` is shared with Line.
The label at `0x005715E0` is located by unique read-only content. All PE
HIGHLOW positions and complete relocated bytes agree, and every branch
lands on an instruction head within the complete contribution.

Strict canonical replay passes for the sole affected source and unit, reusing
its just-completed fresh pinned build. No shared input changed. The canonical
object and receipt are `build/gpt61-infinite-init/Initialize.obj` and the
adjacent receipt. Private evidence is
`.analysis/gpt61-infinite-init/{initialize.asm,initialize.c,accept_initialize.py,
acceptance.log,replay.log}` and the retained old source. The factory's attested
body remains in `.analysis/gpt61-line-init/runtime-factory.asm`.
The [parameter assignment](LASER_TYPE1_PARAMETERS_COPY_RECONSTRUCTION.md) and
[runtime-state factory](LASER_RUNTIME_STATE_RECONSTRUCTION.md) retain their
separate reconstruction status.
