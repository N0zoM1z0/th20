# Semantic index

Choose a subsystem to reach its declaration and main sources. Class names
follow ZUN's originals where RTTI or allocation labels give them
([ORIGINAL_NAMES.md](ORIGINAL_NAMES.md)); build ownership of each function is
in `config/match-units.toml` and [SOURCE_MAP.md](SOURCE_MAP.md). Accepted
naming batches and their evidence are in
[SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md); the name proposals with a cited
producer or consumer per row are in
[semantic-name-proposals/](semantic-name-proposals/).

## Subsystems

| Subsystem | Declarations | Main sources | Notes |
| --- | --- | --- | --- |
| Sprites (ANM) | [Animation.hpp](../src/Animation.hpp): `SprtInf`, `AnimationBase`, `AnimationFlags`; [AnimationFile.hpp](../src/AnimationFile.hpp): `SprtGroupInf`, `SprtDataInf` | [AnimationUpdate.cpp](../src/AnimationUpdate.cpp) (script interpreter), [AnimationParameters.cpp](../src/AnimationParameters.cpp) | Flag bytes have whole-word and bit views: `state_flags`/`state_bits`, `render_bits`, `script_bits`, `orientation_bits`, `placement_bits`, `lifetime_bits`. |
| Sprite manager and drawing | [SprtCtrlInf.hpp](../src/SprtCtrlInf.hpp): `SprtCtrlInf`, `RendererGroup` | [AnimationDraw.cpp](../src/AnimationDraw.cpp) (draw-mode dispatch), [AnimationQuadSubmit.cpp](../src/AnimationQuadSubmit.cpp), `AnimationDrawMode*.cpp`, `AnimationShape*.cpp` | Render-state caches (`blend_mode_cache`, `filter_mode_cache`, `address_u/v_cache`, `texture_id`) are invalidated by the `invalidate_*` methods; quads stage in `textured_vertices` until `flush_draws`. |
| Effects | [ParticleGridGroup.hpp](../src/ParticleGridGroup.hpp), [RibbonPolygonGroup.hpp](../src/RibbonPolygonGroup.hpp), [RibbonTrailGroup.hpp](../src/RibbonTrailGroup.hpp), [PolygonMotionGroup.hpp](../src/PolygonMotionGroup.hpp), [ScreenInf.hpp](../src/ScreenInf.hpp) | `AnimationRibbon*.cpp`, `AnimationPolygon*.cpp`, `Screen*.cpp`, `Effect*.cpp` | Group allocation labels (`line_spark_allocator_label`, ...) name the original effect classes. |
| Graphics and window | [Graphics.hpp](../src/Graphics.hpp), [Viewport.hpp](../src/Viewport.hpp), [WindowState.hpp](../src/WindowState.hpp), [FPSInf.hpp](../src/FPSInf.hpp) | [GraphicsPasses.cpp](../src/GraphicsPasses.cpp), [GraphicsScenes.cpp](../src/GraphicsScenes.cpp), `WindowFrame*.cpp` | Viewports are `ViewportState` records; `select_screen_viewport`, `set_clip` and `select_camera_viewport` switch them. |
| Text | [TextTypes.hpp](../src/TextTypes.hpp), [AflDIB.hpp](../src/AflDIB.hpp), [GlyphTextCore.hpp](../src/GlyphTextCore.hpp), [GlyphTaskQueue.hpp](../src/GlyphTaskQueue.hpp) | [GlyphTextCore.cpp](../src/GlyphTextCore.cpp), [GlyphMaskComposite.cpp](../src/GlyphMaskComposite.cpp), `AsciiText*.cpp` | GDI renders into an `AflDIB` canvas; upload jobs run on the glyph task queue. |
| Enemies and ECL | [EnemyState.hpp](../src/EnemyState.hpp), [EnemyController.hpp](../src/EnemyController.hpp): `EnemyCtrlInf`, [EclRuntime.hpp](../src/EclRuntime.hpp) | [EnemyStateExecuteOpcode.cpp](../src/EnemyStateExecuteOpcode.cpp) (ECL opcodes), [EclRuntimeTick.cpp](../src/EclRuntimeTick.cpp), `EnemyRead*.cpp` (variable reads) | `EnemyStateFlags` bit views name the script-controlled behaviour bits (`hurtbox_disabled`, `rectangular_hitbox`, ...). |
| Bullets and lasers | [Bullet.hpp](../src/Bullet.hpp), [BulletValues.hpp](../src/BulletValues.hpp), [LaserParameters.hpp](../src/LaserParameters.hpp): `LaserDataInf`, [LaserCurveInf.hpp](../src/LaserCurveInf.hpp) | [BulletEmitter.cpp](../src/BulletEmitter.cpp), [BulletRunExtendedCommands.cpp](../src/BulletRunExtendedCommands.cpp), `Laser*.cpp` | Extended commands carry type-dependent operands (`speed`, `angle`, `duration_or_count`, ...). |
| Player, options and stones | [Player.hpp](../src/Player.hpp): `PlayerInf`, [PlayerRecord.hpp](../src/PlayerRecord.hpp), [PlayerStorage.hpp](../src/PlayerStorage.hpp), [ShotData.hpp](../src/ShotData.hpp), [Weapon.hpp](../src/Weapon.hpp): `StoneBaseInf` | [PlayerStateFrame.cpp](../src/PlayerStateFrame.cpp), `PlayerShot*.cpp`, `Stone*.cpp` | The `.sht` header (`PlayerShotData`) holds speeds, per-stone damage caps, option scripts and option offsets. |
| HUD, cards and dialogue | [HudGauge.hpp](../src/HudGauge.hpp): `FrontInf`, [Card.hpp](../src/Card.hpp): `CardInf`, [DialogueText.hpp](../src/DialogueText.hpp): `MsgInf` | [FrontFrame.cpp](../src/FrontFrame.cpp), [CardStartSpell.cpp](../src/CardStartSpell.cpp), [CardTick.cpp](../src/CardTick.cpp), [DialogueExecuteFrame.cpp](../src/DialogueExecuteFrame.cpp) | `CardFlags` bits: `info_at_bottom`, `keep_stage_background`. |
| Stage background | [StageResource.hpp](../src/StageResource.hpp): `BackGroundInf`, [StageDefinition.hpp](../src/StageDefinition.hpp) | [StageResourceScript.cpp](../src/StageResourceScript.cpp), [StageResourceObjectDraw.cpp](../src/StageResourceObjectDraw.cpp) | Stage definitions list each stage's files and spell backgrounds. |
| Game flow, session and replays | [GameController.hpp](../src/GameController.hpp): `GameInf`, [Session.hpp](../src/Session.hpp), [ReplayRecords.hpp](../src/ReplayRecords.hpp): `ReplayInf` | `GameController*.cpp`, `Replay*.cpp`, [TitleInf.cpp](../src/TitleInf.cpp) | Replay stage headers store the spell card capture times (`spell_times`). |
| Sound, input and files | [SoundInf.hpp](../src/SoundInf.hpp), [InputInf.hpp](../src/InputInf.hpp), [PbgFile.hpp](../src/PbgFile.hpp), [GameResourceIo.hpp](../src/GameResourceIo.hpp) | `Sound*.cpp`, `Input*.cpp`, `Archive*.cpp` | `resource_path` builds every resource path in one shared buffer. |
| Constants and randomness | [FloatConstants.hpp](../src/FloatConstants.hpp), [GameRandom.hpp](../src/GameRandom.hpp), [PlayfieldExtents.hpp](../src/PlayfieldExtents.hpp) | [FloatConstants.cpp](../src/FloatConstants.cpp) | `th20::constants` holds the float/double values the original loads from `.rdata`; the compiler would fold a literal into the expression. |

## Representation that stays as it is

A few places keep a cast or a byte-offset expression because it is the
original's representation or the only form this compiler emits identically:

- `GlyphTaskListAccess::push_back` is the original STL's
  `list::push_back(T&&)`; this compiler's STL inlines `std::move`.
- `CARD_SCRIPT_ENTRY` in [CardStartSpell.cpp](../src/CardStartSpell.cpp) reads
  the spell background table with byte offsets, as the original does.
- Integer copies of float members keep their width with
  `reinterpret_cast<std::uint32_t&>` (viewport origin).
- Serialized formats (ECL, ANM, replay, archive) are read through their
  record structs or byte streams.

Link-time aliases left in `build/game/bindings.json` are the original
linker's identical-code folding (lambda helpers, `std::forward`, equal
getters and the folded draw preparation functions) and compiler literals that
share an address with a named constant.

## Symbol lookup

Search a target address through `src`, `config` and `docs`:

    rg -n "0x004455C0|flush_draws" src config docs
