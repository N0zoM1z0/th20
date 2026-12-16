# PlayerShot delayed cancellation strip

Natural C++ reproduces the complete 711-byte Shot callback at `0x00502F70`,
including all 216 instruction heads and 36 independently bound relocations.
Canonical acceptance adds 711 authored exact bytes. The separate 39-byte
`Motion::set_frozen(uint32_t)` at `0x00506E70` also passes complete canonical
comparison; utility authorship remains under review.

## Timing and geometry

SHT record +0x40 supplies the signed cancellation start frame. At that frame,
the callback sets Motion speed to zero, sets its frozen flag and interrupts
the animation in mode 2. Sound effect 27 uses X=-100 for player index zero and
X=100 otherwise. Motion's existing velocity and position updates both honor
bit 5; the new setter replaces only that bit with the argument's low bit.

On frames strictly after the start through start+10 inclusive, the callback
rotates `(4,0,0)` by the Motion angle and adds that displacement to position.
On frames from start+10 inclusive to start+20 exclusive, it cancels Bullets
and Lasers in an oriented `(24,56,0)` rectangle. Bullet mode/effects are 0/0;
Laser mode/argument are 0/1. At start+10 both movement and cancellation run.
No Shot-state guard or explicit retirement is present in this callback.

## Source and complete comparison

Replace the provisional two-word SHT array at +0x40 with a signed scalar and
a remaining word. The old array expression makes `/Od` emit index arithmetic
for index zero; the native contribution reads the scalar directly. A braced
Vector3 argument retains the native temporary without an extra saved pointer.
The ordinary local references describe repeated Timer/Motion receiver staging;
keeping their actual scopes reproduces the native call-site NOP boundaries.

The private candidate uses the established x86 MSVC 19.44.35211 C++20 profile:
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`. Both emitted function
contributions are complete; there are no switch tables, shared tails or EH
contributions. All native branches target reviewed instruction heads. The
setter has no relocations and its unique complete body independently anchors
the callback dependency. All other callees, constants and process SoundInf
already have canonical identities. No parent field supplies a binding.

Evidence is `.analysis/gpt61-shot-strip/`: attested decompilation and complete
native listings, `failed-attempts.md`, `private-proof.log`,
`canonical-proof.log`, `scoped-replay.log` and `products-check.log`. Canonical
pairs are Strip.obj and Freeze.obj with their receipts under
`build/gpt61-shot-strip/`. Canonical providers supersede the closed private
products and isolated include copies; those duplicates and old object
preimages were removed after checking retained hashes.

The PlayerStorage.hpp, Motion.hpp and PlayerShotRecord.hpp closure contains
520 old units in 144 providers. Including the two new sources, fresh scoped
replay passes 522/522 units in 146 providers. Every old provider retains its
complete runtime sections and relocation identities. Four affected nonexact
contexts were rebuilt unchanged; all seven known context/state-frame receipts
remain valid. The target and 1,164 unaffected canonical/frontier/private files
retain their hashes. All validation jobs are terminal.
