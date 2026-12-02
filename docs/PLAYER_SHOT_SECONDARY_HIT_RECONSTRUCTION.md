# PlayerShot continuous, explosion and visual hits

Five hit callbacks and five DamageRegion interfaces privately reproduce 1,809
complete native bytes under locked MSVC 19.44.35211 x86 C++20,
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`. All 536 native
instruction heads and 106 independently bound relocations agree, including
complete branch destinations and HIGHLOW sites. Public acceptance is pending.

## Hit protocols

The 158-byte callback at `0x00503AD0` sets Shot +0xA4 and interrupts event 2
on its first hit, then sets +0xA8. Timer::every(1) gates notification 100 and
DamageHandle resolution; a missing region returns zero. Keep the Timer call:
its changed-frame condition is meaningful even with divisor 1. All five
callbacks retain the four-word hit contract and RET 16.

The 458-byte callback at `0x00503B70` creates a radius-24 circle with growth 1,
duration 16 and signed SHT damage. It sets the new region's +0xA0 to 2, speed
to 0.3, angle to negative pi/2 and bit 6 to 1. After animation cancellation
and Shot state 2, it resolves the old DamageHandle, returns zero on failure,
retires that region and clears the handle. It sets Shot speed to 0.3 and copies
Motion into that same retired region, requests sound 65 at Shot x, notifies
200 and returns Shot damage. Preserve this observed owner and lifetime order.

The 403-byte callback at `0x00503D40` creates a radius-24 circle with SHT +0x68
growth, duration 20 and signed SHT damage. It sets +0xA0 to 4 and bit 6 to 1,
cancels animation, sets Shot state 2 and speed 2, then copies Motion into the
new region. Only afterward does it resolve and retire the old region and clear
the handle. It requests sound 65 and returns Shot damage without notification.
Both callbacks preserve their two separate controller lookups and early exits.
The SHT +0x68 float has the radius-growth role corroborated by create_circle
and DamageRegion::update; the record remains 0x78 bytes.

The 219-byte callback at `0x00503EE0` spawns script 148 from animation file 0
with stem `effect`, the Shot position and Angle plus signed pi/180*20 spread.
It retains the returned AnimationHandle and returns finish_hit(). The 410-byte
variant at `0x00503FC0` additionally resolves the handle, interpolates primary
scale from (1,1) to (3,3) over 20 frames in mode 0, then sets red 127..254,
green 64..191 and blue 64..127. Both use the visual RNG at `0x005BA4C4`,
unlike the earlier [effect-hit callback](PLAYER_SHOT_EFFECT_HIT_RECONSTRUCTION.md).
Neither adds a half turn; the growing variant leaves alpha unchanged and
preserves unchecked animation access.

## Interfaces and expression boundaries

The five DamageRegion bodies are the 20-byte damage getter at `0x00506120`,
25-byte +0xA0 setter at `0x0047A4E0`, 39-byte bit-6 setter at `0x00506CF0`,
44-byte Motion-speed bridge at `0x00506E10` and 33-byte complete 72-byte Motion
copy at `0x004C2060`. The bit setter masks the input to one bit and preserves
all other flags. The scalar +0xA0 gameplay meaning remains unresolved.

The existing 51-byte primary-scale wrapper at `0x00438DF0` also privately
matches as Animation::interpolate_scale_range. Publication will move this body
from the borrowed receiver view to its actual Animation owner, update the VM
caller and keep one maintained body without new physical credit.

Discarding the ordinary visual spawn's returned handle emits 199 bytes without
the native GS protocol; retaining the real spawn output reproduces all 219
bytes. Default construction followed by assignment adds constructor/copy work
absent from the growing variant. Explicit Vector2 temporary expressions produce
416 bytes and a 0x44 frame because C++20 saves both returned reference pointers.
Direct list arguments `{1.0f,1.0f}` and `{3.0f,3.0f}` preserve the native 410
bytes and 0x3C frame. No inert locals or shared Vector2 ABI changes are needed.
A C++14 attempt cannot compile the actual EffectInfo Worker::jthread storage;
the complete matching sources all use C++20.

## Evidence and publication scope

Evidence is `.analysis/gpt61-shot-secondary-hit/`: attested decompilations and
native listings, `private-proof.log`, `complete-proof.log`, `inputs/` and the
failed expression controls. Keep Basic-private.obj, Effects-private.obj,
Explosions-private.obj and Interfaces-private.obj with their receipts under
`build/gpt61-shot-secondary-hit/` until canonical acceptance.

The captured closure of the proposed shared-header and owner changes contains
936 old units in 289 providers. Ten new units in four providers would require
946 scoped comparisons in 293 providers, plus affected nonexact contexts.
Current public native inputs are unchanged; this private-evidence checkpoint
has canonical replay scope zero and adds no exact credit.
