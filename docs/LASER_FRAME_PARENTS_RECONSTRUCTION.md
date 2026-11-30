# Laser update, drawing and shared frame interfaces

Curve's update, all three draw parents and four required operators/accessors
now reproduce eight complete native contributions, totaling 1,990 bytes,
549 instruction heads and 83 relocation fields. The profile is pinned MSVC
19.44.35211, C++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict /sdl /EHsc.

| Native address | Maintained role | Complete bytes |
| --- | --- | ---: |
| `0x004C90D0` | `Angle::operator/(float) const` | 42 |
| `0x004C9100` | `Timer::operator+=(float)` | 33 |
| `0x004C9130` | `Angle::operator+=(const Angle&)` | 49 |
| `0x004D6BB0` | `Animation::texture_v(int32_t)` | 26 |
| `0x004CF5F0` | `LaserCurveInf::update()` | 138 |
| `0x004CFBB0` | `LaserCurveInf::draw()` | 1,287 |
| `0x004D01D0` | `LaserInfiniteInf::draw()` | 189 |
| `0x004D0290` | `LaserLineInf::draw()` | 226 |

## Shared owner and operator contracts

The existing exact 26-byte submission wrapper at `0x0044C570` belongs to
Animation, whose receiver it forwards to `current_animation_pool->draw`.
It is now `Animation::submit_draw()`, shared by Graphics and Laser callers.
Its body remains in the existing Graphics translation unit. The canonical
unit and five Graphics relocation entries retain their physical targets;
only their source owner/name changes. Its existing 26 bytes receive no
additional credit. The Graphics-specific mode setter remains on its prior
view type.

The float Timer overload forwards its argument to scaled `Timer::add`,
without returning a value. Angle division constructs a normalized Angle
from the quotient. Angle accumulation adds another Angle's stored value,
normalizes the sum and returns the receiver by reference. The texture
accessor reads `AnimationBase::vectors_378[corner].y` with the native
eight-byte stride; Curve uses corners zero and two. These are real shared
declarations and single semantic bodies, without alternate matching paths.

## Curve update and strip drawing

Curve update calls virtual +0x18 first and returns minus one on removal.
Otherwise it checks player collision in mode zero, updates both animations,
advances Timer +0x48 by the product of +0x84 and +0x88, clears Laser flag
bit five, and returns zero. The float wrapper retains clock scaling inside
the independently exact Timer callee.

Curve draw walks the 0x20-byte samples with a signed comparison against
the count word at +0x718. Each sample emits two 28-byte textured vertices.
Both receive reciprocal W one, opaque white and the accumulated U; V comes
from Animation corners zero and two. The first sample uses its direction
plus/minus half pi. Later samples add half the wrap-aware difference between
the previous and current perpendicular Angles. Polar displacement uses half
the parameter width. Each vertex then adds the sample position, applies the
selected WindowState mesh X/Y offsets and forces Z to zero.

U advances by `1 / float(signed_count - 1)`. The source retains the original
unchecked count behavior. After the loop, Animation flag bit 21 prevents
the mode-nine strip renderer from applying another XY translation. The
renderer receives twice the sample count. When the signed count is at least
Timer +0x48, the second Animation is placed at the last sample and submitted.

## Infinite and Line drawing

Both linear parents set the first Animation's **base position** through
`0x00470AF0`, then set its rotation to the normalized Laser angle plus half
pi and submit it. This is distinct from `Animation::set_position` at
`0x0045DD60`: the former writes `base.vector_2c`, while the latter writes
`vector_5bc`. They place and submit the second Animation only when Laser
+0x80 equals the external zero, preserving unordered comparison behavior.
Line additionally sets the third Animation's position through the exact
[endpoint helper](LASER_DRAW_ENDPOINT_RECONSTRUCTION.md) and submits it.

## Compiler evidence and verification scope

The four small helpers and Curve update match on their first candidates.
Curve draw initially emitted 1,307 bytes: an external float divisor in each
Angle division created a strict-float temporary. Literal `2.0f` removes both
extra ten-byte sequences while retaining the native constant relocation.
The previous-point half-pi expression and final count/Timer comparison also
retain their observed operand order. The final Curve body includes its
original GS check and every branch; none of these units owns trailing tables.

The eight new units use three just-built fresh objects. The six changed
headers' captured closure contains 1,281 existing units across 389 sources.
This larger replay is required by the Timer/Angle/Animation shared interface
changes and is combined into one explicitly filtered run. All 1,281 pass;
together with the new units, the result is 1,289/1,289 units across 392 fresh
objects. Line/Curve root EH metadata and the +0x10/+0x18/+0x1C/+0x20/+0x4C
entries of all three 34-entry vtables also pass. The existing submission
wrapper and all four Graphics draw callers remain byte-for-byte exact under
the corrected shared member symbol.

Private evidence is `.analysis/gpt61-laser-frame/`: attested helper/Curve
listings, earlier attested linear listings, the first Curve candidate and
alignment, `accept_frame.py`/`acceptance.log`, captured include closures and
replay logs. Canonical objects and adjacent receipts are
`build/gpt61-laser-frame/{Operators,Update,Draw}.obj`.

The next controller update at `0x004CF680` uses the existing
`IntrusiveIterator<Laser>` protocol. Its apparent `0x0040C080(local, 8)`
call is the established MSVC iterator preclear, and `0x0040F160` is
`node_access()`, rather than a unique_ptr operation inferred by Ghidra.
The update increments Laser flag bits one and two as a two-bit field.
Its 39-byte unlink helper at `0x004CFB80` detaches Laser +0x08 and decrements
the controller count. The subsequent 103-byte lifetime helper at
`0x004C7F20` still needs bounded attested review before reconstructing the
complete 694-byte update and its EH region; see private `controller-next.txt`
and the earlier attested listing in `.analysis/gpt61-laser-draw/draw.asm`.
