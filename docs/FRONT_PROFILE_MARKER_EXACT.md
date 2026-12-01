# Front boss-profile marker and indexed stage groups

`FrontInf::ensure_boss_profile_marker()` at `0x004B8F60` matches its complete
230-byte contribution, 61 native instruction heads and eight independently
bound relocations. The maintained implementation is `src/FrontProfileMarker.cpp`.

The method tests the actual `handle_cc` through the existing integer-result
fastcall resolver, which also clears a stale handle. A valid handle suppresses
creation. Otherwise it initializes script 150 and calls the live mutating
Session `clamped_field_1fc()` getter. Values at least 41 select stage group zero;
lower values select group one. A negative group marker changes script to -1;
a nonnegative marker is added to 150. Only a nonnegative final script spawns
through the current `front_file`, with null expected stem, layer -1 and null
Animation output. The returned four-byte handle is assigned directly.

## Record layout recovered from two consumers

The native marker loads retain `0x34 * 0` and `0x34 * 1` calculations before
reading at current-row `+0x94`. Direct named `field_94/field_c8` reads omit this
indexed address calculation. Card start and Front dialogue independently
establish script-set origin `+0x64` and the same `0x34` group stride. Together,
these consumers support `StageAnimationGroup`: a 48-byte `StageScriptSet`
followed by a signed profile marker at group `+0x30`.

`StageDefinition` now contains four such groups at row `+0x64`. The marker
words occupy the same `94/C8/FC/130` positions, and the complete row remains
308 bytes. The preceding `field_60` retains its unknown meaning. No field,
value or filename was added or omitted. The aggregate initializer simply
expresses the grouping; the full eight-row table still reproduces all 2,464
bytes and 156 independently bound filename pointers, including the complete
native HIGHLOW set.

The two spell-background descriptors and three two-word references remain
unchanged within each script set. Existing Card and dialogue readers retain
their original evaluation order and pointer reloads. This change closes the
marker grouping question left by the earlier
[stage layout](STAGE_DEFINITION_NATIVE_LAYOUT.md) and
[stage loading](FRONT_STAGE_LOADING_EXACT.md) investigations.

## Evidence and affected comparison

The target is the locked Japanese TH20 v1.00a Steamless executable. The build
uses MSVC 19.44.35211 with `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc`. The full attested native method is in
`.analysis/gpt61-front-frame/support.asm`; its interface is in `interfaces-1.c`.
Existing complete canonical Session, handle-validity and spawn contributions,
and the independently reconstructed current-row owner bind all relocations.

`.analysis/gpt61-front-profile-marker/prove.py --canonical` checks the full
method, exported heads, branches and native HIGHLOW fields. Canonical products
are `build/gpt61-front-profile-marker/Marker.obj` and its fresh receipt. The
existing `prove_stage_load.py --canonical` recipe rechecks the complete static
table and its filename bindings against the fresh Stage provider.

The changed `StageDefinition.hpp` closure contains 34 old units in seven
providers. All **35/35 affected-only comparisons pass from eight fresh
providers**. Every old provider retains its complete runtime sections and
relocation roles. The affected Dialogue frontier retains all 622 candidate
bytes and 30 relocation roles; seven other frontier closures are unchanged.
The target and 1,320 unaffected canonical files retain their captured hashes.
Logs under `.analysis/gpt61-front-profile-marker/` are `replay.log`,
`canonical-proof.log`, `stage-proof.log`, `products-check.log` and
`frontier-recheck.log`. No whole-graph replay was run.
