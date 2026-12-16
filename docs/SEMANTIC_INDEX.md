# Semantic index

Choose a subsystem to reach its declaration and main sources. Class names
follow ZUN's originals where RTTI or allocation labels give them
([ORIGINAL_NAMES.md](ORIGINAL_NAMES.md)); build ownership of each function is
in `config/match-units.toml` and [SOURCE_MAP.md](SOURCE_MAP.md). Accepted
naming batches and their evidence are in
[SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md); the name proposals with a cited
producer or consumer per row are in
[semantic-name-proposals/](semantic-name-proposals).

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
| Constants and randomness | [FloatConstants.hpp](../src/FloatConstants.hpp), [GameRandom.hpp](../src/GameRandom.hpp), [PlayfieldExtents.hpp](../src/PlayfieldExtents.hpp), [FourCC.hpp](../src/FourCC.hpp) | [FloatConstants.cpp](../src/FloatConstants.cpp) | `th20::constants` holds the float/double values the original loads from `.rdata`; the compiler would fold a literal into the expression. A constant is named for its meaning when all its uses share one (`playfield_width`, `screen_height`, `unset_value` for the -999 marker) and for its value otherwise (`two`, `sixteen`). File tags are `four_cc` constants (`archive_magic`, `replay_file_magic`). |

## Protocol domains

The protocol headers name 1,572 values in 120 domains, one
namespace each: [EclProtocol.hpp](../src/EclProtocol.hpp),
[AnimationProtocol.hpp](../src/AnimationProtocol.hpp),
[StageScriptProtocol.hpp](../src/StageScriptProtocol.hpp),
[GameplayProtocol.hpp](../src/GameplayProtocol.hpp),
[TextProtocol.hpp](../src/TextProtocol.hpp),
[SystemProtocol.hpp](../src/SystemProtocol.hpp) and
[MenuProtocol.hpp](../src/MenuProtocol.hpp). They cover script opcodes and
variables, render modes, service ids, game flow, and the states and
selectors of menus, sprites, items, shots, lasers and stones. Every table
row cites the handler it was named from.

Three lists in [semantic-name-proposals/](semantic-name-proposals) say where
the names are used, and `scripts/semantic/apply_protocols.py --check` keeps
the sources in step with them:
- `dispatchers*.tsv`: the switches over a domain. In the function around a
  switch on a plain variable, the values written to and compared with it
  are named too, as are `set_X(N)`/`change_X(N)` calls.
- `setters*.tsv`: setter calls from other classes (`session.set_mode`,
  `change_substate`) and value targets (`item->state =`, `.animation_mode =`
  everywhere) outside the dispatchers.
- `keep-*.tsv`: 7 switches whose labels are indices or random picks and
  stay numeric, with the reason.

Flag words have the same treatment: 246 bits in 43 flag domains
(`flags-*.tsv`), among them the sprite state word (`anm_state_flag`), the
enemy state, script and extra words, bullet, laser, player and shot flags,
the bullet command activity bits (`bullet_command_flag`, one bit per
opcode), game, spell-card, session, HUD and ending flags, the input buttons
(`input_button`, with `confirm`, `cancel` and `system_buttons`), and the ANM
instruction's variable-operand bits (`anm_variable_operand::first`). Each
name gives a mask and a `_bit` position; `flag-targets-*.tsv` lists the flag
words whose masks use them. Function-chain priorities (`update_priority`,
`draw_priority`) and ANM file slots (`anm_file_slot`) are value domains.

Function-chain callbacks, and the task methods whose result they return,
return `chain_action` values (`continue_chain`, `break_chain` while paused,
`restart_chain` to run the update list again for replay fast-forward,
`shutdown` when a screen effect ends).

### Values that stay numeric

These are numbers in the original's own namespace, not members of a closed
domain:

