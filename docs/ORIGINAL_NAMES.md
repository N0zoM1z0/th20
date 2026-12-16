# Original names

The locked executable keeps three kinds of names from ZUN's source. They are
the strongest naming evidence available (the "presentation identity" rung in
[SEMANTIC_RECONSTRUCTION.md](SEMANTIC_RECONSTRUCTION.md)). The user chose on
2026-12-15 to adopt them for classes and methods.

- **RTTI type descriptors** (`.?AVGameInf@@`): 100 class names for every
  polymorphic class. A source class is matched through its vtable: the word
  before the original vtable points to the complete object locator, whose
  type descriptor holds the name.
- **Allocation labels**: the debug allocator records
  `D:\cygwin\home\zun\prog\th20\src\<dir>\<file>.cpp:<line> <Type>`, 158
  strings. They name allocated types with or without a vtable, and they give
  the original source file and line of each allocation.
- **Lambda scopes** in RTTI: `<lambda_1>@?4??CalcMain@StoneYellowMarisa2Inf@@`
  names the enclosing method and its signature.

The original tree has `src/core` (main, func, sprtlib, screen, sound, zwave,
pad, grpfont, filectrl), `src/game` (one file per subsystem: game, enemy,
ecl, bullet, laser, player, plyshot, bomb, bomb_marisaa, bomb_reimua, card,
item, effect, front, ascii, background, title, pause, replay, score, ending,
loading, notice, trophy, stonemenu, stoneenemy, weaponstone, weapon<colour>[2][_m],
smallscore, stageclear, hit, fps, help, keyconfig, option, mother), `src/effect`
(one file per Effect*Inf class) and `src/pack` (File, LzssUtil). The executable
was built as `bin/Release/th20.pdb`.

Regenerate the evidence with `strings` over the target and the vtable map
described above. The first extraction is summarized below.

## Classes

Former source name, original name now used in the sources, and evidence (R = RTTI through the vtable,
A = allocation label with original file, L = lambda scope).

