# Original source files

ZUN's allocation labels name the original source file and line of every
`new` (`D:\cygwin\home\zun\prog\th20\src\game\mother.cpp:233 SprtInf`). The
156 labels in the executable are referenced from 156 instructions, each
inside a known function, so each label places one function in its original
file. This page maps those files to address ranges and to the
reconstruction's sources. It is the emission-owner view; build ownership is
`config/match-units.toml`, and class names are in
[ORIGINAL_NAMES.md](ORIGINAL_NAMES.md).

## What the labels show

- The anchored functions of each file form one contiguous address range, and
  the ranges never interleave: every file's code was emitted as a block.
- The blocks are in path order: `core/`, `effect/`, `game/`, `pack/`,
  `script/`, alphabetical inside each directory. The linker received the
  objects sorted by path.
- So a function between two anchors belongs to the first file, the second
  file, or an unlabelled file whose name sorts between them. The last column
  of the table counts those functions.
- Header code has its own labels: `core/sprtlib.h:911`
  (`SprtInf::allocate_geometry`, 0x0042B590), `game/laser.h:315`
  (`LaserLineInf::clone`, 0x004CFB40), `game/laser.h:468`
  (`LaserCurveInf::append_path_node`, 0x004D5A90) and `game/replay.h:140`
  (`ReplayInf::append_chunk`, 0x0050A2E0). These are inline functions; they
  sit in the block of the first file that used them.
- Template and inline helpers (vector, list, interpolation) are emitted with
  the first file that needed them, so a range also lists such helpers' sources.

The reconstruction keeps one source file per function or small family. The
files were split while matching and named after the former class names
(`Animation*.cpp` hold `SprtInf` and `SprtCtrlInf` code, `GameController*.cpp`
hold `GameInf`). Merging them into the original files is possible in
principle but would change string-literal and COMDAT order inside each
object, so it needs its own exact replay; the map below is the reference for
that work.

## Map

Ranges and counts come from `config/functions.csv`. Regenerate the table
after boundary changes with
`scripts/repo-python scripts/semantic/original_source_files.py`.