- ANM interrupt numbers (`interrupt(N)`, `update_descendants(handle, N)` and
  the wrappers `send_event_2/3`, `pause_menu_event3`, `pause_child_event5/6`,
  `interrupt_handle_label2/3`, `interrupt_sprite_label2..5`,
  `interrupt_from_label7`, `interrupt_plus_7`). The script that receives an
  interrupt decides what it means, and the same number means different
  things in different `.anm` files; the wrapper names keep the number
  because the original has one wrapper per number.
- Renderer groups and ANM layers (`renderer_group_N` priorities,
  `draw_renderer_group_N`, `select_renderer_group(N)`, `set_layer(N)`). A
  group is a layer index chosen by the sprite scripts; groups whose use is
  known have names (`ascii_layer2`, `stage_clear`).
- Script and sprite numbers inside an ANM file (`bind_animation(&sprite,
  parameters.color + 0x3A)`), bullet sprite types (`bullet_type`) and the
  type ranges that choose a cancel spark (`bullet_type <= 0x11 || == 0x22 ||
  == 0x26` in the laser cancel functions). The ranges follow the order of
  sprites in `bullet.anm`; naming them would need that file's sprite table.
- Booleans stored as integers (`loop_mode`, `active_state`), counters,
  fields only ever cleared, and values whose meaning the sources do not
  settle (`BulletDrops` modes 2 and 3, laser `state = 3` from
  `cancel_self`). Values no code sets say so in their evidence column
  (`scene::never_requested_scene`, `player_state::clearing_lasers`).

