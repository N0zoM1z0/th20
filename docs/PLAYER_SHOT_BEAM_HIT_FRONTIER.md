# PlayerShot beam-hit callback

The complete hit callback at `0x00503450` computes beam length against a
circle or rotated rectangle, updates its DamageRegion, spawns impact effects
every two changed frames and returns damage every four. The attested native
range is `0x00503450..0x00503AC3`: 1,652 bytes, 416 instructions and RET 16.
It is hit-table index 2. The full natural private candidate is 1,645 bytes
with 72 relocations. The remaining temporary/reference and registration-call
differences keep this parent nonexact; no ledger credit is added.

## Recovered protocol

The four stack arguments are a position reference, nullable two-float size
pointer, direction and radius. This is corroborated by the independent
`0x004C0480` query caller and its `0x004BFCD0` forwarding bridge. A null size
selects circle intersection; otherwise the two size lanes expand the rectangle
by the DamageRegion's width. The [following-beam batch](PLAYER_SHOT_FOLLOW_BEAM_RECONSTRUCTION.md)
uses this nullable `const Vector2*` in the public Shot +0x4C declaration;
the 16-byte stack contract is unchanged.

Shot +0xA4 is set to 1. On the first hit, +0xA8 gates a mode-2 animation
interrupt and is then set to 1. The SHT record lookup and DamageHandle
resolution use their existing canonical protocols.

The circle path stores the entry distance plus 8. The rectangle path first
tests the actual intersection result. For a forward intersection it uses the
entry distance plus 8; the other angular branch uses zero plus the native
8.0 global. A miss uses distance minus 24 and sets the DamageRegion's length
to that result plus 16. Negative lengths clamp to zero using the original
floating comparison. The angular comparison is `absolute(difference) < pi/2`;
reversing it changes unordered behavior and block order.

Impact effects use the signed SHT word at +0x2E. Their spawn position is the
beam endpoint plus the Shot's copied position; motion is polar length 64,
with both z lanes reset to zero. The handle is registered with EffectInfo,
rotated through the global AnimationPoolOwner and interpolated for 20 frames
in mode 4 from the zero vector at `0x00573278`. This is a second native
consumer of the live-shot initializer's unresolved zero-vector address.
The four-frame path passes 100 to a folded no-op hook before returning the
resolved DamageRegion's damage, or zero if resolution fails.

## Complete interface controls

Eight private controls compare all owned bytes, relocation fields and PE
HIGHLOW positions under locked MSVC 19.44.35211 x86, C++20,
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.

| Native head | Interface | Bytes |
| --- | --- | ---: |
| `0x005064B0` | Shot animation-handle value | 27 |
| `0x00421830` | Shot +0x1C Timer reference, shared physical head | 17 |
| `0x00470B20` | DamageRegion length setter, dimensions.x | 26 |
| `0x004C4B70` | DamageRegion width getter, dimensions.y | 17 |
| `0x00506120` | DamageRegion damage getter | 20 |
| `0x00450560` | AnimationHandle rotation forwarding | 42 |
| `0x00450520` | AnimationPoolOwner resolve-and-rotate | 58 |
| `0x004AAA80` | Circle-intersection forwarding | 51 |

The rotation owner method calls `resolve_handle(index)`, returns early on
failure and sets the Animation's z rotation. Direct handle resolution in a
free function produces a different protocol. The circle wrapper forwards to
the independently decompiled 322-byte geometry routine at `0x00454480`.
The following-beam batch publishes the 27-byte Shot handle getter and
26-byte DamageRegion length setter; the [secondary-hit batch](PLAYER_SHOT_SECONDARY_HIT_RECONSTRUCTION.md)
publishes the 20-byte damage getter. The other controls remain private or
reuse shared physical owners; this investigation adds no separate credit.

## Remaining compiler evidence

The native endpoint-position addition takes the address of the returned
Vector3 temporary after calling `0x0048BD70`; the current candidate passes
EAX directly. The target also has a NOP after EffectInfo registration.
The baseline's missing address formation and NOP account for its seven-byte
size gap, with subsequent register allocation differences.

A named const position snapshot plus a by-value AnimationHandle publication
hypothesis reproduces all 416 instruction operations in order, but changes
stack homes and produces 1,664 bytes. This is a diagnostic control, not an
ABI correction. A named mutable snapshot, reference binding, const return,
conversion operator, rvalue-reference parameter, braced value and explicit
void discard do not close the complete comparison. A nonconst-reference
argument fails to bind the returned temporary.

The Motion copy head has two native callers: this callback and `0x004C0480`.
The latter consumes its returned pointer. A minimal probe using the actual
Vector3/Motion declarations produces identical 32-byte code and two
relocations in C++14 and C++20, including direct EAX forwarding. The full
C++17 candidate cannot compile the actual Worker header's `std::jthread`.
The locked PE has linker version 14.44 and no Rich header; that does not
identify the exact frontend patch or flags. Do not force a public signature
from these temporary-materialization experiments.

The later 410-byte secondary-hit match distinguishes direct list arguments
from explicit Vector2 temporary expressions: the former removes six bytes of
saved reference pointers under C++20. Apply that control to the beam endpoint's
Motion-copy argument before changing its ABI. Preserve the 1,645-byte baseline
and isolate any by-value AnimationHandle registration hypothesis; its callee
and other callers still need independent comparison.

## Reproducible evidence and next work

Evidence is `.analysis/gpt61-shot-hit/`: `inputs/Hit.cpp` and Interfaces.cpp,
`abi-hypotheses.diff`, `const-value-hypothesis.diff`, `control-proof.log`,
`ordinary-diff.log`, the position probe and its proof, and attested interface,
geometry and caller queries. The original callback decompilation and full
native export are under `.analysis/gpt61-shot-controller/`.
Current baseline object/receipt pairs are Hit-private.obj and
Interfaces-private.obj under `build/gpt61-shot-hit/`; both receipts are valid.
Public native source and canonical products are unchanged, so replay scope
for this knowledge checkpoint is zero.

Reconcile the position temporary and registration protocol against complete
callers before changing shared headers. The other large callback ready for
reconstruction is frame-table index 4 at `0x00501F50`, provisionally 1,534
bytes; its attested decompilation is retained in this batch. Matching callback
members also supplies independent identities for the 2,949-byte initializer's
tables.
