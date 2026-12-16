# Project and engine guide

This page explains how the reconstructed TH20 engine fits together and where
to read each part. Class names are ZUN's own where RTTI or allocation labels
give them ([ORIGINAL_NAMES.md](ORIGINAL_NAMES.md)); the original file each
class came from is in [ORIGINAL_SOURCE_FILES.md](ORIGINAL_SOURCE_FILES.md).
For a subsystem's declarations and protocol enums, use
[SEMANTIC_INDEX.md](SEMANTIC_INDEX.md).

## Build products

| Product | Command | Meaning |
| --- | --- | --- |
| Canonical objects | `scripts/build.py --unit NAME` | One object per comparison unit, built with the unit's recorded compiler profile ([BUILD_MATCHING.md](BUILD_MATCHING.md)). |
| Exact comparison | `scripts/compare-coff-function.py --unit NAME` | Byte and relocation comparison against the locked executable ([ORACLES.md](ORACLES.md)). |
| Playable game | `scripts/build-game.py` | Links every source into `build/game/th20.exe` ([GAME_LINK.md](GAME_LINK.md)); position independent ([POSITION_INDEPENDENCE.md](POSITION_INDEPENDENCE.md)). |
| Replay acceptance | `scripts/capture-replay.py`, `scripts/compare-replay-traces.py` | Per-frame player state of a full replay, compared with the original ([REPLAY_TESTING.md](REPLAY_TESTING.md)). |

## A frame through the engine

`WinMain` ([MainStartup.cpp](../src/MainStartup.cpp)) creates the process
allocator, the function chain (`FuncCtrlInf`, `process_chain`) and the sprite
manager (`SprtCtrlInf`, `current_animation_pool`), registers the graphics
nodes and then pumps Windows messages. Whenever the queue is empty and the
Direct3D device is usable it runs one frame. Three frame pacers exist
(`frame_pacing`: sleep timer, vertical sync, immediate), all in
`Window*.cpp`; each calls `process_chain->update()` and then
`process_chain->draw()` and presents. A lost device is reset in place: the
sprite manager drops and recreates its textures around the reset.

The function chain is the engine's scheduler
([FunctionChainController.cpp](../src/FunctionChainController.cpp)). It
holds two ordered lists of `funcChainInf` nodes, one for calculation and one
for drawing. A node carries a callback, a user pointer and an enabled bit;
`register_update`/`register_draw` insert it by priority. Lower priorities run
first, so the order of a frame is the order of `update_priority`
and `draw_priority` in [SystemProtocol.hpp](../src/SystemProtocol.hpp):
graphics and loading first, then menus, the game controller, replay,
background, screen effects, stones, collision, player, bombs, enemies,
lasers, bullets, items, spell cards, effects, HUD and finally the sprite
renderers. Each callback returns a `chain_action`: continue, run the same
node again, remove it, restart the chain, or stop the frame loop.

Most engine objects are tasks (`TaskInf`): they own an update node and a
draw node, start them disabled, and enable them once their resources have
loaded. Task destructors remove their nodes. Draw priorities double as
render layers: `renderer_group_N` priorities select a sprite-manager
renderer group, so sprites of a given ANM layer are drawn between the tasks
around that priority.

Scenes are a small state machine on `Graphics` (`current_scene`,
`next_scene`; [GraphicsScenes.cpp](../src/GraphicsScenes.cpp)). The graphics
update node applies a requested scene at the start of a frame: it releases
the old scene's task and creates the next one (title, game, ending, a
restart, a replay, quit). Heavy loading runs on `Graphics::sub_thread`
through `start_background_task` while `LoadingInf` draws the loading screen.

## Gameplay, scripts and presentation

`GameInf` ([GameController.hpp](../src/GameController.hpp)) owns a stage.
Its loader ([GameControllerLoading.cpp](../src/GameControllerLoading.cpp))
creates, in order, the player, replay, stage background, HUD, bullet, item
and laser controllers, the pause menu, the score popups, the enemy
controller for the stage's ECL file, bombs and the spell-card controller.
These controllers are reached through a `Context`
([Context.hpp](../src/Context.hpp)); `Session` holds two contexts and the
player records, difficulty, stage and mode of the current run
([Session.hpp](../src/Session.hpp)).

### ECL drives enemies

The enemy controller (`EnemyCtrlInf`) loads ECL files (`SCPT` header, with
`ANIM`/`ECLI` include lists) and spawns `EnemyInf` objects. Each enemy runs
one or more script contexts; `EnemyState::execute_opcode`
([EnemyStateExecuteOpcode.cpp](../src/EnemyStateExecuteOpcode.cpp)) is the
`ecl_opcode` interpreter, and [EclRuntimeTick.cpp](../src/EclRuntimeTick.cpp)
steps the contexts each frame. Script variables (`ecl_variable`) read enemy,
player and session state through `EnemyRead*.cpp`. Bullet patterns are
`BulletCommand` lists executed by the bullet controller
([BulletRunExtendedCommands.cpp](../src/BulletRunExtendedCommands.cpp)); the
eight operand slots follow the script instruction's integer and float
arguments, and each `bullet_command` reads them in its own way.

