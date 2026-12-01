# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[WeaponStone creation and destruction](WEAPON_STONE_CREATION_LIFETIME_EXACT.md)
now match the complete 82/274-byte native bodies. Six units compare 597
code/alignment bytes, including the allocator, scalar deleting entry and
allocation cleanup/handler. The destructor owns five INT3 bytes; the cleanup
is eighteen code bytes plus five owned INT3 bytes. Two formerly omitted EH
entries are now inventoried as compiler code. Only creation and destruction
add authored coverage; allocation origin stays pending.

No existing source or header changed. Two fresh providers supply all six
passing units; the final owned-extent replay reuses those valid receipts.
The target, 1,374 old canonical files and twelve frontier files retain their
hashes. All six unchanged frontier receipts remain valid. The existing
constructor's deleting fallback and all three vtable method slots agree.
No old provider, frontier or whole-graph cold replay was run.

Evidence is `.analysis/gpt61-weapon-stone-lifetime/`: `native.asm`,
`allocation-eh.asm`, `canonical-proof.log`, `replay.log`,
`owned-replay.log` and `products-check.log`. The first private source used
`shutdown`; native evidence requires `shitdown`, and that original failed
source/object/receipt is retained. The complete allocation graph includes
23-byte cleanup contribution, 29-byte handler and 44-byte metadata. Canonical
pairs are `Creation.obj` and `Lifetime.obj` under
`build/gpt61-weapon-stone-lifetime/`. All jobs are terminal; claims remains
header-only.

[Initialization](WEAPON_STONE_INITIALIZATION_EXACT.md) retains its complete
237-byte protocol and Context selector/publication helpers. Context is
published before file failure, callbacks register enabled at 0x1B/0x37,
configuration stays in kind-1 then kind-0 order, and the two Timers reset.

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

WeaponStone creation, initialization, frame, mesh and resource-owning
teardown are now complete exact. The adjacent 217-byte entry at 0x005330A0
and 198-byte entry at 0x005331E0 remain unclassified. Review their actual
callers, arguments and receiver fields before assigning an owner or protocol.
The scalar deleting entry and its weak vector fallback are already checked;
do not count that compiler code again when completing other owners.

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
