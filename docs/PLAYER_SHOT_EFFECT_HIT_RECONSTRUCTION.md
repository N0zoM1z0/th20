# PlayerShot effect hit and damage completion

Six natural C++ entries privately reproduce 693 complete native bytes:
the 380-byte hit callback at `0x005032D0`, 216-byte damage completion at
`0x00504AF0`, three 25-byte color setters and the 22-byte event-1 bridge.
All 208 instruction heads and 43 independently bound relocations agree under
locked MSVC 19.44.35211 x86 C++20,
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
Public publication and canonical replay remain pending; no exact credit is added.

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
Current public consumers only initialize that field or assign 1; the private
header corrects its provisional uint8 type to int8. Keep the public declaration
unchanged until its entire captured include closure has passed.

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
`inputs/`, `private-proof.log`, `complete-proof.log` and the failed expression
controls. Current private object/receipt pairs are Hit-private.obj,
Finish-private.obj and Controls-private.obj under `build/gpt61-shot-basic-hit/`.
Preserve their isolated header context until publication.

Future publication changes Animation.hpp and PlayerStorage.hpp. The captured
closure currently has 883 old units in 280 providers; six new units in three
providers would require 889 scoped comparisons in 283 providers, plus the
actual affected nonexact consumers. This private-evidence checkpoint leaves
the public native graph unchanged and has canonical replay scope zero.
