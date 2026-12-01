# TH20 reconstruction handoff

The workspace is ready for another agent. The latest native checkpoint is
`b9d568d4` (`gpt-6.1-sol:`). All native jobs started in this session are
terminal. Subsequent handoff cleanup changes documentation and disposable
outputs only; its native replay scope is zero.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status, and use
`scripts/repo-python`. Query Ghidra only through `scripts/ghidra.py`; do not
use REA or another game's database/prefix. Keep heavy work serial and at
reduced priority. Continue using the session's requested commit prefix.

## Current accepted work

[WeaponStone creation and destruction](WEAPON_STONE_CREATION_LIFETIME_EXACT.md)
now match the complete 82/274-byte bodies. Six units compare 597 bytes,
including owned alignment and the complete allocation EH code. The cleanup
has eighteen code bytes plus five owned INT3 bytes; its 29-byte handler and
44-byte metadata are independently matched. The two omitted EH entries are
now inventoried as compiler code. Creation/destruction add authored coverage;
the generic allocation origin remains pending.

[Initialization](WEAPON_STONE_INITIALIZATION_EXACT.md),
[frame update](WEAPON_STONE_FRAME_EXACT.md),
[mesh update](WEAPON_STONE_PROGRESS_MESH_RECONSTRUCTION.md),
[configuration](WEAPON_STONE_CONFIGURATION_EXACT.md),
[effect initializers](WEAPON_STONE_EFFECT_INITIALIZERS_EXACT.md) and
[activation/reset](WEAPON_STONE_ACTIVATION_FRONTIER.md) retain their complete
exact units. Simple getters, setters and compiler/library folds receive no
duplicate authored credit. Generate live progress from the canonical ledgers:

```sh
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

Current lifetime evidence is `.analysis/gpt61-weapon-stone-lifetime/`:
`native.asm`, `allocation-eh.asm`, `canonical-proof.log`, `replay.log`,
`owned-replay.log` and `products-check.log`. Its canonical pairs are
`Creation.obj` and `Lifetime.obj` in `build/gpt61-weapon-stone-lifetime/`.
The last native validation used two fresh providers and six passing units;
final extent clarification reused those receipts. No old provider was rebuilt.

## Next reconstruction work

The adjacent 217-byte entry at 0x005330A0 and 198-byte entry at 0x005331E0
remain unclassified. Review actual callers, arguments and receiver fields
before assigning an owner or protocol. The sixteen concrete Weapon factory
interfaces have independently established identities, but their allocation
owners, constructors and gameplay bodies are still source-missing. Follow one
actual diagnostic/type/allocation chain before declaring a derived layout.

The [Bullet draw-group frontier](BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md)
retains its 283-byte baseline against native 273. Five complete object/receipt
pairs and 21 baseline headers remain under `.analysis/gpt61-bullet-draw-group/`
and `build/gpt61-bullet-draw-group/`; do not repeat the rejected argument-staging
forms. Generic list reset/prepend still have known ModRM differences. The
[Ascii SDK copy chain](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md), large dispatchers
and other remaining owners are listed in [the backlog](RE_OPEN_BOSS_BACKLOG.md).
Private source/ABI contexts for these open questions are retained.

## Protected products and cleanup boundary

Keep the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256
`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Its embedded title/replay label is 1.00c in the same locked file. Preserve
`../game_exe/`, pinned tools, this game's Wine prefix and Ghidra project.
No playable whole build has been linked or runtime-validated.

All manifest object/receipt pairs are retained. The current Dialogue,
Infinite, Line, Particle and VM frontier pairs are in
`build/gpt61-weapon-stone-initialize/`; Draw remains in
`build/gpt61-bullet-reset/`. Phase/Progress canonical pairs remain in
`build/gpt61-weapon-stone-effect-scopes/`. Other canonical paths are unchanged.

Cleanup removed superseded closed-probe objects/receipts and completed
`before/build`, `reset-before/build` and `storage-before/build` copies. It
kept native exports, useful findings, source drafts and open compiler/ABI
contexts. Historical receipt files were not edited. Use canonical units and
current receipts to reproduce accepted work; old deleted provider preimages
are not required inputs. Claims remains header-only.
