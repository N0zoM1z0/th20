# Yellow Marisa2 PlayerOption motion

The 671-byte callback at `0x00537EC0` belongs to PlayerOption. Slot 10 of
the reviewed Marisa2 vtable selects the initializer at `0x005376A0`, which
assigns this four-byte member pointer to PlayerOption+0x11C. The callback,
geometry operations and initializer now match 894 complete code bytes. The
affected-header replay, frontier rebuilds and runtime comparisons pass on
the repository's locked Japanese TH20 v1.00a Steamless target.

## Native motion and storage

On option Timer frame zero, the callback assigns a random angle to +0xD4.
It derives an orientation from offset 0 or 1 according to the Player's focus
mode. The local orbit has y = sin(angle) * 25 and x = sin(angle * 2) * 8,
then rotates through that orientation. Each fixed-position component comes
from a fresh Context -> Player -> fixed-position reference, plus the converted
orbit component scaled by 128. A second live focus lookup selects the offset
added to that position. The angle advances by pi * 2 / 1000 plus a uniform
random fraction of the same step; the option Timer always increments.

These calls establish that +0xD4 holds an Angle, correcting the former
Identifier32 declaration. The constructor's existing zero-initialization
still targets `0x00447DE0`, the physical Angle constructor. The public class
retains its 0x12C size, +0xD4 angle, +0xE4 Timer and +0x128 Context. Its callback
is an actual PlayerOption member function, preserving the established
single-inheritance member-pointer representation.

The three natural geometry operations are Angle assignment from Vector2
(`0x00537170`, 33 bytes), fixed IntPoint conversion to Vector2 (`0x00538160`,
70 bytes), and Vector3 multiplication by an Angle (`0x00453040`, 94 bytes).
The last operation rotates into a real temporary Vector3 and copies it back.
That temporary starts with z = 0, so this member operation clears z; the
underlying rotate_xy helper itself preserves the output z lane.
The XY direction helper folds to the existing 40-byte physical implementation
at `0x00456210`; it receives no duplicate ownership or exact-byte credit.
The readonly 25 and 1000 values have unique literal locations. The scale
128 and process random/pi bindings reuse independently established roles.
The authored classification follows the diagnostic-identified Weapon path,
its real PlayerOption callback and these custom game geometry operations,
including the 128-unit fixed-coordinate conversion. The existing folded
40-byte helper keeps its prior unresolved origin.

## Compiler and boundary findings

Locked MSVC 19.44.35211 x86 C++20 uses `/Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc` for all three new providers.

The first complete motion candidate had 673 bytes and saved ESI across the
Player coordinate calls. Putting the coordinate conversion before the Player
lookup in each addition caused that ordering. The native sequence obtains
the Player coordinate reference first, then converts the orbit component.
Writing the addition in that observed order removes the ESI lifetime and
reproduces all 671 bytes and 184 instructions.

The initializer's complete emitted contribution and all nine original
instructions occupy 26 bytes through `0x005376B9`, agreeing with the existing
ledger boundary. Six inter-function INT3 bytes follow at `0x005376BA..BF`,
before the next function at `0x005376C0`. Comparison includes the entire
26-byte COFF contribution.

The five source roots compare 894 complete code bytes: 671/33/70/94/26,
with 184/14/20/33/9 instructions and 43/1/3/5/1 relocation fields. Independent
whole-helper matching binds the callback before the initializer's member
pointer is compared. Every control-flow head is reachable and covered by the
attested listing.

## Affected validation

PlayerStorage.hpp, Angle.hpp, Vector3.hpp and Rectangle.hpp select 1,742 old
canonical units in 512 providers from captured include closures. Five new
roots add three providers. The first fresh group passes 14/14 units in four
providers; the remaining replay passes 1,733/1,733 in 511 providers. Together
these cover all 1,747 affected units in 515 fresh providers and add 894
authored exact bytes.

All 512 old providers retain complete runtime bytes and relocation roles.
Only PlayerOption constructor relocation +0xBC changes its source type tag
from Identifier32 to Angle, retaining native target `0x00447DE0`. The target
and 372 unaffected canonical files retain their hashes. Validation uses
explicit source filters and low-priority serial builds.

The six affected nonexact Dialogue, Draw, Infinite, Line, Particle and VM
providers also retain their full 622/6,300/1,606/1,808/2,888/39,764-byte
candidates, 30/235/63/73/124/719 relocation fields and complete runtime
contributions after fresh builds. They remain nonexact.

Evidence is `.analysis/gpt61-yellow-option-motion/`: the captured affected
scope, exact header hypothesis diff, `new-replay.log`, `remaining-replay.log`,
`canonical-proof.log`, `new-products-check.log`, `frontier-recheck.log` and
`products-check.log`. The complete private source, failed expression-order
probe, geometry controls, attested native queries and `option-private-proof.log`
remain in `.analysis/gpt61-yellow-marisa/`. Canonical pairs are OptionMotion,
OptionGeometry and OptionMotionInitializer under `build/gpt61-yellow-marisa/`.
Completed duplicate provider/frontier preimages were removed after checking
retained hashes; the old PlayerStorage ABI pair and public-header preimages
remain with the private inputs.

## Next related callback

A bounded Capstone scan of the locked PE also finds the Reimu2 initializer
at `0x005361F0` assigning `0x00536AC0` to PlayerOption+0x11C. The provisional
652-byte destination contains 163 decoded instructions and calls the same
Angle assignment, conversion and multiplication operations. This independently
corroborates the +0xD4 storage correction in a second concrete Weapon path.
The Reimu orbit uses x = sin(angle) * 40 and y = sin(angle * 2) * 8,
without the Marisa orientation/rotation helpers. Its focus branches differ
in the constant angle step: the unfocused base divides by 1000; the focused
base divides by 3000 at `0x00536CCE`. The random term still divides by 1000
in both branches, including `0x00536D01`. Preserve that asymmetry in the next
source hypothesis. Next, query these two addresses through the attested
Ghidra frontend, then reconstruct and compare the complete Reimu2 callback.
