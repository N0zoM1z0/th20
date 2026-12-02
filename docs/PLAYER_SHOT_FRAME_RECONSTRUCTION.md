# PlayerShot frame and corner bounds

Natural maintained C++ now reproduces the complete Shot frame at
`0x00504480` and its four-corner bounds predicate at `0x00506570`.
All nine new configured comparisons and 1,364 affected old units pass in
379 fresh providers. Six game-specific heads are accepted as authored exact;
three generic Angle/Motion heads match with origin still under review.

| Native function | Code | Full comparison | Relocations |
| --- | ---: | ---: | ---: |
| PlayerShot::update | 1,198 | 1,220 | 80 |
| shot_corners_outside_view | 781 | 781 | 52 |
| Player::shot_record | 46 | 46 | 0 |
| DamageRegion::set_angle | 36 | 36 | 1 |
| DamageRegion::set_dimensions | 30 | 30 | 0 |
| DamageRegion::set_damage | 25 | 25 | 0 |

The six game-specific roots total 2,116 authored bytes. The frame's complete
contribution includes two alignment bytes and five switch destinations at
`0x00504930`. All 350 frame instructions and 176 bounds instructions are
reachable and agree with the attested Ghidra listing. Complete comparison
covers the frame's 20 HIGHLOW fields and the bounds predicate's 36.

## Native behavior and useful compiler findings

The frame obtains its current SHT record afresh from Context/Player. A
positive animation-end frame cancels the handle once its Timer reaches that
threshold, then assigns -999. The +0x44 member callback returns an integer;
nonzero retires the shot. Active motion advances angle and speed unless the
shot state is two. The frame then resolves the animation through the real
pool owner, preserves the native null-retirement branch, updates damage
geometry and copies the current position into the animation.

Types two and eight bypass corner retirement. Other types project four
corners and test them once the Timer reaches 15. Both Timer calls use
`at_least`, not `greater_than`: independent canonical relocation binding
caught that semantic error after ordinary-byte agreement. The predicate
takes the four-element corner array by reference and the caller's player
index; the latter is unused in this native body. It returns one only if all
four corners lie outside the strict interior of the WindowState rectangle.
Preserving the actual <=/>= expression order also preserves unordered
floating-point branches. The positive-interior rewrite did not match.

Animation orientation selects five modes from Base+0x4A2 bits 5..7. The
side-facing mode flips horizontal scale across the half-pi boundaries.
The other modes use the current Motion Angle, not the initializer's record
angle. Capturing each returned Angle reference before the corresponding
arithmetic operation preserves native evaluation order without extra argument
spills. Float subtraction uses `angle_difference`; a plain subtraction
produced 42 bytes instead of the native 59.

## Shared value types and supporting scope

The Hit controller's returned and searched values, DamageRegion's own
identifier and Shot+0xDC now share `DamageHandle`. Lookup makes the observed
whole-value copy directly; it no longer converts through an unrelated tag.
The default constructor and explicit word constructor remain separate:
Shot construction explicitly supplies zero, preserving its original call.
The default/get/set/equality operations replay at existing shared physical
heads and receive no duplicate authored credit.

The Shot and controller Angle fields and typed pointers are documented in
the [initialization evidence](PLAYER_SHOT_INITIALIZATION_FRONTIER.md).
The +0x48 word remains unresolved. The speculative 64-bit group setter and
the larger initializer have not been published. Public callbacks +0x40,
+0x44 and +0x4C retain their observed member-call stack widths. The second
+0x4C argument's semantic type is under review after the
[larger hit-callback query](PLAYER_SHOT_CONTROLLER_RECONSTRUCTION.md) found
nullable two-float access.

Motion angle access, nonthrowing angle advance, speed advance and Angle
subtraction are also fully compared. The 78-byte nonthrowing wrapper includes
five owned INT3 bytes in its 83-byte contribution. Its shared 29-byte handler
and complete 36-byte empty-state metadata agree. Generic Angle/Motion origin
remains under review; these utilities add no authored credit.

## Validation evidence

The locked compiler is 19.44.35211, using C++20, `/Od /Ob0 /GS /Gy /Zl`,
SSE2, precise floating point, `/sdl /EHsc`. The shared-header closure selected
1,364 old units from 376 providers. All old units pass and all 376 complete
runtime contributions retain their bytes and roles under the five reviewed
type-tag corrections. Five affected context frontiers rebuild unchanged;
Dialogue retains a valid unchanged receipt. The maintained 4,072-byte Player
state-frame consumer also preserves its complete runtime under the damage
return-tag correction. It remains nonexact. The target and 656 unaffected
canonical/frontier files retain their hashes.

The three new providers were cold-built once. The nine configured units reuse
those same fresh receipts for the final canonical comparison. Shared aliases,
the full handler and complete metadata are separately compared without adding
overlapping manifest units. No whole-graph replay was run.

Evidence is `.analysis/gpt61-player-shot-fire/`: attested frame, initializer,
callback, interface and subtraction queries; `frame-control-flow.json`;
`frame-private-proof.log`, `frame-canonical-proof.log` and
`new-frame-replay.log`, `new-configured-replay.log`, `affected-frame-replay.log`
and `frame-products-check.log`; the retained private inputs and public header
preimages. Canonical providers are `Controls.obj`, `Bounds-array.obj` and
`Update.obj` under `build/gpt61-player-shot-fire/`. The larger 2,949-byte
initializer still needs independent callback-table and zero-vector identities.