### ANM drives sprites

An `SprtGroupInf` is a loaded `.anm` file; an `SprtInf` is one running sprite
script. [AnimationUpdate.cpp](../src/AnimationUpdate.cpp) is the `anm_opcode`
interpreter: it moves, scales, colours and interpolates the sprite and
answers interrupts (`interrupt(N)`, `update_descendants`) that other code
sends. The number of an interrupt is local to the script that handles it,
so callers keep it numeric. [AnimationDraw.cpp](../src/AnimationDraw.cpp)
dispatches on `anm_draw_mode` and queues textured quads, strips and meshes;
`SprtCtrlInf` batches them by texture and render state
([AnimationQuadSubmit.cpp](../src/AnimationQuadSubmit.cpp)). Effects such as
ribbons, sparks and pyramids (`Effect*Inf`) are `SprtFuncBaseInf` callbacks
attached to a sprite.

### Stage, player, stones and HUD

The stage background (`BackGroundInf`) runs the `std_opcode` script and draws
3D objects and fog. The player (`PlayerInf`) moves, shoots `ShotInf` shots
and dies or deathbombs through `player_state`; its run-wide values (score,
power, stone gauges) live in `PlayerRecord`. TH20's weapon stones
(`WeaponStoneInf`, `StoneBaseInf` subclasses per colour and character, from
`weapon*.cpp`) add options and attacks driven by stone gauges. Spell cards
are `CardInf`; dialogue is `MsgInf` (`msg_opcode`); the HUD is `FrontInf`;
text goes through `AsciiInf` and the GDI glyph cache (`AflDIB`).

## Replay is part of the simulation

Gameplay randomness comes from the game's own generators
([GameRandom.hpp](../src/GameRandom.hpp)), seeded at startup and reset by
the session, so a replay only stores input. `ReplayInf` records or plays
the per-frame button word (`input_button`) into the player's input state;
replay files carry a `t20r` header, per-stage headers and a `USER` block
([ReplayRecords.hpp](../src/ReplayRecords.hpp)). The acceptance test in
[REPLAY_TESTING.md](REPLAY_TESTING.md) compares the per-frame player state
of the rebuilt game with the original for a full Lunatic run.
`progress_random` also animates menus and is not part of that comparison.

## Files and resources

Game data comes from the `THA1` archive
([ArchiveOwner.cpp](../src/ArchiveOwner.cpp), the original `pack/_ArcMngr.cpp`),
decrypted and LZSS-decoded on load. The save file has a `TH02` header and
`CR` profile and `ST` metadata records
([ProgressRecords.hpp](../src/ProgressRecords.hpp)). Sound effects and
streamed music are `SoundInf`, `CSoundManager` and `CStreamingSound`
(`zwave.cpp`); input is `InputInf` (keyboard, DirectInput and XInput pads,
bound through `InputBindingSlots`).

## Follow a question

| Question | Start here |
| --- | --- |
| What does this field or value mean? | [SEMANTIC_INDEX.md](SEMANTIC_INDEX.md), then the row in [semantic-name-proposals/](semantic-name-proposals) |
| Which original file did this function come from? | [ORIGINAL_SOURCE_FILES.md](ORIGINAL_SOURCE_FILES.md) |
| Is this function exact, and with which profile? | `config/match-units.toml`, `config/matches.csv` |
| How was a hard function matched? | [EVIDENCE_INDEX.md](EVIDENCE_INDEX.md) and the notes in [evidence/](evidence) |
| Which compiler idioms reproduce the original code? | [BUILD_MATCHING.md](BUILD_MATCHING.md), [KNOWLEDGE_BASE.md](KNOWLEDGE_BASE.md) |
| What is the current work? | [RE_HANDOFF.md](RE_HANDOFF.md) |

## Glossary

| Term | Meaning |
| --- | --- |
| ANM | Sprite script format (`.anm`), run by `SprtInf`. |
| ECL | Enemy script format, run by `EnemyInf` script contexts. |
| STD | Stage background script, run by `BackGroundInf`. |
| MSG | Dialogue script, run by `MsgInf`. |
| Function chain | The ordered update and draw callback lists of `FuncCtrlInf`. |
| Task | A `TaskInf` object with its own update and draw nodes. |
| Renderer group | A sprite-manager layer selected by a draw-priority callback. |
| Context | The set of controller pointers one gameplay view uses. |
| Weapon stone | TH20's stone system: per-colour gauges, options and attacks. |
| Canonical unit | A function's comparison record in `config/match-units.toml`. |
