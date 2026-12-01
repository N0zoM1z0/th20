# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[WeaponStone task callback](WEAPON_STONE_TASK_CALLBACK_EXACT.md) now matches
all thirteen bytes at 0x00534070. Its initialization owner publishes this
cdecl bridge at update priority 0x1B with WeaponStoneInfo userdata. The bridge
calls the independently exact frame owner and preserves its integer result.

Only its new source/provider changed in the latest checkpoint; no shared
header changed. Replay scope was one fresh unit/provider. The target and
1,368 old canonical files retain their hashes. All six unchanged frontier
closures retain valid receipts. No whole-graph replay ran.

Evidence is `.analysis/gpt61-weapon-stone-task/`: `native.asm`,
`callback-xrefs.txt`, `canonical-proof.log`, `replay.log` and
`products-check.log`. Its canonical pair is
`build/gpt61-weapon-stone-task/Callback.obj` and `Callback.receipt.json`.
All jobs are terminal. Claims remains header-only.

[WeaponStone progress-mesh update](WEAPON_STONE_PROGRESS_MESH_RECONSTRUCTION.md)
retains its complete 1,780-byte comparison, 107 independent relocations and
67 HIGHLOW fields. It preserves live mesh reads, clipping alpha and unordered
branches, real radius uses and observable frame-phase arithmetic. Its
1,675-byte baseline, failed flow candidates and original receipts remain
under `.analysis/gpt61-weapon-stone-mesh/` and
`build/gpt61-weapon-stone-mesh/`; `Mesh.obj` is the accepted canonical object.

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

WeaponStone frame, mesh, both effect initializers and the update bridge are
now complete exact. The 237-byte initialization owner at 0x00532FB0 remains
unclassified and source-missing. Its attested assembly and decompilation are
in `.analysis/gpt61-weapon-stone-task/`. Review the actual Context bind/setter
helpers at 0x005345D0/0x005347B0 and draw callback at 0x0049DEA0 before
implementing its full resource/registration protocol. Native registration
uses the direct update/draw APIs at priorities 0x1B/0x37.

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
