# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[WeaponStone activation](WEAPON_STONE_ACTIVATION_FRONTIER.md) now supplies the
complete 252-byte enable and 99-byte component-state dispatcher, including
its owned NOP and four-entry table (116 compared bytes). Four byte setters,
the iterator increment, marker clear and two mutating clamp readers also
pass complete comparisons. Ten physical units add 351 authored bytes; the
eight primitive origins stay under review. The counter reset shares an
existing physical clear and receives no duplicate unit or credit.

Four public headers gain nonvirtual declarations without layout changes.
The actual captured include closure contains 561 old units in 100 providers.
The complete scoped replay passes 571 units in 102 fresh providers, and all
100 old providers retain every runtime byte and relocation role. The target
and 1,154 unaffected canonical files retain their hashes. Dialogue, Phase and
Progress are the only affected existing nonexact frontier providers; their
fresh complete candidates and runtime sections remain identical. Five unchanged
frontier providers reuse their valid source/include closures and receipts.
No whole-graph replay was used. Claims remains header-only.

Evidence is `.analysis/gpt61-weapon-stone-activation/`: `canonical-proof.log`,
`replay.log`, `products-check.log`, `frontier-recheck.log`, `reset-current.diff`
and attested native listings. New canonical objects and the three refreshed
frontiers are under `build/gpt61-weapon-stone-activation/`. The earlier private
source contexts retain 20 reset and 23 enable headers at their original receipt
hashes. Historical receipts remain unchanged.
All jobs in this checkpoint are terminal; do not restart their old handles.

[Shared task activation](TASK_CALLBACK_ACTIVATION_EXACT.md) retains one real
semantic body for TaskInfo's helper and Bullet's enable override, one physical
53-byte owner, the separate 20-byte virtual wrapper and the compiler deleting
entry. [Bullet creation](BULLET_CREATION_EXACT.md),
[initialization](BULLET_INITIALIZATION_EXACT.md),
[lifetime](BULLET_CONTROLLER_LIFETIME_EXACT.md) and
[stage reset](BULLET_STAGE_RESET_EXACT.md) retain their complete comparisons.
Generate overall progress from canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Next useful work

WeaponStone's full public reset remains 831 bytes against native 834, with
40 known relocation roles and three missing NOPs before local table
initializations. Const/nonconst tables and `/Z7` preserve that frontier; do not
repeat them or add padding. A private ResetScoped.cpp limits each table to its
configuration block. It is prepared but uncompiled; the existing corner/ribbon
scope evidence motivates this bounded lifetime hypothesis. The play pointer
reader remains an opaque non-owning interface, and configure_from_record's
134-byte body still needs its actual four delegates reconstructed. WeaponStone
disable is already exact (20 bytes).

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