| Domain | Values | Header | Table | Used in |
| --- | ---: | --- | --- | --- |
| `achievement_challenge` | 2 | System | [protocol-flow-fields.tsv](semantic-name-proposals/protocol-flow-fields.tsv) | GameControllerConclusion.cpp, GameDataDefinitions.cpp, PauseInfUpdate.cpp and 2 more |
| `achievements_state` | 4 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | TitleAchievements.cpp, TitleInf.cpp |
| `anm_auto_rotate` | 6 | Animation | [protocol-anm-modes.tsv](semantic-name-proposals/protocol-anm-modes.tsv) | BulletDrawGroup.cpp, EnemyStateFrame.cpp, PlayerShotFrame.cpp and 1 more |
| `anm_blend_mode` | 10 | Animation | [protocol-anm.tsv](semantic-name-proposals/protocol-anm.tsv) | AnimationQuadTextureStates.cpp, BulletCommandAnimationHelpers.cpp, RenderMeshLifecycle.cpp |
| `anm_color_mode` | 5 | Animation | [protocol-anm-modes.tsv](semantic-name-proposals/protocol-anm-modes.tsv) | AnimationColorConfig.cpp, AnimationDrawBillboardFog.cpp, AnimationDrawRotatedQuadFog.cpp and 5 more |
| `anm_draw_mode` | 49 | Animation | [protocol-anm.tsv](semantic-name-proposals/protocol-anm.tsv) | AnimationCornerProjectionDispatch.cpp, AnimationDraw.cpp, AnimationDrawBillboardFog.cpp and 10 more |
| `anm_file_slot` | 24 | Animation | [protocol-anm-file-slots.tsv](semantic-name-proposals/protocol-anm-file-slots.tsv) | LaserControllerCreation.cpp |
| `anm_filter_mode` | 2 | Animation | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | AsciiGlyphRender.cpp, GraphicsPasses.cpp |
| `anm_horizontal_anchor` | 3 | Animation | [protocol-anm-modes.tsv](semantic-name-proposals/protocol-anm-modes.tsv) | AnimationRotatedQuadSetup.cpp, AnimationShapeLineStrip.cpp, AnimationShapeRect.cpp and 6 more |
| `anm_opcode` | 163 | Animation | [protocol-anm.tsv](semantic-name-proposals/protocol-anm.tsv) | AnimationUpdate.cpp |
| `anm_retirement_state` | 3 | Animation | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | Animation.cpp, AnimationBinding.cpp, AnimationDraw.cpp and 6 more |
| `anm_rotation_order` | 6 | Animation | [protocol-anm-modes.tsv](semantic-name-proposals/protocol-anm-modes.tsv) | AnimationDrawWorldMatrixQuad.cpp |
| `anm_scale_mode` | 7 | Animation | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | AnimationCornerProjection.cpp, AnimationCornerRotated.cpp, AnimationDraw.cpp and 8 more |
| `anm_texture_address_mode` | 3 | Animation | [protocol-anm-modes.tsv](semantic-name-proposals/protocol-anm-modes.tsv) | AnimationQuadTextureStates.cpp |
| `anm_texture_combine_mode` | 4 | Animation | [protocol-anm.tsv](semantic-name-proposals/protocol-anm.tsv) | AnimationDrawMesh.cpp, AnimationDrawScreenStrip.cpp, AnimationDrawWorldMatrixQuad.cpp and 24 more |
| `anm_texture_kind` | 3 | Animation | [protocol-anm-modes.tsv](semantic-name-proposals/protocol-anm-modes.tsv) | AnimationDeviceReset.cpp |
| `anm_update_mode` | 3 | Animation | [protocol-states.tsv](semantic-name-proposals/protocol-states.tsv) | Animation.cpp, AnimationFilePostload.cpp, AnimationFileScriptLoad.cpp and 4 more |
| `anm_variable` | 36 | Animation | [protocol-variables.tsv](semantic-name-proposals/protocol-variables.tsv) | AnimationOperands.cpp |
| `anm_vertical_anchor` | 3 | Animation | [protocol-anm-modes.tsv](semantic-name-proposals/protocol-anm-modes.tsv) | AnimationRotatedQuadSetup.cpp, AnimationShapeLineStrip.cpp, AnimationShapeRect.cpp and 5 more |
| `anm_viewport_placement` | 3 | Animation | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | AnimationFileSpawn.cpp, AnimationGeometry.cpp, AnimationParameters.cpp and 10 more |
| `ascii_font` | 14 | Text | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | AsciiGlyphRender.cpp, AsciiTextQueue.cpp |
| `back_buffer_format` | 3 | System | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | GraphicsDeviceStartup.cpp |
| `bullet_aim_mode` | 8 | Gameplay | [protocol-bullet.tsv](semantic-name-proposals/protocol-bullet.tsv) | BulletRepeatedSpeedAngle.cpp, BulletRunExtendedCommands.cpp, LaserCurveRebuildSamples.cpp and 1 more |
| `bullet_command` | 34 | Gameplay | [protocol-bullet.tsv](semantic-name-proposals/protocol-bullet.tsv) | BulletEmitter.cpp, BulletRunExtendedCommands.cpp, LaserCurveRunCommands.cpp and 2 more |
| `bullet_spread_pattern` | 13 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | BulletEmitter.cpp |
| `bullet_state` | 6 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | BulletActiveLoop.cpp, BulletCancel.cpp, BulletCancellation.cpp and 12 more |
| `chain_action` | 9 | System | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | FunctionChainController.cpp |
| `confirm_choice` | 2 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | PauseInfMenu.cpp |
| `curve_equation` | 3 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | LaserCurvePathEvaluate.cpp, LaserCurvePathStep.cpp |
| `difficulty` | 6 | Ecl | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | EndingMessage.cpp, EndingSceneInitialize.cpp, EnemyReadFloat.cpp and 13 more |
| `display_mode` | 11 | System | [protocol-display.tsv](semantic-name-proposals/protocol-display.tsv) | GraphicsConfiguration.cpp, GraphicsConfigurationFile.cpp, GraphicsDeviceStartup.cpp and 5 more |
| `draw_priority` | 92 | System | [protocol-priorities.tsv](semantic-name-proposals/protocol-priorities.tsv) | AnimationRendererConstruction.cpp, AsciiStartup.cpp, Bomb.cpp and 30 more |
| `easing_mode` | 32 | Animation | [protocol-anm.tsv](semantic-name-proposals/protocol-anm.tsv) | AnimationUpdate.cpp, Easing.cpp, EnemyMovement.cpp and 3 more |
| `ecl_opcode` | 300 | Ecl | [protocol-ecl-opcodes.tsv](semantic-name-proposals/protocol-ecl-opcodes.tsv) | EclRuntimeTick.cpp, EnemyAnimation.cpp, EnemyStateExecuteOpcode.cpp and 1 more |
| `ecl_step_result` | 3 | Ecl | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | EclRuntimeTick.cpp |
| `ecl_variable` | 115 | Ecl | [protocol-variables.tsv](semantic-name-proposals/protocol-variables.tsv) | EnemyReadFloat.cpp, EnemyReadInteger.cpp, EnemyVariables.cpp |
| `effect_charge_point_event` | 1 | Animation | [protocol-anm-modes.tsv](semantic-name-proposals/protocol-anm-modes.tsv) | AnimationParticleGridEvent.cpp |
| `effect_pyramid_event` | 16 | Animation | [protocol-anm-modes.tsv](semantic-name-proposals/protocol-anm-modes.tsv) | EffectPyramidCommands.cpp |
| `effect_screen_switch_event` | 5 | Animation | [protocol-anm-modes.tsv](semantic-name-proposals/protocol-anm-modes.tsv) | EffectScreenSwitch.cpp |
| `effect_screen_switch_mode` | 4 | Animation | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | EffectScreenSwitch.cpp |
| `ending_opcode` | 18 | StageScript | [protocol-stage-msg-scene-sound.tsv](semantic-name-proposals/protocol-stage-msg-scene-sound.tsv) | EndingMessage.cpp |
| `enemy_horizontal_motion` | 3 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | EnemyMovementUpdate.cpp |
| `frame_pacing` | 3 | System | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | GraphicsDeviceStartup.cpp, WindowCreation.cpp, WindowPacedPresent.cpp |
| `glyph_font` | 22 | Text | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | GlyphTextCore.cpp |
| `glyph_format` | 7 | Text | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | GlyphCanvasAlphaInvert.cpp, GlyphCanvasConstruct.cpp, GlyphCanvasCreate.cpp and 4 more |
| `graphics_state_cache` | 3 | System | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | GraphicsDrawRenderStates.cpp, GraphicsEnableDepthWrites.cpp, WindowFrameController.cpp and 2 more |
| `help_phase` | 6 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | HelpInfResources.cpp, HelpInfUpdate.cpp |
| `hit_shape` | 5 | Gameplay | [protocol-states.tsv](semantic-name-proposals/protocol-states.tsv) | DamageRegion.cpp |
| `hud_tally_state` | 3 | Menu | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | FrontFrame.cpp, FrontFrameSupport.cpp, HudGauge.cpp |
| `hud_timer_digits_state` | 3 | Menu | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | FrontFrame.cpp, HudGauge.cpp |
| `input_device_kind` | 3 | System | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | InputButtonNames.cpp, InputDeviceDirectInput.cpp, InputDeviceFrame.cpp and 2 more |
| `item_state` | 6 | Gameplay | [protocol-states.tsv](semantic-name-proposals/protocol-states.tsv) | ItemDraw.cpp, ItemInfUpdateMain.cpp, ItemLifecycle.cpp and 2 more |
| `item_type` | 15 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | ItemInfUpdateMain.cpp, ItemLifecycle.cpp, ItemSpawn.cpp and 1 more |
| `key_config_binding_state` | 5 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | KeyConfigModes.cpp |
| `key_config_device_entry` | 3 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | KeyConfigDraw.cpp, KeyConfigModes.cpp |
| `key_config_device_state` | 5 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | KeyConfigModes.cpp |
| `key_config_mode` | 4 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | KeyConfigModes.cpp, KeyConfigTask.cpp |
| `keyboard_binding_entry` | 9 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | KeyConfigModes.cpp |
| `keyboard_sample` | 3 | System | [protocol-flow-fields.tsv](semantic-name-proposals/protocol-flow-fields.tsv) | TitleAchievements.cpp, TitleInf.cpp, TitlePlayerData.cpp |
| `laser_kind` | 4 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | LaserBeamInitialize.cpp, LaserCurveInitialize.cpp, LaserFactory.cpp and 2 more |
| `laser_state` | 5 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | LaserCancelAll.cpp, LaserCancelNear.cpp, LaserControllerFrame.cpp and 10 more |
| `laser_trail_mode` | 2 | Gameplay | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | LaserCurveRebuildSamples.cpp, LaserCurveRunCommands.cpp, LaserCurveSegmentCancellation.cpp |
| `loading_asset_stage` | 3 | System | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | LoadingInfRuntime.cpp |
| `loading_transition` | 3 | System | [protocol-flow-fields.tsv](semantic-name-proposals/protocol-flow-fields.tsv) | GraphicsLoadTransitions.cpp |
| `menu_window_event` | 1 | Animation | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | EffectMenuWindow.cpp |
| `motion_mode` | 5 | Animation | [protocol-anm-modes.tsv](semantic-name-proposals/protocol-anm-modes.tsv) | Motion.cpp, MotionConfiguration.cpp, MotionOrbitAccess.cpp and 1 more |
| `msg_opcode` | 35 | StageScript | [protocol-stage-msg-scene-sound.tsv](semantic-name-proposals/protocol-stage-msg-scene-sound.tsv) | DialogueExecuteFrame.cpp |
| `msg_speaker` | 3 | StageScript | [protocol-stage-msg-scene-sound.tsv](semantic-name-proposals/protocol-stage-msg-scene-sound.tsv) | DialogueExecuteFrame.cpp |
| `music_room_state` | 4 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | TitleInf.cpp |
| `notice_phase` | 7 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | NoticeInfUpdate.cpp |
| `option_entry` | 6 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | OptionTaskDraw.cpp, OptionTaskUpdate.cpp |
| `option_state` | 6 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | OptionTaskUpdate.cpp |
| `pad_binding_entry` | 6 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | KeyConfigModes.cpp |
| `pause_menu_entry` | 6 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | PauseInfMenu.cpp |
| `pause_menu_state` | 17 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | PauseInfDraw.cpp, PauseInfMenu.cpp, PauseTransitions.cpp and 1 more |
| `pause_mode` | 4 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | PauseInfDraw.cpp, PauseInfMenu.cpp, PauseInfUpdate.cpp and 2 more |
| `pause_replay_view` | 3 | Menu | [protocol-states.tsv](semantic-name-proposals/protocol-states.tsv) | PauseInfDraw.cpp, PauseInfMenu.cpp |
| `player_movement_mode` | 3 | Gameplay | [protocol-flow-fields.tsv](semantic-name-proposals/protocol-flow-fields.tsv) | PlayerMainFrame.cpp, PlayerMovement.cpp |
| `player_option_state` | 2 | Gameplay | [protocol-states.tsv](semantic-name-proposals/protocol-states.tsv) | PlayerDeathProtocol.cpp, PlayerOptionFrame.cpp, PlayerOptionRebuild.cpp |
| `player_shot_state` | 3 | Gameplay | [protocol-states.tsv](semantic-name-proposals/protocol-states.tsv) | PlayerShotBasicCallbacks.cpp, PlayerShotExplosionHits.cpp, PlayerShotFollowBeam.cpp and 8 more |
| `player_state` | 7 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | EnemyDamageFrame.cpp, ItemInfUpdateMain.cpp, PlayerCollisionCircle.cpp and 10 more |
| `popup_state` | 4 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | HelpInfResources.cpp, HelpInfUpdate.cpp, NoticeInfRuntime.cpp and 1 more |
| `practice_kind` | 3 | System | [protocol-flow-fields.tsv](semantic-name-proposals/protocol-flow-fields.tsv) | ReplayRecordInitialize.cpp, Session.cpp, SessionLoadState.cpp and 2 more |
| `records_menu_entry` | 1 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | TitleInf.cpp |
| `replay_list_state` | 6 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | TitleInf.cpp, TitleReplayList.cpp |
| `replay_mode` | 3 | System | [protocol-flow-fields.tsv](semantic-name-proposals/protocol-flow-fields.tsv) | CardClock.cpp, CardFinishStatusHelpers.cpp, EnemyReadFloat.cpp and 11 more |
| `replay_save_state` | 5 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | TitleInf.cpp, TitleReplaySave.cpp |
| `replay_user_block` | 2 | System | [protocol-flow-fields.tsv](semantic-name-proposals/protocol-flow-fields.tsv) | ReplayRecordWrite.cpp |
| `result_banner` | 6 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | CardHudResult.cpp |
| `scale_choice` | 6 | System | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | OptionTaskUpdate.cpp, WindowCreation.cpp |
| `scene` | 19 | System | [protocol-stage-msg-scene-sound.tsv](semantic-name-proposals/protocol-stage-msg-scene-sound.tsv) | EndingMessageLifetime.cpp, FPSInf.cpp, FrontEnable.cpp and 16 more |
| `screen_effect` | 10 | Animation | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | EndingMessage.cpp, EnemyStateExecuteOpcode.cpp, GameControllerFrame.cpp and 3 more |
| `shot_sweep_mode` | 3 | Gameplay | [protocol-states.tsv](semantic-name-proposals/protocol-states.tsv) | PlayerShotHorizontalInitialization.cpp, PlayerShotTargetedSweep.cpp |
| `sound_command` | 10 | System | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | SoundEffects.cpp, SoundInfEnqueue.cpp, SoundPoll.cpp |
| `sound_effect` | 42 | System | [protocol-stage-msg-scene-sound.tsv](semantic-name-proposals/protocol-stage-msg-scene-sound.tsv) | BombPulseStart.cpp, BulletCancel.cpp, CardFinishSpell.cpp and 38 more |
| `sound_fade_type` | 5 | System | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | SoundFades.cpp, SoundPlayback.cpp, SoundStreamLifetime.cpp |
| `sound_music_mode` | 2 | System | [protocol-flow-fields.tsv](semantic-name-proposals/protocol-flow-fields.tsv) | SoundPoll.cpp |
| `sound_wave_source` | 2 | System | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | SoundStreamIO.cpp, SoundStreamLifetime.cpp |
| `stage_clear_state` | 4 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | StageClear.cpp |
| `stage_number` | 4 | System | [protocol-flow-fields.tsv](semantic-name-proposals/protocol-flow-fields.tsv) | DialogueExecuteFrame.cpp, EnemyStateExecuteOpcode.cpp, GameControllerConclusion.cpp and 7 more |
| `startup_dialog_status` | 3 | System | [protocol-flow-fields.tsv](semantic-name-proposals/protocol-flow-fields.tsv) | StartupDialog.cpp |
| `std_camera_motion` | 13 | StageScript | [protocol-stage-msg-scene-sound.tsv](semantic-name-proposals/protocol-stage-msg-scene-sound.tsv) | StageResourceScript.cpp |
| `std_distortion_mesh` | 3 | StageScript | [protocol-render-fields.tsv](semantic-name-proposals/protocol-render-fields.tsv) | StageResourceMeshUpdate.cpp, StageResourceScript.cpp, StageResourceScriptAdapters.cpp |
| `std_opcode` | 23 | StageScript | [protocol-stage-msg-scene-sound.tsv](semantic-name-proposals/protocol-stage-msg-scene-sound.tsv) | StageResourceRecordSelection.cpp, StageResourceScript.cpp |
| `stone_choice` | 9 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | GameControllerLoading.cpp, PlayerRecord.cpp |
| `stone_color` | 4 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | StoneAttackInitialize.cpp, StoneEnemyUpdate.cpp |
| `stone_menu_page` | 3 | Gameplay | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | TitleInf.cpp |
| `stone_menu_state` | 9 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | FrontDestruction.cpp, StoneMenuDraw.cpp, StoneMenuInitialize.cpp and 3 more |
| `stone_menu_transition` | 3 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | StoneMenuTransition.cpp |
| `stone_phase` | 3 | Gameplay | [protocol-flow-fields.tsv](semantic-name-proposals/protocol-flow-fields.tsv) | PlayerHit.cpp, StoneYellowFirstBehavior.inc, WeaponStoneCompleteItemProgress.cpp and 5 more |
| `stone_role` | 4 | Gameplay | [protocol-gameplay.tsv](semantic-name-proposals/protocol-gameplay.tsv) | ItemLifecycleAccess.cpp, ReplayRecordInitialize.cpp, StoneMenuProgress.cpp and 3 more |
| `text_align_x` | 3 | Text | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | AsciiGlyphRender.cpp |
| `text_align_y` | 3 | Text | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | AsciiGlyphRender.cpp |
| `title_menu_entry` | 10 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | TitleInf.cpp |
| `title_menu_state` | 5 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | TitleInf.cpp |
| `title_mode` | 22 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | TitleAchievements.cpp, TitleInf.cpp, TitlePlayerData.cpp and 3 more |
| `title_screen_state` | 4 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | TitleInf.cpp, TitlePlayerData.cpp, TitleScoreEntry.cpp |
| `title_task_state` | 2 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | TitleInf.cpp |
| `trophy_mode` | 3 | Menu | [protocol-ui.tsv](semantic-name-proposals/protocol-ui.tsv) | TrophyTask.cpp |
| `update_priority` | 29 | System | [protocol-priorities.tsv](semantic-name-proposals/protocol-priorities.tsv) | AnimationRendererConstruction.cpp, AsciiStartup.cpp, Bomb.cpp and 26 more |

