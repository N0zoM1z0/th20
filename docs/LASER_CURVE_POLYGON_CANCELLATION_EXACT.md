# Curve polygon cancellation

Curve vtable +0x34 selects `0x004CD2D0`, a complete 683-byte regular-polygon
cancellation method. `LaserCurveInf::cancel_polygon` reproduces all 159
instruction heads and ten relocation fields with pinned MSVC 19.44.35211 and
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:strict /sdl /EHsc`.

## Correct virtual interface

The original predicate call is `geometry::regular_polygon_point` at
`0x004570F0`, whose existing exact implementation takes six floats and an
integer side count. The Curve method therefore receives a center reference,
radius, direction, side count, mode and argument. It returns a 32-bit hit
count and uses the original thiscall `RET 0x18` for six stack arguments.
The provisional `void slot_34()` declaration is replaced by that typed
`cancel_polygon` interface. Mode is unused in this body; argument controls
the existing `field_6cc` early-exit guard.

## Samples, effects and retirement

The method zeroes a 512-byte local mask and traverses `parameters.count`
samples in 0x20-byte records. Each sample's position is tested against the
regular polygon. A hit sets its mask byte, increments the result and updates
the selected BulletController's cancellation counter. A hit at a sample index
divisible by twenty spawns the existing `bullet` animation resource with script index
`parameters.color * 2 + 0xD4`. The native body also snapshots all three
base-position lanes before traversal; the source retains those stores.

If every sample is hit, the method sets the Laser's retirement phase to one
through the original flag mask. Otherwise a positive hit count dispatches
`cancel_segments(mask, point_index)` through virtual +0x38. The source retains
the original mask size, unchecked iteration bounds and empty-count behavior.

## Complete comparison and affected scope

The first source compile matches the complete 683-byte contribution. The
Curve constructor's independently bound vtable establishes the root at
+0x34. Existing canonical roles establish the polygon predicate, Vector3,
Context, BulletController, AnimationFile, memset and cookie targets. The
complete seven-byte `bullet` literal agrees with its existing Circle-method
binding at `0x0056FD14`. All PE HIGHLOW fields, instruction heads and internal
branch destinations agree; no extent is shortened.

The changed Laser/Curve declarations affect 121 existing units across 55
source providers, captured before editing. All 122 canonical comparisons pass
after 56 fresh builds, including the new polygon provider. Private evidence is
`.analysis/gpt61-curve-segments/`, with the canonical object and receipt at
`build/gpt61-curve-segments/CancelPolygon.obj` and its adjacent receipt.

## Next dependency: rectangle hit counting

The same bounded analysis identified Curve +0x28 at `0x004CB510` (provisional
1,116 bytes). It counts samples in a rotated rectangle, publishes an overlap
result through an integer pointer and accumulates per-hit weights into the
context's LaserController+0x4C. Its enemy-overlap test obtains selected Enemy
zero's first animation and sprite dimensions, then checks the sample circle.

The missing 45-byte selector at `0x004D6B80` indexes the vector at Enemy+0x94
and resolves the leading AnimationHandle. The existing layout identifies
that vector as `Enemy::state.animations`; the selector's return is consumed
as an Animation pointer by the following `sprite_data` call. Recover the real
Enemy member and its typed vector/handle dependencies before implementing
the rectangle path. Capture the Enemy-header include closure before editing;
this is a separate dependency from the polygon checkpoint. Attested parent
and selector decompilations remain in the same private evidence directory.
