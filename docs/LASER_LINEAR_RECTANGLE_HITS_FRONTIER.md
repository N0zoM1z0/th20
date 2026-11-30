# Line and Infinite rectangle hit-count frontier

Natural source now covers both remaining sampled rectangle hit-count methods.
Neither is exact: the pinned C++20 compiler emits two additional float argument
values around the nested angle-normalization call. The complete candidate
sizes are 1,808 bytes for Line versus 1,772 native, and 1,606 for Infinite versus
1,570 native. No exact units or authored exact bytes are added.

| Family | Address | Native bytes | Candidate bytes | Source |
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

## Compiler evidence and next action

A bounded standalone polar-call control emits 63 bytes under C++14 and 92
under C++20 with the same compiler and ordinary flags. The C++14 version
reuses the normalization argument's stack slot for the returned float, matching
the native call shape. C++20 materializes the length and normalized angle in
two stack locals, as the full candidates do. C++17 retains the larger full
candidate. Changing float mode, EH or SDL does not remove this difference.

C++14 cannot simply replace the provider profile: the maintained interfaces
use real PMR types. Forcing `_HAS_CXX17=1` under C++14 fails in the pinned STL
headers. No compatibility types or substitute layouts were added. The local
noexcept call control also retains the larger emission. The attempted
`/Zc:strongEvalOrder-` option is unrecognized by this MSVC and was ignored.
The original expression and build mode remain unresolved; investigate that
call boundary before admitting either complete function.

Existing exact Curve and geometry units supply independent helper and
constant bindings. Raw attested decompilation/listings, source candidates,
complete instruction differences, compiler controls and fresh public-source
build receipts remain in `.analysis/gpt61-linear-rectangle/` and
`build/gpt61-linear-rectangle/`. Only the two new providers were compiled;
existing exact providers and their receipts are unchanged, so their replay
scope is zero.
