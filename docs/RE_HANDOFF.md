# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[WeaponStone stage reset](WEAPON_STONE_ACTIVATION_FRONTIER.md) now matches all
834 native bytes, with 232 instructions, 40 independently bound relocations and
one PE HIGHLOW field. Two threshold-table lifetimes and one stage-progress
block naturally reproduce the three formerly missing NOPs. Three table-only
blocks emitted 835 bytes; extending the final lifetime through progress
adjustment and return yields the complete native body.

The only changed native input is WeaponStoneStageReset.cpp. Its three existing
units and the new reset unit pass `4/4` from one fresh provider. Every other
runtime byte and role in that object is unchanged. The target and 1,356
unaffected canonical files retain their hashes. All eight existing nonexact
frontier objects, receipts and source/include closures are unchanged, so prior
complete evidence is reused. No header changes or whole-graph replay.

Evidence is `.analysis/gpt61-weapon-stone-reset/`: `canonical-proof.log`,
`replay.log`, `products-check.log` and `reset-unit.toml`. Its `before/` retains
the actual former 831-byte public object, receipt and source. Failed and
successful private scope probes remain under
`.analysis/gpt61-weapon-stone-activation/`, with original 20-header reset and
23-header enable contexts. Historical receipts are intact. All jobs are
terminal; do not restart old handles. Claims remains header-only.

The preceding [WeaponStone activation](WEAPON_STONE_ACTIVATION_FRONTIER.md)
checkpoint accepted 252-byte enable, 99-byte component mapping plus its complete
116-byte owned contribution, and eight primitive helpers. It passed the captured
four-header closure: 571 units from 102 fresh providers, including all 100
old providers' complete runtime contributions. Only enable and the component
mapping received authored credit; the primitive origins remain under review.
Counter reset shares an existing clear and is counted once.

[Shared task activation](TASK_CALLBACK_ACTIVATION_EXACT.md) retains TaskInfo's
helper and Bullet's real override from one semantic body and physical 53-byte
owner. [Bullet creation](BULLET_CREATION_EXACT.md),
[initialization](BULLET_INITIALIZATION_EXACT.md),
[lifetime](BULLET_CONTROLLER_LIFETIME_EXACT.md) and
[stage reset](BULLET_STAGE_RESET_EXACT.md) retain their complete comparisons.
Generate overall progress from canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Next useful work

WeaponStone enable and reset are exact. The 134-byte configure_from_record
body still needs its actual four delegates reconstructed (`0x00534420`,
`0x005347D0`, `0x005344D0`, `0x00534600`) and their record getter roles reviewed.
Use a bounded attested Ghidra query. The saved-state pointer reader remains
an opaque non-owning play interface. WeaponStone disable is already exact
(20 bytes).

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
`build/gpt61-bullet-reset/`. The latest Dialogue, Phase and Progress pairs are
under `build/gpt61-weapon-stone-activation/`. Other canonical products retain
their existing paths. Preserve supplied `../game_exe/`, pinned tools, this game's
Wine prefix and Ghidra project.
