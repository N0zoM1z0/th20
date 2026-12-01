# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[WeaponStone configuration](WEAPON_STONE_CONFIGURATION_EXACT.md) now supplies
the complete 134-byte entry, 131-byte main delegate, three 211-byte side
delegates and 75-byte requested-component reader with its owned switch table
(92 compared bytes). Six game methods add 973 authored bytes. The complete
97-byte Weapon release, 16-byte SDK destruction and 46-byte compiler deleting
entries also pass, without authored credit. The release origin stays under
review. Six raw getter/setter roles fold with existing canonical heads and
receive no duplicate units or credit.

The writable factory table has two rows of nine entries and matches all 72
bytes and 18 HIGHLOW fields. Sixteen complete native 21-byte factory entries and
their unique concrete-type diagnostic strings independently bind the table.
Each ninth entry repeats that character's red factory. Factory source bodies
and concrete allocation owners remain open; WeaponFactory.hpp adds genuine
interfaces, without claiming source presence for their declarations.

Three public headers gain nonvirtual declarations, without layout or vtable
changes. The actual captured closure contains 550 old units in 98 providers.
All 559 scoped units pass from 99 fresh providers. All 98 old providers retain
complete runtime bytes and relocation roles. The target and 1,166 unaffected
canonical files retain their hashes. Only Dialogue among the six existing
nonexact frontier providers includes a changed header; its fresh complete
candidate and runtime contributions are unchanged. Five unchanged closures
reuse their valid receipts. No whole-graph replay was run.

Evidence is `.analysis/gpt61-weapon-stone-configuration/`: attested listings,
`canonical-proof.log`, `replay.log`, `products-check.log`, `frontier-recheck.log`
and captured baselines. `inputs/` retains the private 22-header context and
new source/interface. The canonical provider and latest Dialogue frontier are
under `build/gpt61-weapon-stone-configuration/`. All jobs are terminal; do not
restart old handles. Claims remains header-only.

Requested fields +1C/+24/+20/+28 differ from active fields +0C/+14/+10/+18.
Choice 8 on a side component copies the live requested main choice and sets
its +2E/+2D/+2F byte; it is not random selection. The folded getter at
0x00421810 reads +1C. The earlier saved-state-reader +24 note is corrected;
no native pointer-reader implementation or exact binding changed.

[WeaponStone effect initialization](WEAPON_STONE_EFFECT_INITIALIZERS_EXACT.md),
[activation and reset](WEAPON_STONE_ACTIVATION_FRONTIER.md),
[shared task activation](TASK_CALLBACK_ACTIVATION_EXACT.md) and
[Bullet creation](BULLET_CREATION_EXACT.md),
[initialization](BULLET_INITIALIZATION_EXACT.md),
[lifetime](BULLET_CONTROLLER_LIFETIME_EXACT.md) and
[stage reset](BULLET_STAGE_RESET_EXACT.md) retain their complete comparisons.
Generate overall progress from canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Next useful work

WeaponStone's 1,018-byte update_main at 0x00532B20 remains a natural but
nonexact source. The old 1,008-byte candidate needs a current private full
comparison, with live Game/Front gates, phase transitions and cancellation
policy reviewed against bounded attested native evidence. Its 581-byte phase
effect callee is now complete exact; do not rely on the older sibling size
claims in the frame note. Compare the cancellation-policy temporaries with
the lowering of a direct boolean expression before retaining both locals.

The sixteen 21-byte factory interfaces have native identities but no source
bodies or complete concrete allocation owners. Their diagnostic strings are
retained in the configuration evidence; do not infer derived storage from
those names alone. The play pointer reader remains an opaque non-owning view.

[Bullet draw-group](BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md) remains
nonexact: fresh public baseline 283 bytes against native 273. Direct arguments,
scalar braces, `/permissive` and private Angle getter visibility all emit
293 bytes with both arguments staged. Five complete objects/receipts and
21 baseline headers are retained under `.analysis/gpt61-bullet-draw-group/`
and `build/gpt61-bullet-draw-group/`. Do not repeat those forms or the missing
historical core371–375 profile matrix as speculative fixes.

Generic list reset/prepend retain their known ModRM differences; read the
investigations linked from the reset note before repeating trials. Pause
transition `0x004E5F30` (359 bytes) needs a real Pause owner. Dialogue and
the deeper SDK copy chain remain open; see
[Ascii private frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md).

## Protected products

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256:

`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`

The embedded title/replay label is 1.00c in this same file. No playable whole
build has been linked or runtime-validated. Shared task activation products are
`build/gpt61-bullet-enable/Activation.obj` and
`build/core142-canonical/TaskInfo.obj`, with their fresh receipts. Creation and
the unchanged Infinite, Line, Particle and VM frontier pairs
remain in `build/gpt61-bullet-creation/`; unchanged Draw remains under
`build/gpt61-bullet-reset/`. The latest Dialogue frontier pair is
under `build/gpt61-weapon-stone-configuration/`; Phase and Progress are now canonical
in `build/gpt61-weapon-stone-effect-scopes/`. Other canonical products retain
their existing paths. Preserve supplied `../game_exe/`, pinned tools, this game's
Wine prefix and Ghidra project.
