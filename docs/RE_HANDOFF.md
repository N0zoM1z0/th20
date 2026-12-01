# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[WeaponStone initialization](WEAPON_STONE_INITIALIZATION_EXACT.md) now matches
all 237 bytes at 0x00532FB0 and the 48-byte Context selector. Four complete
support units cover Context publication, the real draw continuation/bridge
and the resource-load forwarding layer; their origins remain pending. The
initializer preserves Context publication before file failure, enabled
0x1B/0x37 callback registration, configuration order and Timer resets.

Three headers gained only nonvirtual declarations. Their captured include
closure selected 748 old units in 194 providers. All 754 scoped units pass
from 196 fresh providers. Every old runtime byte and relocation role is
retained; the target and 982 unaffected canonical files keep their hashes.
Five affected frontiers retain their complete candidate/runtime contents;
unchanged Draw reuses its valid receipt. No whole-graph replay ran.

Evidence is `.analysis/gpt61-weapon-stone-initialize/`: `helpers.asm`,
`draw-and-resource.asm`, `canonical-proof.log`, `replay.log`,
`products-check.log` and `frontier-recheck.log`. The initializer's attested
listing is in `.analysis/gpt61-weapon-stone-task/native.asm`. The first
238-byte private source/object/receipt and the three baseline public headers
are preserved. Canonical pairs are `Initialize.obj` and `LoadForward.obj`
under `build/gpt61-weapon-stone-initialize/`. All jobs are terminal; claims
remains header-only.

The prior [update task bridge](WEAPON_STONE_TASK_CALLBACK_EXACT.md) keeps its
complete thirteen-byte comparison. The latest Dialogue, Infinite, Line,
Particle and VM frontier pairs are now under
`build/gpt61-weapon-stone-initialize/`; unchanged Draw remains under
`build/gpt61-bullet-reset/`.

[WeaponStone progress-mesh update](WEAPON_STONE_PROGRESS_MESH_RECONSTRUCTION.md)
retains its complete 1,780-byte comparison, 107 independent relocations and
67 HIGHLOW fields. It preserves live mesh reads, clipping alpha and unordered
branches, real radius uses and observable frame-phase arithmetic. Its
1,675-byte baseline, failed flow candidates and original receipts remain
under `.analysis/gpt61-weapon-stone-mesh/` and
`build/gpt61-weapon-stone-mesh/`; `Mesh.obj` is the accepted canonical object.

[WeaponStone frame update](WEAPON_STONE_FRAME_EXACT.md) retains its complete
1,018-byte comparison and observed Game bit-6 byte-return protocol. Its
preserved baseline and narrow ABI contexts remain useful evidence.

[WeaponStone configuration](WEAPON_STONE_CONFIGURATION_EXACT.md) retains the
complete delegates, requested-choice reader, typed 72-byte factory table and
Weapon release chain. Factory interfaces and diagnostic identities are
established, but their concrete allocation owners and source bodies remain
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

WeaponStone initialization, frame, mesh, both effect initializers and update
bridge are now complete exact. Follow the creation entry at 0x00534DD0,
independently called by shared scene setup, through actual allocation,
initialization failure and cleanup. Review the unclassified lifetime bodies
around 0x00532970/0x00532AE0 before assigning source or compiler ownership;
do not infer destruction from the separate transition-retirement method.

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
`build/core142-canonical/TaskInfo.obj`, with their fresh receipts. Creation
products remain in `build/gpt61-bullet-creation/`. The current Dialogue,
Infinite, Line, Particle and VM frontier pairs are under
`build/gpt61-weapon-stone-initialize/`; unchanged Draw remains in
`build/gpt61-bullet-reset/`. Phase and Progress are canonical in
`build/gpt61-weapon-stone-effect-scopes/`. Other canonical products retain
their existing paths. Preserve supplied `../game_exe/`, pinned tools, this game's
Wine prefix and Ghidra project.
