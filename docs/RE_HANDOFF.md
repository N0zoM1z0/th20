# TH20 reconstruction handoff

Next: integrate the Player loader and lifetime. The private `PlayerInf`
initializer (`0x004F9520`), factory, constructor and destructor match,
including the filename unwind and global RTTI. See
`.analysis/gpt62-player-load/next-owner.md` for the alias migration.
Practice, dialogue, pause and replay result probes also match and remain
private under `.analysis/gpt62-dialogue-finish/` and `.analysis/gpt62-replay-result/`.

The replay frame callbacks at `0x00507B70` and `0x00507F80` and their
result-menu transition also match in private providers. See
`.analysis/gpt62-replay-read/next-owner.md` for the open lifetime and virtual
enable entry at `0x00508F70`. The [PlayerShot initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
still lacks independent evidence for two data bindings.

## Latest verified checkpoints

- [StoneMenu initializer and lifetime](STONE_MENU_INITIALIZATION.md): eight new
  exact units. All 222 existing comparisons passed across 49 affected objects.
  The catalog, palettes, draw data, RTTI and unwind matched separately.
- `7d186364`: [Dialogue stage conclusion](DIALOGUE_STAGE_CONCLUSION.md): 11 new exact units
  from two fresh providers. All 861 scoped comparisons passed across 180
  existing providers; the progress unwind matched separately.
- [Title player records and achievements](TITLE_RECORDS_AND_ACHIEVEMENTS.md): the
  three state machines and three helpers are exact. All 471 affected comparisons
  passed across 97 objects; the three switch tables and both keyboard sequences match.

- `519552e7`: [Replay reader and initializer](REPLAY_RECORD_READ.md): 17 new exact units.
  All 1,161 scoped comparisons passed across three new providers and 222
  affected objects. The reader and allocation unwind matched separately.

- `11d1fe6f`: [Title replay browser and scanner](TITLE_REPLAY_LIST.md) are exact. Eight affected
  providers passed 68 comparisons; the six-entry table and scan unwind also match.
- `3c39ba6e`: [Replay record writer](REPLAY_RECORD_WRITE.md) and its recording-buffer helpers
  are exact. The two new providers and actual consumers of both changed headers
  passed 82 comparisons across 15 objects. Writer and allocation unwind also matched.
- `cf8a612a`: [Title replay-save update](TITLE_REPLAY_SAVE.md) and replay summary capture
  are exact. Both providers passed all three comparisons, including the
  replay-file header constructor; the switch table and CRT/STL bridges matched.
- `aecd25a3`: [EffectScreenSwitchInf](EFFECT_SCREEN_SWITCH.md) draw, update, event table,
  allocation and lifetime are exact. One new provider passed eight comparisons;
  the private-base RTTI and unwind contributions match independently.
- `1f80298d`: [EffectPyramidInf](EFFECT_PYRAMID_DRAW.md) draw, update, initializer, and
  interrupt dispatcher are exact. The 668 affected providers passed all 2,277
  comparisons; the array EH, derived RTTI, vtable, and deletion paths also
  match. The allocation instantiation still lacks its native `/sdl` preclear.
- `8678fade`: [Ending scene initialization](ENDING_SCENE_LIFETIME.md#scene-initialization),
  Session selection and the progress query match. The scoped replay covers the
  new provider and the actual header consumers.
- `58e9a032`: The [Ending lifetimes and outer frame](ENDING_SCENE_LIFETIME.md) are exact.
  Ending, its dispatcher and their Graphics caller passed 36 comparisons
  across three providers, with separate RTTI, EH and resource-data checks.
- `5e64bccb`: The [Ending dispatcher](ENDING_MESSAGE_DISPATCH.md) and related worker,
  resource and text callbacks are exact. One new provider passed 17 complete
  comparisons; both tables, EH and message path data matched.
- `3586e5b8`: The [Enemy State tick and life phase](ENEMY_STATE_TICK.md) are exact,
  including the facing table and the folded Health threshold setter. The
  affected header closure and new provider passed 325 comparisons from 77
  objects.
- `dc66c5fe`: The [HitCtrl damage query](HIT_CTRL_DAMAGE_QUERY.md) and both PlayerShot
  callbacks are exact. All three units replay from one new provider; the owned
  table and EH match separately. No caller was rebuilt.
- `2f5dfa28`: The [Enemy damage frame](ENEMY_DAMAGE_FRAME_FRONTIER.md) is exact over all
  4,673 bytes; the timed phase helper and related Card, HUD and feedback leaves
  also match. The typed callback fields changed the include closure, so this checkpoint replayed only
  the affected 256 object profiles (1,172 comparisons), including the ECL
  dispatcher and its separately verified tables and unwind data.
- `92c28241`: [StageClear](DIALOGUE_EXECUTE_FRAME_FRONTIER.md#opcode-21-stageclear)
  factory, update, draw, lifetime and helpers are exact. The two changed
  providers passed 40 comparisons; the owned EH, RTTI, labels and scene slot
  were checked separately. The conclusion checkpoint links its GameController call.
- `92e2ce49`, `958602ea`: [Item frame update](ITEM_INF_UPDATE_MAIN_RECONSTRUCTION.md)
  and [all four reward helpers](ITEM_REWARD_HELPERS_RECONSTRUCTION.md) are
  exact. The update covers 4,820 bytes including the reward table, with
  separately verified iterator EH and float constants.
- `2aa3ce8f`, `46c4d43a`: [Enemy ECL readers](ENEMY_ECL_VARIABLE_READ_FRONTIER.md).
  `read_float` is exact over 5,612 bytes. `read_integer` has two exact helpers;
  its root remains five bytes short because of the unreachable exit after
  operand `-9892`.
- `928df10b`: the [Dialogue VM](DIALOGUE_EXECUTE_FRAME_FRONTIER.md) has
  maintained source and 27 exact text tasks, completions and helper bodies.
  The root lacks the five-byte unreachable exit after case 18. A private
  second `break` reproduces it, but was not accepted as maintained source.
- Major exact roots also include [Enemy ECL](ENEMY_41967_DISPATCH_STRICT_EXACT.md),
  [Bullet extended commands](BULLET_12140_STRICT_EXACT.md), [Animation update](ANIMATION_UPDATE_VM_RECONSTRUCTION.md),
  [Animation draw](ANIMATION_DRAW_BOSS_5993_COMPILER_CONTEXT.md), [Pause menu](PAUSE_MENU_RECONSTRUCTION.md),
  and Stone menu [update](STONE_MENU_UPDATE_FRONTIER.md) and [draw](STONE_MENU_DRAW_RECONSTRUCTION.md).

The [open backlog](RE_OPEN_BOSS_BACKLOG.md) and [evidence index](EVIDENCE_INDEX.md)
cover other owners and older checkpoints. The previous long handoff remains in
Git at `92c28241:docs/RE_HANDOFF.md`; its historical status statements are not
current. Derive progress from `config/matches.csv` and the canonical ledgers,
not narrative counts. There is no playable whole-game build.

## Resume safely

Review [AGENTS.md](../AGENTS.md), then inspect the full Git status and run the
reconstruction preflight before editing source or credit:

```sh
git status --short --branch --untracked-files=all
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
```

Use only the locked Japanese v1.00a Steamless executable at
`resources/th20.exe`; its embedded 1.00c label is documented in
[target provenance](TARGET_PROVENANCE.md). Use attested `scripts/ghidra.py`,
not the reference checkout as an oracle. Preserve `../game_exe/`, the Ghidra
project and this game's Wine and Java state. See [shared tools](SHARED_TOOLS.md).

Use natural C++, keep `config/claims.csv` header-only, and choose one owner or
protocol at a time. Run MSVC and headless Ghidra serially at `nice -n 15`.
Replay only changed providers and receipt-confirmed header consumers. Compare
complete extents and independently bind every relocation; verify owned EH and
data separately. For the next checkpoint, regenerate `resources/progress.svg`
with `scripts/repo-python scripts/final-check.py` when ledger inputs change.
See [build and matching](BUILD_MATCHING.md) for commands and scope rules.

## Local products

Canonical object paths are in `config/match-units.toml`. Keep their receipts,
active private probes and native traces. This workspace already lacked 82
older manifest object/receipt pairs before handoff cleanup. The latest Enemy,
HitCtrl, Item, Dialogue and StageClear products are present. If a missing
provider is needed, rebuild that provider with its manifest profile.
Do not cold-replay the whole graph just to repopulate the cache.
