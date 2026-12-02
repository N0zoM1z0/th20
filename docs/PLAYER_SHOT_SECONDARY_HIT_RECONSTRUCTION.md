# PlayerShot continuous, explosion and visual hits

Five hit callbacks and five DamageRegion interfaces canonically reproduce 1,809
complete native bytes under locked MSVC 19.44.35211 x86 C++20,
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`. All 536 native
instruction heads and 106 independently bound relocations agree, including
complete branch destinations and HIGHLOW sites. Fresh locked builds and complete
canonical replay accept all ten entries.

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

The existing 51-byte primary-scale wrapper at `0x00438DF0` now matches as
Animation::interpolate_scale_range. It belongs to the actual Animation owner;
the borrowed receiver declaration is removed and the VM calls this member
directly. There is one maintained body and no additional physical credit.

Discarding the ordinary visual spawn's returned handle emits 199 bytes without
the native GS protocol; retaining the real spawn output reproduces all 219
bytes. Default construction followed by assignment adds constructor/copy work
absent from the growing variant. Explicit Vector2 temporary expressions produce
416 bytes and a 0x44 frame because C++20 saves both returned reference pointers.
Direct list arguments `{1.0f,1.0f}` and `{3.0f,3.0f}` preserve the native 410
bytes and 0x3C frame using the existing Vector2 ABI.
A C++14 attempt cannot compile the actual EffectInfo Worker::jthread storage;
the complete matching sources all use C++20.

The independently matched hit addresses locate their original PE data entries
at `0x0057324C..0x00573270`. The 458-byte explosion appears twice, at
`0x00573258` and `0x00573270`. The intervening words at `0x0057325C` and
`0x0057326C` point to `0x00504180` and `0x00504160`. A later attested listing
confirms complete 46-byte and 21-byte bodies: the former requests sound 40 at
the supplied position.x before returning finish_hit(), while the latter only
returns finish_hit(). Both retain the ECX Shot receiver, return EAX and use
RET 16. Both now have canonical natural-member matches and independently
locate the hit-table base through a compiled typed prefix; see the
[initializer evidence](PLAYER_SHOT_INITIALIZATION_FRONTIER.md#independent-hit-table-identity).
Their canonical units and shared consumer scope pass in the
[initializer helper publication](PLAYER_SHOT_INITIALIZATION_HELPERS.md);
the listing and attestation are `.analysis/gpt61-beam-circle/native.txt` and
`native-query.log`. The data neighborhood is retained in
`hit-table-neighbors.txt`. Complete array extents and the null-only callback
array's independent identity remain open for the live-shot initializer.

## Evidence and publication scope

Evidence is `.analysis/gpt61-shot-secondary-hit/`: attested decompilations and
native listings, `private-proof.log`, `complete-proof.log`,
`canonical-proof.log`, `scoped-replay.log`, `products-check.log` and the failed
expression controls. Canonical object/receipt pairs are Basic.obj, Effects.obj,
Explosions.obj and Interfaces.obj under `build/gpt61-shot-secondary-hit/`.
The scale-range body remains in the existing AnimationVector2ConfigLeaves153.obj
provider recorded by its unit.

Five changed shared headers select 936 old units in 289 captured providers.
With ten new units in four providers, all 946 units pass in 293 fresh providers.
All 289 old providers retain complete runtime sections and relocation identities
under the independently proven scale-range symbol rename. Six affected nonexact
contexts retain complete runtime, including the VM caller, and all seven known
context/state-frame receipts remain valid. The target and 886 unaffected
canonical/frontier/private files preserve their hashes. The four unresolved
Shot baselines also retain their isolated input hashes.

Closed object preimages, copied input trees and superseded private pairs were
removed after acceptance. All 1,485 retained product files keep their hashes;
canonical products, unique native evidence and expression controls remain.
Documentation and cleanup after this native checkpoint have replay scope zero.