## Representation that stays as it is

A few places keep a cast or a byte-offset expression because it is the
original's representation or the only form this compiler emits identically:

- `GlyphTaskListAccess::push_back` is the original STL's
  `list::push_back(T&&)`; this compiler's STL inlines `std::move`, so the
  body calls `std::list::_Emplace` itself.
- `CARD_SCRIPT_ENTRY` in [CardStartSpell.cpp](../src/CardStartSpell.cpp) reads
  the spell background table with byte offsets, as the original does.
- Integer copies of float members keep their width with
  `reinterpret_cast<std::uint32_t&>` (viewport origin).
- Serialized formats (ECL, ANM, replay, archive) are read through their
  record structs or byte streams.
- `anm_opcode_case_index` in
  [AnimationOpcodeDispatchTable.cpp](../src/AnimationOpcodeDispatchTable.cpp)
  is the original's 636-byte opcode-to-case byte table; its entries are
  compiler case indices, so they stay numbers.
- Resource ids of the resolution dialog (`IDD_STARTUP_JAPANESE`,
  `IDC_START_GAME`, ...) are macros in
  [StartupDialogResources.hpp](../src/StartupDialogResources.hpp), because
  [resources/th20.rc](../resources/th20.rc) reads them too.
- Colours are ARGB words (`0xFFDFDFDF`); Direct3D and Win32 constants use
  their SDK names (`D3DRS_SRCBLEND`, `D3DBLEND_SRCALPHA`, `VK_ESCAPE`).

## Symbol lookup

Search a target address through `src`, `config` and `docs`:

    rg -n "0x004455C0|flush_draws" src config docs