| Former | Original | Evidence |
| --- | --- | --- |
| GameController | GameInf | R, A game.cpp |
| TaskInfo | TaskInf | R |
| Card | CardInf | R, A card.cpp, L `Start(int, char*, int, int)` |
| BulletController | BulletInf | R, A bullet.cpp |
| Laser | LaserDataInf | R |
| LaserController | LaserInf | R, A laser.cpp |
| Bomb | BombBaseInf | R |
| BombController | BombInf | R, A bomb.cpp |
| NativeBombPulse | BombMarisaAInf | R, A bomb_marisaa.cpp |
| ReimuBomb | BombReimuAInf | R, A bomb_reimua.cpp |
| StageResourceOwner | BackGroundInf | R, A background.cpp |
| EclManager | SptInf | R |
| EclLoader | SptResourceInf | R |
| EclFileLoader | EclResourceInf | R, A enemy.cpp |
| ItemRewardPopupQueue | SmallScoreInf | R, A smallscore.cpp |
| WeaponStoneInfo | WeaponStoneInf | R, A weaponstone.cpp |
| AnimationCallback | SprtFuncBaseInf | R |
| StreamingSound | CStreamingSound | R, A zwave.cpp |
| DebugMemoryResource | debug_memory_resource | R |
| NativeParticleGridGroup | EffectChargePointInf | R, A effchargepoint.cpp |
| NativeRibbonSoloGroup | EffectFanSparkInf | R, A efffanspark.cpp |
| NativeRibbonTrailGroup | EffectLineEffectInf | R, A effline.cpp |
| NativeRibbonGroup | EffectLineSparkInf | R, A efflinespark.cpp |
| NativePolygonMotionGroup | EffectLineSpark2Inf | R, A efflinespark2.cpp |
| FunctionChainController | FuncCtrlInf | A main.cpp |
| FunctionChainNode | funcChainInf | A func.cpp |
| AnimationRendererStorage, AnimationPoolOwner and the `Native*` pool views | SprtCtrlInf (not yet merged) | A main.cpp, L `getSprt(SprtID)` |
| Animation | SprtInf | A sprtlib.cpp, mother.cpp, L |
| AnimationHandle (and the separate SprtID) | SprtID (not yet merged) | A effect.cpp, L |
| AnimationFile | SprtGroupInf | A sprtlib.cpp |
| TextureRecord | SprtGroupTexInf | A sprtlib.cpp |
| SpriteData | SprtDataInf | A sprtlib.cpp |
| SpriteTexturedVertex | sprtVERTEXC | A effect.cpp, laser.cpp |
| Vector3 | FVector | A effect.cpp, L `JPrintf(const FVector&, ...)` |
| Dialogue | MsgInf | A front.cpp, L `Anim` |
| Enemy | EnemyInf | A enemy.cpp |
| EnemyController | EnemyCtrlInf | A enemy.cpp |
| EffectInfo | EffectInf | A effect.cpp |
| PlayerShot | ShotInf | A plyshot.cpp |
| DamageRegion | HitInf | A hit.cpp |
| StoneEnemyController | StoneEnemyCtrlInf | A stoneenemy.cpp |
| RenderMesh | RenderMeshInf | A title.cpp, weaponstone.cpp, ecl.cpp |
| SoundDeviceOwner | CSoundManager | A sound.cpp |
| WaveReader | CWaveFile | A zwave.cpp |
| TextJob | JapaneseStrInf | A ascii.cpp |
| NativeGlyphCanvasStorage | AflDIB | A grpfont.cpp |
| ProgressSaveManager | ScoreInf | A score.cpp |
| Message (trophy) | TrophyMsgInf | A trophy.cpp |
| LaserCurvePathPoint | LaserCurveVtxInf | A laser.cpp |
| LaserCurvePathState | CurveEquationInf | A laser.cpp, laser.h |
| LaserRuntimeState | LaserHitDataInf | A laser.cpp |
| ReplayFileHeader | ReplayFileHeaderInf | A replay.cpp |
| ReplayStageState | ReplayStageDataHeaderInf | A replay.cpp |
| ReplayInputChunk | ReplayRecDataInf | A replay.h |

Classes whose names already match (AsciiInf, PlayerInf, ItemInf, the
Stone*Inf weapons, the Effect*Inf classes with
their own names, FrontInf, TitleInf, PauseInf, ReplayInf, FPSInf and others)
are not listed. Allocation labels also name records that have no current
source type yet: `StageFileHeaderInf`, `ScoreFileHeaderInf`, `ScoreChunkInf`,
`ReplayFrameDataInf`, `ReplayDataHeaderInf` and `EnemyDataInf::BossRenderInf`.

The mapping for an allocation label comes from the type allocated next to
it in our source. The class renames above were applied on 2026-12-15 (see
[SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md)), except the two rows marked
not yet merged. Source and header file names were not changed.

## Methods

| Current | Original | Evidence |
| --- | --- | --- |
| StoneBaseInf::update_main (virtual) | CalcMain | L StoneYellow{Reimu,Marisa}2Inf |
| StoneBaseInf::update_passive (virtual) | CalcSub | L |
| StoneBaseInf::update_phase (virtual) | OnStoneAttack | L |
| TrophyInf and NoticeInf per-frame update | Calc | L (non-virtual, returns int) |
| Dialogue and EndingMsgInf animation step | Anim | L |
| AsciiInf formatted text at a position | JPrintf | L `(const FVector&, std::string_view, ...)` |
| SprtCtrlInf handle lookup | getSprt | L `SprtInf* getSprt(SprtID)` |
| Card start | Start | L `(int, char*, int, int)` |

## Diagnostic strings

Lifetime messages such as `initialize LaserInf`, `shutdown CardInf` and
`shitdown WeaponStoneInf` (sic) agree with the class names above.
