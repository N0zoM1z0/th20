# TH20 reconstruction handoff

The current source checkpoint restores StoneYellowReimu2Inf's complete
726-byte phase update, 75-byte callback, 513-byte option updater and 39-byte
DamageHandle retirement wrapper. Public fresh comparison passes all five
selected units in four providers, including the corrected existing 388-byte
Bullet consumer. New authored exact credit remains pending the shared-header
consumer replay. The source checkpoint is `4b58c913`, already pushed.
The remaining consumer replay is running at reduced priority: exec session
`43587`, process `2673481`. Poll that existing session or inspect the actual
process and `.analysis/gpt61-yellow-reimu/remaining-replay.log`; do not start
another replay while it is live. The new-provider build jobs are terminal.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and use
`scripts/repo-python`. Query only the attested `scripts/ghidra.py` project.
Keep heavy jobs serial and at reduced priority. Use `gpt-6.1-sol:` commits.

## Current work and remaining validation

[Yellow Reimu2 source and ABI evidence](STONE_YELLOW_REIMU2_RECONSTRUCTION.md)
records the native factory/allocation/constructor/vtable chain, all four
complete gameplay bodies and independent relocation bindings. Original
OnStoneAttack closure RTTI establishes `std::function<int(Vector3&)>`,
correcting the former const-reference callback declaration. The center
parameter stays const. The existing 388-byte cancellation body retains all
bytes and relocation roles under the corrected type.

The maintained anonymous-lambda SDK constructor is still 93/native 102 bytes.
A private named control matches the original complete 102-byte constructor
and its EH graph to establish the binding; it adds no exact credit. Preserve
that source/ABI frontier and the controls in `.analysis/gpt61-yellow-reimu/`.

Four changed shared headers select 1,343 existing units in 451 providers.
The corrected Bullet provider and three new providers have already been
freshly built and replayed, so do not rebuild those unchanged inputs. Run
`.analysis/gpt61-yellow-reimu/replay-remaining.py` is the active source-filtered
run for the remaining 1,342 units in 450 providers. After it completes, run
`recheck-frontiers.py` serially at reduced priority for the six recorded
nonexact frontiers, then `check-products.py` against `before/` and
`protected.json`. The corrected Bullet provider's complete runtime comparison
already passes; the other old providers still need the final check. Accept
the four new authored units only after success.
The captured scope is `affected-before.json`; fresh selected results are
`new-replay.log`. Canonical new objects/receipts are `Phase.obj`, `Options.obj`
and `DamageRetire.obj` in `build/gpt61-yellow-reimu/`.

Recent accepted checkpoints remain:

- [BlueReimu2 phase update](STONE_BLUE_REIMU2_PHASE_EXACT.md): 493 bytes,
  147 instructions and 27 relocations; checkpoint `f7709881`.
- [LaserController rectangle cancellation](LASER_RECTANGLE_CANCELLATION_EXACT.md):
  338 bytes and thirteen relocations; checkpoint `f6df6e5d`.
- WeaponStone [creation/lifetime](WEAPON_STONE_CREATION_LIFETIME_EXACT.md),
  [initialization](WEAPON_STONE_INITIALIZATION_EXACT.md),
  [frame update](WEAPON_STONE_FRAME_EXACT.md),
  [mesh update](WEAPON_STONE_PROGRESS_MESH_RECONSTRUCTION.md),
  [configuration](WEAPON_STONE_CONFIGURATION_EXACT.md) and
  [effect initializers](WEAPON_STONE_EFFECT_INITIALIZERS_EXACT.md).

Generate progress from the canonical ledgers with
`scripts/repo-python scripts/report-reconstruction-status.py --summary`.
The [larger backlog](RE_OPEN_BOSS_BACKLOG.md) and
[Bullet draw-group frontier](BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md) retain
other open work. Yellow Reimu2's additional gameplay/lifetime methods and the
other concrete Weapon owners remain open after this bounded protocol.

## Protected products

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256
`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Its embedded title/replay label is 1.00c in the same locked file. Keep
`../game_exe/`, pinned tools, this game's Wine prefix and Ghidra project.
No playable whole build has been linked or runtime-validated.

Keep all manifest object/receipt pairs and active private controls. The current
Infinite and Line frontier pairs remain in `build/gpt61-weapon-concrete/`;
Dialogue, Particle and VM remain in `build/gpt61-weapon-stone-initialize/`;
Draw remains in `build/gpt61-bullet-reset/`. The new scope captures their
baselines before rechecking. Phase/Progress canonical pairs remain in
`build/gpt61-weapon-stone-effect-scopes/`. Claims remains header-only.