| Original file | Anchored range | Functions | Reconstruction sources in the range | Unanchored functions before the next file |
| --- | --- | ---: | --- | --- |
| `core/filectrl.cpp` | 0x4100E0–0x410990 | 14 | ArchiveCrypt.cpp, GameFileIo.cpp, GameFileExists.cpp, GameFileInputRead.cpp | 66: IntrusiveLink.cpp, FunctionChainController.cpp, FunctionChain.cpp (+10) |
| `core/func.cpp` | 0x4127B0 | 1 | FunctionChainController.cpp | 145: GlyphMaskComposite.cpp, GlyphTextQueueList.cpp, GlyphTextQueuePump.cpp (+27) |
| `core/grpfont.cpp` | 0x415830–0x416420 | 10 | GlyphMaskComposite.cpp, GlyphTextQueueList.cpp, GlyphTextCore.cpp, GlyphTextQueuePump.cpp (+2) | 152: WindowLayout.cpp, WindowState.cpp, GraphicsDeviceStartup.cpp (+46) |
| `core/main.cpp` | 0x41E7D0 | 1 | MainStartup.cpp | 59: InputState.cpp, TaskInfo.cpp, InputInf.cpp (+22) |
| `core/pad.cpp` | 0x422B00 | 1 | InputFactory.cpp | 53: Timer.cpp, GameRandom.cpp, GameRandomStream.cpp (+25) |
| `core/screen.cpp` | 0x4250F0 | 1 | ScreenEffectFactory.cpp | 50: SoundLoading.cpp, SoundDeviceLifetime.cpp, SoundEffects.cpp (+7) |
| `core/sound.cpp` | 0x4263E0–0x427360 | 11 | SoundEffectInitialization.cpp, SoundLoading.cpp, SoundEffects.cpp, SoundInitialization.cpp (+3) | 352: Interpolation.cpp, Animation.cpp, Angle.cpp (+136) |
| `core/sprtlib.cpp` | 0x44A700–0x44ED40 | 90 | AnimationFileLoad.cpp, Animation.cpp, AnimationFieldReads.cpp, AnimationSpawnRendererFourModes.cpp (+43) | 199: AnimationPoolDrawCallbacks.cpp, RectangleCollisions.cpp, MotionMath.cpp (+67) |
| `core/zwave.cpp` | 0x459530–0x45B150 | 30 | SoundStreamLifetime.cpp, SoundPlayback.cpp, SoundFades.cpp, SoundStreamIO.cpp (+5) | 26: SoundPlayback.cpp, SoundStreamIO.cpp, SoundStreamRecreate.cpp (+14) |
| `effect/effchargepoint.cpp` | 0x45D000 | 1 | AnimationParticleGridCreate.cpp | 29: AnimationParticleAnimationAccess.cpp, AnimationRibbonFill.cpp, AnimationRibbonColorArrayCtor.cpp (+22) |
| `effect/efffanspark.cpp` | 0x45DC70 | 1 | AnimationRibbonSoloConfigWrapper.cpp | 16: AnimationRibbonSegmentDynamics.cpp, AnimationRibbonPalette.cpp, AnimationRibbonTrailColorArrayCtor.cpp (+9) |
| `effect/effline.cpp` | 0x45E520–0x45E550 | 2 | AnimationRibbonTrailGrayWrapper.cpp, AnimationRibbonTrailPinkWrapper.cpp | 12: BulletCommandAnimationHelpers.cpp, AnimationRibbonGroupCtor.cpp, AnimationRibbonGroupFactory.cpp (+7) |
| `effect/efflinespark.cpp` | 0x45EC70 | 1 | AnimationRibbonConfigWrapper.cpp | 55: AnimationPolygonDynamics.cpp, AnimationPolygonMotionGroup.cpp, AnimationPolygonSegmentArrayCtor.cpp (+8) |
| `effect/efflinespark2.cpp` | 0x45FD10 | 1 | AnimationPolygonMotionGroup.cpp | 27: AnimationPolygonDynamics.cpp, EffectLineStone.cpp, AnimationPolygonPalette.cpp (+2) |
| `effect/efflinestone.cpp` | 0x460800 | 1 | EffectLineStone.cpp | 7: EffectLineStone2.cpp, Player.cpp, PlayerDirection.cpp (+1) |
| `effect/efflinestone2.cpp` | 0x460F30 | 1 | EffectLineStone2.cpp | 7: EffectMenuWindow.cpp, EffectMenuWindowFactory.cpp, Timer.cpp |
| `effect/effmenuwindow.cpp` | 0x4613A0 | 1 | EffectMenuWindow.cpp | 18: AnimationParameters.cpp, StoneMenuTransition.cpp, EffectPyramidLifetime.cpp (+8) |
| `effect/effpyramid.cpp` | 0x463280 | 1 | EffectPyramidLifetime.cpp | 40: EffectScreenSwitch.cpp, ProgressSelection.cpp, EffectPyramidUpdate.cpp (+15) |
| `effect/effscreenswitch.cpp` | 0x465960 | 1 | EffectScreenSwitch.cpp | 9: EffectShortLine.cpp, EffectScreenSwitch.cpp, EffectShortLineAllocation.cpp |
| `effect/effshortline.cpp` | 0x466270 | 1 | EffectShortLine.cpp | 8: EffectShortLine.cpp, EffectShortLineAllocation.cpp |
| `effect/effshortline2.cpp` | 0x466860 | 1 | EffectShortLine.cpp | 12: EffectShortLine3.cpp, EffectShortLine3Setup.cpp, EffectShortLine3Factory.cpp (+2) |
| `effect/effshortline3.cpp` | 0x466F80 | 1 | EffectShortLine3.cpp | 18: EffectStoneGaugeLine.cpp, PlayerShotBeamInterfaces.cpp, EffectStoneGaugeLineAllocation.cpp |
| `effect/effstonegaugeline.cpp` | 0x467C20 | 1 | EffectStoneGaugeLine.cpp | 99: TextJobCache.cpp, TextJobLifetime.cpp, TextLine.cpp (+13) |
| `game/ascii.cpp` | 0x46C210–0x471060 | 97 | PlayerInitialize.cpp, FrontDrawSupport.cpp, AsciiFrame.cpp, AsciiTextQueue.cpp (+17) | 53: StageResourceLifetime.cpp, FogValue.cpp, Interpolation.cpp (+22) |
| `game/background.cpp` | 0x474E70–0x477880 | 23 | RendererStageDrawReset.cpp, Interpolation.cpp, AnimationObjectDraw.cpp, StageResourceLoad.cpp (+10) | 33: Bomb.cpp, GameControllerStart.cpp, BombCreation.cpp (+13) |
| `game/bomb.cpp` | 0x478300 | 1 | BombCreation.cpp | 27: BombPulseConstructor.cpp, BombPulseLifetime.cpp, AnimationRawWorldPosition.cpp (+20) |
| `game/bomb_marisaa.cpp` | 0x479120 | 1 | BombPulseLifetime.cpp | 32: ReimuBombLifetime.cpp, Motion.cpp, MotionConfiguration.cpp (+13) |
| `game/bomb_reimua.cpp` | 0x47A610 | 1 | ReimuBombLifetime.cpp | 203: BulletStageReset.cpp, BulletController.cpp, BulletControllerLifetime.cpp (+67) |
| `game/bullet.cpp` | 0x486630 | 1 | BulletCreation.cpp | 74: CardTextCallback.cpp, Card.cpp, CardStart.cpp (+27) |
| `game/card.cpp` | 0x488B20 | 1 | CardCreation.cpp | 141: LaserParameters.cpp, EnemyMesh.cpp, EclRuntimeLifetime.cpp (+18) |
| `game/ecl.cpp` | 0x48C010 | 1 | EnemyStateExecuteOpcode.cpp | 169: EnemyReadFloat.cpp, Session.cpp, MotionOrbitAccess.cpp (+52) |
| `game/effect.cpp` | 0x49CF80–0x49E0C0 | 28 | EffectStartup.cpp, MeshInterfaces.cpp, EffectLifetime.cpp, EffectQueue.cpp (+7) | 46: EndingMessage.cpp, EndingMessageLifetime.cpp, EnemyData.cpp (+1) |
| `game/ending.cpp` | 0x4A0600–0x4A1010 | 35 | EndingMessage.cpp, EndingMessageLifetime.cpp, EndingSceneInitialize.cpp, InputState.cpp (+5) | 145: EnemySpawning.cpp, EnemyControllerTransition.cpp, EnemyControllerStartup.cpp (+23) |
| `game/enemy.cpp` | 0x4A7080–0x4ABA70 | 127 | EnemyInitialization.cpp, EnemyScript.cpp, PlayerRecord.cpp, EnemyControllerStartup.cpp (+39) | 14: FPSInf.cpp, WindowFramePipeline.cpp, WindowFrameDeviceClock.cpp (+1) |
| `game/fps.cpp` | 0x4AC1A0 | 1 | FPSInf.cpp | 372: DialogueExecuteFrame.cpp, HudGauge.cpp, FrontFrameSupport.cpp (+34) |
| `game/front.cpp` | 0x4B9090–0x4B9740 | 4 | FrontCreation.cpp, CardHudResult.cpp, HudGauge.cpp, FrontInfDialogueCommand.cpp | 144: PlayerRecord.cpp, SessionLoadState.cpp, ContextRelease.cpp (+34) |
| `game/game.cpp` | 0x4BEC70 | 1 | GameControllerCreation.cpp | 24: HelpInfResources.cpp, Cursor.cpp, HelpInfLifetime.cpp (+5) |
| `game/help.cpp` | 0x4BFC70 | 1 | HelpInfLifetime.cpp | 22: HitCtrlInf.cpp, HitCtrlDamageQuery.cpp, HitCtrlInfCreation.cpp (+6) |
| `game/hit.cpp` | 0x4C0E60–0x4C20D0 | 23 | DamageRegion.cpp, HitCtrlInf.cpp, DamageQueryProtocol.cpp, DamageHandleBombDamage.cpp (+5) | 36: Item.cpp, ItemRewardHelpers.cpp, ItemLifecycle.cpp (+12) |
| `game/item.cpp` | 0x4C5010 | 1 | ItemCreation.cpp | 54: KeyConfigBindings.cpp, KeyConfigTask.cpp, KeyConfigLifetime.cpp (+5) |
| `game/keyconfig.cpp` | 0x4C7CB0 | 1 | KeyConfigLifetime.cpp | 48: LaserBeamConstructor.cpp, LaserInfiniteConstructor.cpp, LaserLineConstructor.cpp (+23) |
| `game/laser.cpp` | 0x4C9AB0–0x4D7E40 | 86 | LaserCommands.cpp, LaserBase.cpp, LaserControllerCreation.cpp, LaserCurveSegmentCancellation.cpp (+54) | 12: LoadingInfRuntime.cpp, LoadingInfLifetime.cpp, SceneResources.cpp |
| `game/loading.cpp` | 0x4D85C0 | 1 | LoadingInfLifetime.cpp | 20: GraphicsPasses.cpp, GraphicsSnapshot.cpp, Graphics.cpp (+1) |
| `game/mother.cpp` | 0x4D9210–0x4DE040 | 60 | GraphicsPasses.cpp, GraphicsScenes.cpp, GraphicsSnapshot.cpp, GraphicsViewports.cpp (+19) | 47: NoticeInfRuntime.cpp, NoticeInfLifetime.cpp, NoticeOperations.cpp (+4) |
| `game/notice.cpp` | 0x4DFB90 | 1 | NoticeInfLifetime.cpp | 12: OptionTaskInitialization.cpp, OptionTaskLifetime.cpp, OptionTaskUpdate.cpp (+1) |
| `game/option.cpp` | 0x4E1080 | 1 | OptionTaskLifetime.cpp | 80: FrontDrawSupport.cpp, PauseInfDraw.cpp, PauseTransitions.cpp (+20) |
| `game/pause.cpp` | 0x4E6B80 | 1 | PauseLifetime.cpp | 504: PlayerInitialize.cpp, PlayerDeathProtocol.cpp, PlayerStorage.cpp (+34) |
| `game/player.cpp` | 0x4FFFF0 | 1 | PlayerLifetime.cpp | 85: PlayerShotPositionInitialization.cpp, PlayerShotMotionCallbacks.cpp, PlayerShotSpreadInitialization.cpp (+33) |
| `game/plyshot.cpp` | 0x506210 | 1 | PlayerShotAcquisition.cpp | 76: PlayerShotInitializationHelpers.cpp, PlayerShotBeamInterfaces.cpp, ReplayLifetime.cpp (+22) |
| `game/replay.cpp` | 0x508480–0x50A930 | 42 | ReplayInputRecording.cpp, ReplayRecordInitialize.cpp, ReplayActivation.cpp, Session.cpp (+10) | 27: Worker.cpp, ProgressOwnerLifetime.cpp, ProgressFileWrite.cpp (+4) |
| `game/score.cpp` | 0x50EB70–0x50FCE0 | 15 | ProgressSaveManager.cpp, ProgressFileParse.cpp, ProgressInitialize.cpp, ProgressFileWrite.cpp (+5) | 15: ItemRewardPopupRuntime.cpp, ItemRewardPopupLifetime.cpp, AnimationSpriteBinding.cpp (+3) |
| `game/smallscore.cpp` | 0x5108D0 | 1 | ItemRewardPopupRuntime.cpp | 19: StageClear.cpp, StoneEnemyUpdate.cpp |
| `game/stageclear.cpp` | 0x5115C0 | 1 | StageClear.cpp | 22: StoneEnemyControllerLifetime.cpp, Interpolation.cpp, StoneEnemyRecord.cpp (+4) |
| `game/stoneenemy.cpp` | 0x512F60–0x514240 | 35 | StoneAttackState.cpp, Interpolation.cpp, StoneEnemyUpdate.cpp, StoneAttackInitialize.cpp (+5) | 169: StoneMenuProgress.cpp, StoneMenuLifetime.cpp, PlayerRecordStoneProgress.cpp (+14) |
| `game/stonemenu.cpp` | 0x51CC20 | 1 | StoneMenuLifetime.cpp | 76: TitleInf.cpp, TitleLifetime.cpp, Cursor.cpp (+9) |
| `game/title.cpp` | 0x52C030–0x52CFE0 | 51 | TitleInf.cpp, Session.cpp, ProgressTitleQueries.cpp, TitleLifetime.cpp (+10) | 52: TrophyTask.cpp, TrophyInitialize.cpp |
| `game/trophy.cpp` | 0x52E210–0x52F900 | 48 | TrophyTask.cpp, TrophyText.cpp, TrophyInitialize.cpp | 26: StoneBlueFirst.cpp, WeaponBehavior.cpp, StoneGreenSecondBehavior.cpp (+3) |
| `game/weaponblue.cpp` | 0x5305F0 | 1 | StoneBlueFirst.cpp | 9: StoneBlueSecondBehavior.cpp, StoneBlueReimu2Phase.cpp |
| `game/weaponblue2.cpp` | 0x530AE0 | 1 | StoneBlueSecondBehavior.cpp | 3: StoneBlueSecondBehavior.cpp |
| `game/weaponblue2_m.cpp` | 0x530C90 | 1 | StoneBlueSecondBehavior.cpp | 5: StoneBlueFirst.cpp, StoneBlueOptionMotion.cpp |
| `game/weaponblue_m.cpp` | 0x531030 | 1 | StoneBlueFirst.cpp | 12: StoneGreenFirst.cpp, StoneGreenSecondBehavior.cpp |
| `game/weapongreen.cpp` | 0x531580 | 1 | StoneGreenFirst.cpp | 11: StoneGreenSecondBehavior.cpp, StoneGreenSecondPhase.cpp |
| `game/weapongreen2.cpp` | 0x531BF0 | 1 | StoneGreenSecondBehavior.cpp | 8: StoneGreenSecondPhase.cpp, StoneGreenSecondBehavior.cpp |
| `game/weapongreen2_m.cpp` | 0x5321C0 | 1 | StoneGreenSecondBehavior.cpp | 3: StoneGreenFirst.cpp |
| `game/weapongreen_m.cpp` | 0x532310 | 1 | StoneGreenFirst.cpp | 4: StoneRed.cpp |
| `game/weaponred.cpp` | 0x532460 | 1 | StoneRed.cpp | 3: StoneRed.cpp |
| `game/weaponred2.cpp` | 0x532560 | 1 | StoneRed.cpp | 2: StoneRed.cpp |
| `game/weaponred2_m.cpp` | 0x532630 | 1 | StoneRed.cpp | 2: StoneRed.cpp |
| `game/weaponred_m.cpp` | 0x532700 | 1 | StoneRed.cpp | 49: WeaponStoneConfiguration.cpp, WeaponBehavior.cpp, WeaponStoneActivation.cpp (+21) |
| `game/weaponstone.cpp` | 0x5348D0–0x534DD0 | 4 | WeaponStoneProgressEffect.cpp, WeaponStonePhaseEffect.cpp, WeaponStoneCompleteItemProgress.cpp, WeaponStoneCreation.cpp | 20: StoneYellowFirst.cpp, StoneYellowFirstOptions.cpp |
| `game/weaponyellow.cpp` | 0x5357F0 | 1 | StoneYellowFirst.cpp | 41: StoneYellowSecondBehavior.cpp, StoneYellowReimu2Phase.cpp, StoneYellowSecondLifetime.cpp (+5) |
| `game/weaponyellow2.cpp` | 0x536D50 | 1 | StoneYellowSecondLifetime.cpp | 35: StoneYellowSecondBehavior.cpp, StoneYellowSecondLifetime.cpp, PlayerOptionGeometry.cpp (+6) |
| `game/weaponyellow2_m.cpp` | 0x5381B0 | 1 | StoneYellowSecondLifetime.cpp | 11: StoneYellowFirst.cpp, StoneYellowFirstOptions.cpp |
| `game/weaponyellow_m.cpp` | 0x5389B0 | 1 | StoneYellowFirst.cpp | 5: PbgFile.cpp |
| `pack/File.cpp` | 0x538AF0 | 1 | PbgFile.cpp | 13: PbgFile.cpp, ArchiveLzssTree.cpp |
| `pack/LzssUtil.cpp` | 0x5391F0–0x539550 | 3 | ArchiveLzss.cpp, ArchiveLzssTree.cpp, ArchiveLzssEncode.cpp | 12: ArchiveOwner.cpp, ArchiveLzssTree.cpp, PbgFileAllocation.cpp |
| `pack/_ArcMngr.cpp` | 0x539E60–0x53A6F0 | 10 | ArchiveOwner.cpp | 39: EclRuntimeLifetime.cpp, EclRuntimeTick.cpp, EclManagerTick.cpp |
| `script/sptcmd.cpp` | 0x53E390 | 1 | EclManagerAsync.cpp | 0 |
