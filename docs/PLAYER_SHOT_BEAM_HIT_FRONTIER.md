# PlayerShot beam-hit reconstruction

The complete hit callback at `0x00503450` now canonically reproduces all 1,652
native bytes, 416 reviewed instruction heads and 72 independently bound
relocations. Four interface controls add 168 bytes, giving five complete
contributions totaling 1,820 bytes. The existing 38-byte Motion copy
head also matches as a position-value conversion. All use locked MSVC
19.44.35211 x86 C++20, `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
Fresh locked builds and complete canonical replay pass all 1,540 affected units
in 511 providers. Four authored roots add 1,769 exact bytes; the complete
51-byte geometry bridge retains its unresolved origin and receives no authored
credit.

## Recovered hit protocol

The four stack arguments are a position reference, nullable Vector2 size
pointer, direction and radius. Both geometry paths, the independent damage
query and `0x004BFCD0` forwarding bridge corroborate this contract and RET 16.
Shot +0xA4 is set to 1. On the first hit, +0xA8 gates an event-2 interrupt
and is then set to 1. Record lookup and DamageHandle resolution retain their
existing canonical owners.

A null size selects circle intersection and stores entry distance plus 8.
Otherwise the size lanes expand the rectangle by the region width. The forward
intersection branch uses entry distance plus 8; the other angular branch uses
zero plus the shared 8.0 constant. A miss uses distance minus 24 and sets
region length to that result plus 16. Negative lengths clamp using the native
comparison. Keep `absolute(difference) < pi/2`, including its unordered behavior.

Every two changed frames, the callback spawns an effect at the beam endpoint
plus the Shot position. It uses the signed SHT word at +0x2E, polar motion of
length 64 and clears position.z before motion.z. It creates and publishes the
handle in one scope, then rotates the animation through its pool owner and
interpolates motion for 20 frames in mode 4 from the shared origin. Every four
changed frames it notifies 100 and returns resolved region damage, or zero if
resolution fails.

## Position conversion and publication boundary

The native `0x0048BD70` head copies the first three Motion floats into its hidden
result and returns that pointer. Its full 38 bytes match a Motion-to-Vector3
conversion with the same value-return ABI. Implicit conversion in
`effect_position += motion` materializes the temporary address with LEA, matching
native code. A named getter call passes EAX directly and is six bytes shorter
in this frame. Explicit conversion-member invocation retains that EAX protocol;
it preserves the maintained Enemy movement consumer's runtime under the symbol
rename. The independent damage-query caller also consumes EAX for its three-word
assignment. The position-copy operation has one maintained body.

A scope containing effect creation and handle publication supplies the native
NOP after registration. The maintained EffectInfo interface stays a scalar word.
A by-value AnimationHandle alternative matches the complete 79-byte callee but
shrinks the independently exact Enemy caller from 1,371 to 1,362 bytes, so it is
rejected. With the scalar interface, the complete Enemy provider, including EH
code and metadata, is conserved. The movement consumer retains all 143 runtime
sections after the Motion symbol rename and the private source-copy anonymous
namespace hash substitution.

Complete byte comparison also exposes two reversed z stores that an earlier
stack-slot-normalized diagnostic hid. The native order is position.z, then
motion.z. Correcting that order closes the remaining ordinary-byte differences.
All original internal branches and PE HIGHLOW sites agree; no table, shared
tail or EH contribution belongs to this callback.

Direct list arguments, const return, an inline const-reference cast,
`/fp:strict` and permissive mode do not change the old 1,645-byte getter-based
candidate. The [secondary-hit Vector2 result](PLAYER_SHOT_SECONDARY_HIT_RECONSTRUCTION.md)
does not generalize to this value-copy expression. The earlier named const
snapshot and typed-registration candidate has all 416 operations but 1,664 bytes
and different stack homes; preserve its failed hypothesis as evidence.

## Independent external bindings

The origin address is selected from the initializer's separate anchor-six
path, not from the beam's field being compared. The attested native block
`0x00505094..0x005050BA` masks the SHT anchor, compares it with 6, selects Shot
Motion at +0x50 and passes the global to the independently exact Motion setter
at `0x004393F0`. Its PUSH at `0x005050AC` identifies `0x00573278`; all twelve
read-only data bytes are zero. This evidence anchors the beam's shared-origin
reference. It must not be recycled to accept the initializer's own relocation.
The 8.0 binding comes from the already accepted damage-completion divisor.

Four complete private controls anchor the remaining new calls:

| Native head | Interface | Bytes |
| --- | --- | ---: |
| `0x004C4B70` | DamageRegion width, dimensions.y | 17 |
| `0x00450520` | AnimationPoolOwner resolve-and-rotate | 58 |
| `0x00450560` | AnimationHandle rotation forwarding | 42 |
| `0x004AAA80` | Circle-intersection forwarding | 51 |

The pool method resolves the handle, returns on failure and sets z rotation.
The circle wrapper calls the now [canonical 322-byte geometry routine](GEOMETRY_LINE_CIRCLE_INTERSECTIONS.md)
at `0x00454480`. Generic geometry authorship remains under review. Existing Shot
handle, Timer, length and damage controls reuse their canonical owners.

## Evidence and publication scope

Evidence is `.analysis/gpt61-beam-hit-list/`: `canonical-proof.log`,
`resume-build.log`, `resume-replay.log`, `products-check.log`, `phase-proof.log`,
`consumer-proof.log`, the independent origin export and attestation log,
conversion probes and `rejected-expression-controls.patch`. Canonical providers
are Hit.obj and Interfaces.obj under `build/gpt61-beam-hit-list/`; Movement.obj
retains the nonexact movement consumer with its real public source path.
The original 1,645-byte baseline and its isolated headers remain unchanged.
Original callback and geometry evidence is retained under
`.analysis/gpt61-shot-controller/` and `.analysis/gpt61-shot-hit/`.

Publication changes six shared headers, Motion.cpp and the maintained movement
consumer, and adds two sources. Captured dependencies select 1,535 old units in
509 providers. Five new physical entries give 1,540 scoped comparisons in 511
providers, plus eight affected nonexact contexts. The resumed run reused 108
hash-checked provider pairs, freshly built the remaining 403 providers and
completed every selected comparison with `--existing-objects`.

All 509 old providers retain their complete runtime sections and relocation
identities under only the proven Motion symbol rename. All eight nonexact
contexts also retain complete runtime and valid receipts; the movement consumer
needs no anonymous-namespace substitution with its real source path. Both new
canonical providers conserve the validated private runtime. The target and 452
unaffected product files retain their hashes, as do all captured inputs of the
four isolated unresolved Shot baselines.
