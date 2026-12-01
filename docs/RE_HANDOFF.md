# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[WeaponStone progress-mesh update](WEAPON_STONE_PROGRESS_MESH_RECONSTRUCTION.md)
now matches all 1,780 bytes at 0x00533970, with 107 independently bound
relocations and 67 HIGHLOW fields. It preserves live mesh reads, viewport
alpha, unordered comparison branches, the used radius constant, frame-phase
floating-point effects and repeated bound getters. All 444 instructions are
compared, including the unreachable five-byte jump at 0x00533C92.

Only this source and one new provider changed; no shared header changed.
Replay scope was one fresh unit/provider. The target and 1,366 old canonical
files retain their hashes. All six unchanged frontier closures retain valid
receipts, so their previous evidence is reused. No whole-graph replay ran.

Evidence is `.analysis/gpt61-weapon-stone-mesh/`: `native.asm`,
`complete-native.asm`, `phase-flags-frame3.log`, `canonical-proof.log`,
`replay.log` and `products-check.log`. The 1,675-byte baseline, 1,775/1,785-byte
failed flow candidates and original receipts are retained. The canonical
pair is `build/gpt61-weapon-stone-mesh/Mesh.obj` and `Mesh.receipt.json`.
All jobs are terminal. Claims remains header-only.

[WeaponStone frame update](WEAPON_STONE_FRAME_EXACT.md) retains its complete
1,018-byte comparison and observed Game bit-6 byte-return protocol. The latest
Dialogue/VM frontier pairs remain under `build/gpt61-weapon-stone-frame/`;
Draw, Infinite, Line and Particle keep their existing Bullet frontier paths.
The preserved frame baseline and narrow ABI contexts remain useful evidence.

[WeaponStone configuration](WEAPON_STONE_CONFIGURATION_EXACT.md) retains the
complete delegates, requested-choice reader, typed 72-byte factory table and
Weapon release chain. Its preceding 559-unit/99-provider replay passed the
captured three-header closure. Factory interfaces and diagnostic identities
are established, but their concrete allocation owners and source bodies remain
open. Six folded accessor roles and the bit-6 helper receive no duplicate credit.

[Effect initialization](WEAPON_STONE_EFFECT_INITIALIZERS_EXACT.md),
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

WeaponStone frame, mesh and both effect initializers are now complete exact.
The small adjacent function at 0x00534070 remains unclassified; review its
actual code and callers before assigning an owner or origin. Continue through
one bounded native owner/protocol at a time.

The sixteen 21-byte factory interfaces have independent native identities but
no complete concrete storage/constructors or source bodies. Follow their
diagnostic types and actual allocation/constructor evidence before declaring
derived layouts. The saved-state pointer reader remains an opaque non-owning
play view; the shared native getter at 0x00421810 reads +1C.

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
unchanged Infinite, Line and Particle frontier pairs remain in
`build/gpt61-bullet-creation/`; unchanged Draw remains under
`build/gpt61-bullet-reset/`. The latest Dialogue and VM pairs are under
`build/gpt61-weapon-stone-frame/`; Phase and Progress are canonical in
`build/gpt61-weapon-stone-effect-scopes/`. Other canonical products retain
their existing paths. Preserve supplied `../game_exe/`, pinned tools, this game's
Wine prefix and Ghidra project.
