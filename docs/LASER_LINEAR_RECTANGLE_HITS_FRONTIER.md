# Line and Infinite rectangle hit-count frontier

Both maintained methods now match in ordinary canonical COFF. The earlier
mixed-language diagnostic link established the original virtual dispatch slots. The sizes below describe the early C++20
`/fp:precise` candidates, which spilled two arguments at the nested
angle-normalization call.

| Family | Address | Native bytes | Early candidate bytes | Source |
| --- | --- | ---: | ---: | --- |
| Line | `0x004CBFA0` | 1772 | 1808 | `src/LaserLineRectangleHits.cpp` |
| Infinite | `0x004CB970` | 1570 | 1606 | `src/LaserInfiniteRectangleHits.cpp` |

## Recovered behavior

Both +0x28 methods retain the six-argument thiscall interface, `RET 0x18`,
argument/cooldown guard, five Vector3 locals, original position snapshot and
512-byte sampled mask. They initialize and mark that mask but do not publish
it or cancel segments. The return is the number of rectangle hits.

Each keeps world and query-local sample positions. The latter begins at
`position - center`, rotated by the query direction, then advances by a polar
vector at the normalized sum of Laser and query directions. Both world
positions advance 16 pixels. Line doubles the local step to 16 after its
initial half-step; Infinite leaves that local step at 8. Both include a sample
when `16 / 2 + distance <= field_74`.

The miss comparisons preserve their native order: local x below negative
half-width, x above half-width, y below negative half-height, then y above
half-height. The forward miss edge retains the original jump structure and
unordered comparison behavior.

A zero overlap output enables Enemy checks. Only Line first checks whether
selected Enemy zero exists. Both then query height, width, y and x separately,
using sprite dimensions scaled by 0.75 and the world sample circle of radius
8. Success writes integer one; an already nonzero output is preserved.

Line starts each hit weight at 15 and applies the same +0x7C speed multiplier
as [Curve](LASER_CURVE_RECTANGLE_HITS_EXACT.md). Infinite starts at 18 and has
no such multiplier. Both add the +0x78 width term with the existing 16/96/80
thresholds and original float-to-integer truncation, then accumulate the
result in LaserController +0x4C.

## Early compiler experiments

A bounded standalone polar-call control emits 63 bytes under C++14 and 92
under C++20 with the same compiler and ordinary flags. The C++14 version
reuses the normalization argument's stack slot for the returned float, matching
the native call shape. C++20 materializes the length and normalized angle in
two stack locals, as the full candidates do. C++17 retains the larger full
candidate. Changing float mode alone, EH or SDL did not remove the spills
while the division operands were external.

C++14 cannot simply replace the provider profile: the maintained interfaces
use real PMR types. Forcing `_HAS_CXX17=1` under C++14 fails in the pinned STL
headers. No compatibility types or substitute layouts were added. The local
noexcept call control also retains the larger emission. The attempted
`/Zc:strongEvalOrder-` option is unrecognized by this MSVC and was ignored.
Those controls did not yet recover the native nested call.

Existing exact Curve and geometry units supply independent helper and
constant bindings. The early two-provider experiment did not change any
existing exact provider.

## Mixed-language LTCG resolution

A shared natural C++14 `set_rectangle_sample_step<Vector3>` template now
expresses the nested normalization and polar call with the native argument
evaluation order. Its explicit instantiation uses only the real Vector3,
Angle and motion interfaces; the C++20 receivers retain their actual PMR
owners. The template is imported by the same focused LTCG link used for
the 12,140-byte Bullet dispatcher. No STL overlay or synthetic callee is
needed.

The installed Line and Infinite bodies match all 1,772 and 1,570 native
bytes after independent relocation replay. Their original 37/34 direct
call offsets and 36/29 HIGHLOW fields all match, including the complete
16-byte sign mask and immutable float values. Both actual +0x28 virtual
table slots point to the reconstructed methods. Shifting the linked Enemy
animation method, width constant or Line vtable is rejected. All 18 units
from the three additional ordinary COFF providers pass (10,130 bytes).
The existing Bullet parent and Animation VM remain exact in the focused
link.

The real 8.0f and 80.0f constants are shared with their existing stage and
other consumers rather than duplicated. The six added/renamed constants
have native address anchors; the two new methods reuse the existing 2.0f
and 16.0f owners. All 16 affected canonical units passed; the two nonexact
stage consumers compiled. The earlier 1,808/1,606 byte C++20 probes are
superseded by this linked result. The linked comparison is a repository
diagnostic, not a new ordinary-COFF unit or Factory accepted receipt.
Private evidence: `.analysis/gptweb-linear-hits/`.

## Ordinary COFF probes

C++20 with `/fp:strict` emits the original call when both operands of
`16.0f / 2.0f` are visible constants in
`polar(local_step, normalize_angle(angle + direction), 16.0f / 2.0f)`.
Leaving one operand opaque retains spills; `/fp:precise` folds the division
and produces a different call shape. This removes the need for the C++14
helper without changing the shared Laser interfaces.

The Line and Infinite canonical providers match all 1,772 and 1,570 bytes,
with 73 and 63 independently bound relocations respectively. The native `+0x28` virtual slots
and emitted literal data also agree. Sources and proof logs are under
`.analysis/gpt62-large-unclassified/`. The maintained providers now use the same strict profile, and their canonical
objects replace the Laser-only LTCG helper in the focused Bullet diagnostic.
The unrelated Bullet draw helper retains its existing profile. Both ordinary
providers passed a fresh scoped replay (2/2 units).
