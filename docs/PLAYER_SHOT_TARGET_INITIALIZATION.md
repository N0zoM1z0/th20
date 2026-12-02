# Target selection and wave launch initialization

Four natural C++ contributions reproduce 674 complete native bytes,
195 attested instruction heads and 41 independently bound relocations.
All internal branches and PE HIGHLOW sites agree. There are no owned tables,
shared tails or EH contributions. Fresh locked builds and complete canonical
replay pass for all four units. The three game-owned entries total 627 bytes;
the 47-byte generic Angle utility's authored origin remains under review.

| Head | Bytes | Operation |
| --- | ---: | --- |
| `0x00500290` | 228 | Initialize direction toward the nearest eligible Enemy |
| `0x00500C50` | 374 | Initialize a phase-dependent wave launch angle |
| `0x00506100` | 25 | Read the controller's pattern counter at +0x12580 |
| `0x00466A20` | 47 | Multiply Angle by a float and normalize in place |

## Recovered protocols

The nearest-target initializer queries the current Context's EnemyController
with Shot position and radius 400, stores the returned EnemyHandle at +0xA0,
and reads its word before resolution. A target selects direction_xy from Shot
to Enemy position; no target selects negative pi/2. The original unchecked
controller and resolved-Enemy uses remain. It returns zero with RET 4.
The 400.0 literal is independently unique at `0x00572660`.

The wave initializer looks up the Shot record and computes an Angle from
`(pi * 2 / 120) * (player(0)->shot_controller()->pattern_frame() % 120)`.
It then assigns amplitude times sine of that Angle. The pattern counter is
controller +0x12580, not the existing shot_frame cooldown at +0x12400.
Both integer conversion and signed remainder are retained.

For record angles below negative pi/2 minus 0.001, the wave Angle is multiplied
by -1 through the real Angle owner. Otherwise, a record angle below negative
pi/2 plus 0.001 returns zero without updating Motion. The remaining path adds
the record angle and publishes the result to Motion. Ordered comparisons and
RET 4 agree with native code.

The [original SHT records](PLAYER_SHOT_RESOURCE_SELECTORS.md) independently
corroborate the +0x24 float amplitude for selector 2: all 43 such records have
approximately three degrees in radians. PlayerShotRecord names that lane
wave_amplitude; other initializer interpretations of the lane are not asserted.
Writing amplitude before the sine expression reproduces the native ordering of
the record-pointer load and SSE load. The sine-first candidate has the same
374-byte extent but reorders eight bytes at +0xB6..+0xBD.

## Evidence and publication scope

A compiled four-entry member-pointer prefix contains null, the accepted
no-target member, the wave member and the nearest-target member. Its complete
16-byte pattern and three HIGHLOW fields independently locate `0x00573178`,
extending the earlier eight-byte initialize prefix. Neither the initializer's
table-load operand nor an assumed complete array extent selects this address.

Evidence is `.analysis/gpt61-shot-target-initialize/`: attested `native.txt`
and `interfaces.txt`, `inputs/`, `proof.log`, `items.json`, `SineFirst.cpp` and
the build logs. Keep Initialize-private.obj and its receipt under
`build/gpt61-shot-target-initialize/` for the independent data prefix. The
earlier private Angle control also reproduced the complete 47-byte operator
under the existing Angle.cpp `/GS- /fp:strict` profile; the canonical provider
comparison now covers the complete owner.

The canonical Angle operation lives in `src/Angle.cpp` and retains that owner's
locked MSVC 19.44.35211 x86 C++20 `/GS- /fp:strict` profile. The two callbacks
and pattern getter live in `src/PlayerShotTargetInitialization.cpp`, built as
`build/gpt61-target-wave-publication/Initialize.obj` with
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.

Changes to Angle.hpp, PlayerStorage.hpp and PlayerShotRecord.hpp select 1,454
existing units in 408 providers through captured includes. The four new units
bring the complete validation scope to 1,458 units in 409 providers, plus nine
affected nonexact/private contexts. `.analysis/gpt61-target-wave-publication/`
retains `old.json`, `items.json`, `contexts.json`, `build.log`, `replay.log`,
`products-proof.log` and `accept.log` for GPT61/SHOT-TARGET-INITIALIZE-02.
All 1,458 units pass complete canonical replay after fresh locked builds.
All 408 previous providers retain their complete runtime sections and
relocation identities, with only the independently validated 47-byte Angle
operation added to its owner. All nine affected contexts retain their complete
runtime and valid receipts. The target and 680 unaffected/protected files
retain their hashes; the four original isolated ABI baseline inputs also
remain unchanged. The generic Angle unit is exact but receives no authored
credit while its origin remains under review.
