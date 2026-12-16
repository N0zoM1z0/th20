# Curve command-7 player homing

Curve vtable +0x78 points to `0x004D2540`, a complete 526-byte player-homing
step. `LaserCurveInf::slot_78` reproduces that contribution in the existing
`LaserCommands.cpp` owner, including all 20 relocations and the compiler's
five-byte unreachable else-join jump. The source uses the existing command,
Player, Vector3, angle and Timer interfaces.

## Command state and behavior

The exact Curve command interpreter's opcode 31 initializes storage slot 7
and sets low active-command bit 31. The sample-rebuild parent dispatches this
step through +0x78 while that bit is active.

| Slot-7 lane | Use |
| --- | --- |
| `timer` and `word_30` | Elapsed time and terminal duration |
| `scalar_10` | Target speed |
| `scalar_14` | Offset from the direction toward the player |
| `vector_24.x` | Velocity interpolation factor |

When the Timer reaches the duration, the step clears bit 31 and returns
integer one. Otherwise it copies sample zero's position into the Laser,
obtains the player direction from the selected Context and adds the angular
offset. It constructs the target velocity and applies
`velocity += (target_velocity - velocity) * factor`, clears velocity.z,
then updates `field_7c` from the XY magnitude and `angle` from the resulting
direction. It increments the command Timer and returns integer zero. No
extra clock factor or pointer guard is present in this native path.

The initial decompiler result proposed a boolean return, but the original
terminal paths explicitly write full EAX values one and zero. The existing
32-bit virtual declaration is correct. Context's player accessor folds with
other simple +4 accessors at `0x0040FF90`; its typed use here is established
by the subsequent independently exact `Player::direction_to` call.

## Exact evidence and scope

Pinned MSVC 19.44.35211 with the existing `/Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:strict /sdl /EHsc` profile emits the complete 526-byte contribution on
the first source compile. Every relocation target comes from an existing
canonical role. The independently bound Curve constructor vtable identifies
the +0x78 root before its bytes are compared. PE HIGHLOW coverage agrees.

Ghidra lists 156 instruction heads. The complete image also contains a
five-byte jump at `0x004D25BB`, after the terminal branch's epilogue jump,
to the common Timer increment at `0x004D271B`. Bounded decoding verifies this
157th head and its destination. The maintained if/else emits that same
unreachable join; the complete comparison retains it without changing the
analyzer database or reducing the accepted extent.

The pre-edit Curve-header include closure contains 31 existing units across
19 source providers. The new unit shares the existing command provider;
all 32 canonical comparisons pass after 19 fresh builds. Constructor and
lifetime vtables retain the +0x78
integer-return override, while complete Curve lifetime and command-interpreter
EH proofs still pass. Private evidence is `.analysis/gpt61-curve-output/`:
attested decompilation/listings, complete relocation proof, captured include
selection and scoped replay. The canonical object and receipt remain
`build/claude-canonical/LaserCommands.obj` and its adjacent receipt.
