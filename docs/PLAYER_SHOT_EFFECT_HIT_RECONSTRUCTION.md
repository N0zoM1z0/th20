# PlayerShot effect hit and damage completion

Six natural C++ entries canonically reproduce 693 complete native bytes:
the 380-byte hit callback at `0x005032D0`, 216-byte damage completion at
`0x00504AF0`, three 25-byte color setters and the 22-byte event-1 bridge.
All 208 instruction heads and 43 independently bound relocations agree under
locked MSVC 19.44.35211 x86 C++20,
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
Fresh locked builds and complete canonical replay accept all six entries.

## Hit effect and completion protocol

The hit callback preserves the public four-word stack contract and RET 16;
its position reference, nullable size pointer, direction and radius are unused.
It obtains EffectInfo animation file 0 and spawns script 148 with stem `effect`
at the current Shot position. The rotation is the current Motion Angle plus
a signed random increment within pi/180*20, then a half turn. The resolved
animation receives red 127..254, green and blue 64..127, and alpha 96..159,
using four separate bounded RNG draws in that order. There is no null guard
around the animation. The native release hook receives 50 before damage
completion runs; the callback returns that method's integer damage result.

When Shot byte +0x114 is zero, completion resolves its animation, sets Motion
position.z to 0.1, interrupts animation event 1, sets Shot state +0x9C to 2,
divides speed by 8, copies the current position to Animation +0x5BC, retires
the DamageHandle and resets its word to zero. It returns the current +0xAC
damage after those side effects. A nonzero byte skips completion but still
returns damage. Preserve the native unchecked animation handling.

The native gate uses MOVSX, establishing signed byte storage for +0x114.
Previously accepted consumers only initialize that field or assign 1. The
public declaration now uses int8 instead of the provisional uint8. Complete
comparison of its captured include closure preserves all old runtime code.

The three new setters write only Animation color bytes +0x492, +0x491 and
+0x490. They do not set dirty flags. The event bridge calls the existing
Animation::interrupt with 1. The five-byte empty integer notification hook
matches the established `0x0040C6B0` physical head, also used by the separate
beam-hit caller with 100. This alias receives no duplicate or authored credit.

## Expression boundaries and complete evidence

An external pi object in the second Angle addition makes C++20 stabilize its
value across the preceding operator call. That candidate emits 390 bytes and
a 0x38 frame instead of native 380/0x34. Capture the actual random increment
as a float and use the half-turn constant value for the subsequent addition;
this preserves both native Angle temporaries, all stack homes and call order.
An explicit member call or braced scalar argument did not remove the external
object's extra load/store. No shared Angle ABI changes are needed.

The hit path's string has a unique literal binding; the remaining math, RNG,
file, handle and damage bindings reuse canonical owners. The completion body
uses an ordinary 8.0 float literal, without a new global constant identity.
All native internal branches target reviewed instruction heads. Complete
comparisons include all HIGHLOW sites; no entry owns a table, shared tail
or EH contribution.

Evidence is `.analysis/gpt61-shot-basic-hit/`: attested native listings,
`private-proof.log`, `complete-proof.log`, `canonical-proof.log`,
`scoped-replay.log`, `products-check.log` and the failed expression controls.
Canonical object/receipt pairs are Hit.obj, Finish.obj and Controls.obj under
`build/gpt61-shot-basic-hit/`.

Changed executable inputs are Animation.hpp, PlayerStorage.hpp and three new
source files. Captured dependencies select 883 old units in 280 providers.
Including six new roots in three providers, all 889 units pass in 283 fresh
providers. All 280 old providers retain complete runtime sections and relocation
identities. Six affected nonexact contexts retain their complete runtime, and
all seven known context/state-frame receipts remain valid. The target and 898
unaffected canonical/frontier/private files retain their hashes. The notification
alias uses one maintained body in PlayerShotHitControls.cpp; reuse it when migrating
the larger beam-hit candidate instead of copying the old private definition.

Closed object preimages, copied input trees and superseded private pairs were
removed after acceptance. All 1,477 retained product files preserve their hashes;
canonical products, unique native evidence and failed expression controls remain.
The unchanged native graph needs no replay for this documentation and cleanup.
