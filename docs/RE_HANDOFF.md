# TH20 reconstruction handoff

The complete YellowReimu2 option/phase protocol is now accepted: four authored
units match 1,353 bytes. Its affected-only validation passes 1,347 units in
454 fresh providers, plus six nonexact frontier rebuilds with unchanged
complete candidates and runtime contributions. All native jobs are terminal.
The source checkpoint is `4b58c913`; the final acceptance checkpoint follows
this handoff update. Continue using `gpt-6.1-sol:` commits.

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

Four changed shared headers selected 1,343 existing units in 451 providers.
The corrected Bullet provider and three new providers passed five units
first; their unchanged inputs were reused during the remaining
1,342-unit/450-provider replay. All 451 old providers retain complete runtime
bytes and relocation roles after the reviewed callback symbol correction;
the target and 480 unaffected canonical files retain their hashes. Reuse this
passing evidence for unchanged inputs.

Evidence is `.analysis/gpt61-yellow-reimu/`: `new-replay.log`,
`remaining-replay.log`, `frontier-recheck.log`, `products-check.log` and the
private native/interface/callback proofs. Canonical objects/receipts are
`Phase.obj`, `Options.obj` and `DamageRetire.obj` in
`build/gpt61-yellow-reimu/`. The fresh six frontier pairs are in the same
build directory.

Next, test the documented private attribute-availability control for the
93/native-102 SDK producer. This is a local compiler-profile question; only
the Phase provider and its two exact gameplay units need replay if its
recipe changes. Do not repeat the completed shared-header closure. The
constructor remains source-present/NONEXACT until a maintained reproducible
unit and complete canonical comparison establish otherwise.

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

Keep all manifest object/receipt pairs and active private controls. The six
current Dialogue, Draw, Infinite, Line, Particle and VM frontier pairs are in
`build/gpt61-yellow-reimu/`. Their previous pairs and the affected canonical
preimages are captured under `.analysis/gpt61-yellow-reimu/before/` for the
completed runtime comparison. Phase/Progress canonical pairs remain in
`build/gpt61-weapon-stone-effect-scopes/`. Claims remains header-only.
