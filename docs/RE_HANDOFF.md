# TH20 reconstruction handoff

Both Yellow second-variant owners now have exact 726/513-byte phase/option
updates and 279/332-byte main/passive updates. Their shared callbacks retain
one physical owner each (75 and 84 bytes). Marisa2 checkpoints `73d390ef`
and `108b71a1` pass 8/8 and 3/3 scoped units. Reimu2 frame acceptance adds
611 bytes; its shared-body extraction passes 5/5 units in two fresh providers
and preserves the complete Marisa2 runtime. The target and 1,392 unaffected
canonical files retain their hashes. All native jobs are terminal.
Continue using `gpt-6.1-sol:` commits.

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

The anonymous-lambda SDK producer now matches under the Phase-only
`config/msvc-out-of-line-utility.hpp` compatibility input. Three canonical
constructor/EH units compare 139 code bytes plus five owned INT3 bytes, with
the complete 44-byte metadata graph independently matched. One fresh Phase
provider preserves its two game units and passes all five canonical units.
Library/compiler support adds no authored credit. Other providers reuse the
completed shared-header evidence.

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

Forwarding validation is `forwarding-canonical-proof.log`,
`forwarding-profile-build.log`, `forwarding-replay.log` and
`forwarding-products-check.log`. The compatibility input was captured by
one canonical provider at that checkpoint; Marisa2 Phase now also uses it. The constructor's six virtual contributions
and 44-byte metadata also match in the independent full-object proof.

[Yellow Marisa2 evidence](STONE_YELLOW_MARISA2_RECONSTRUCTION.md) records the
factory/allocation/constructor/vtable owner chain, independent native RTTI and
complete producer/EH comparisons. Evidence is `.analysis/gpt61-yellow-marisa/`:
`replay.log`, `canonical-proof.log` and `products-check.log`. New canonical
pairs are `build/gpt61-yellow-marisa/Phase.obj` and `Options.obj`. The 75-byte
callback, 41-byte dispatcher and constructor EH graph share existing physical
owners and receive no duplicate credit.

The current replay scope is six existing Reimu2 units in two providers plus
two new Marisa2 units in two providers. The unchanged shared ABI headers and
six nonexact frontiers reuse their completed evidence. The new shared body
headers are captured by those four providers only. Do not repeat the previous
large shared-header closure for unchanged inputs.

The current frame validation is `reimu-frame-replay.log`,
`reimu-frame-canonical-proof.log`, `refactored-marisa-frame-proof.log` and
`reimu-frame-products-check.log`. Canonical Frame pairs are in
`build/gpt61-yellow-reimu/` and `build/gpt61-yellow-marisa/`. One shared
`YellowStoneSecondFrame.hpp` preserves the concrete owners and closure types.
The passive callback at `0x00535CA0` sets Weapon+0x35 after firing; it is a
distinct 84-byte body, separately owned from the 75-byte phase/main callback.
The shared frame header selects these two providers only; Phase/Options,
shared ABI headers and frontier candidates reuse unchanged evidence.

Next, trace the 671-byte Marisa option-motion callback at `0x00537EC0` through
its initializer and actual PlayerOption receiver. Its +0xD4 field has Angle
consumers, whereas the current public storage calls it Identifier32. Preserve
a private ABI/source hypothesis before any shared-header change, and derive
the real affected closure before replay. Other concrete Weapon methods remain
open; the reset/lifetime methods are independently bounded alternatives.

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

Keep all manifest object/receipt pairs and active private controls. The new
Marisa2 canonical pairs are in `build/gpt61-yellow-marisa/`; its captured
Reimu2 preimages remain useful until the shared-body checkpoint is closed. The six
current Dialogue, Draw, Infinite, Line, Particle and VM frontier pairs are in
`build/gpt61-yellow-reimu/`. The completed provider preimages and superseded frontier pairs were removed
after checking retained hashes. The old callback ABI pair remains under
`.analysis/gpt61-yellow-reimu/before/`; `profile-before/` retains the useful
93-byte producer baseline. Native evidence and the independent controls remain. Phase/Progress canonical pairs remain in
`build/gpt61-weapon-stone-effect-scopes/`. Claims remains header-only.
