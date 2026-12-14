# Source and build ownership

Use the [current handoff](RE_HANDOFF.md) and [open authored work](RE_OPEN_BOSS_BACKLOG.md)
for status. The table below is a navigation aid, not a second exactness ledger.
The detailed [evidence index](EVIDENCE_INDEX.md) preserves older experiments;
their status statements are historical when superseded by a canonical unit.

## Maintained source roots

| Area | Main sources in `src/` | Evidence |
| --- | --- | --- |
| Animation storage, renderer and pool | Animation.hpp, Animation.cpp, AnimationRendererStorage.hpp, AnimationPoolAllocate.cpp, AnimationPoolRelease308.cpp, AnimationPoolHandleResolve.cpp, AnimationPoolReleaseHelpers.cpp | [Pool lifetime](ANIMATION_POOL_LIFETIME_RECONSTRUCTION.md), [pool release](ANIMATION_POOL_RELEASE_308_AND_HELPERS_STRICT_EXACT.md), [sentinel lists](INTRUSIVE_LIST_SENTINEL_COMPOSITION.md) |
| Animation VM and draw dispatch | AnimationUpdate39470.cpp, AnimationDrawBoss.cpp, AnimationVector2CoordinateNormalize95.cpp, AnimationHandleRefresh118.cpp | [VM](ANIMATION_UPDATE_VM_RECONSTRUCTION.md), [draw](ANIMATION_DRAW_BOSS_5993_COMPILER_CONTEXT.md); both roots locally exact |
| Animation file and geometry | AnimationFile.hpp, AnimationFile.cpp, AnimationFileSlotRelease209.cpp, AnimationFilePreload269.cpp, AnimationTextureLookup.cpp, AnimationDrawMode6.cpp, AnimationDrawMode8.cpp, AnimationDrawMesh2425.cpp | [File lifetime](ANIMATION_FILE_LIFETIME_RECONSTRUCTION.md), [Ribbon/Polygon containers](RIBBON_POLYGON_NATIVE_CONTAINER_RECONSTRUCTION.md) |
| ECL and Enemy | EclRuntimeTick.cpp, EclFileLoader.cpp, EnemyStateExecuteOpcode.cpp | [Runtime tick](EXACT_ECL_TICK_RECONSTRUCTION.md), [Enemy dispatcher](ENEMY_41967_DISPATCH_STRICT_EXACT.md); both roots locally exact |
| Bullet and Laser | BulletEmitter.cpp, BulletRunExtendedCommands.cpp, BulletDrawGroup.cpp, LaserRuntimeState.cpp | [Bullet commands](BULLET_12140_STRICT_EXACT.md), [group draw frontier](BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md), [Laser runtime-state frontier](LASER_RUNTIME_STATE_RECONSTRUCTION.md) |
| Player and shots | PlayerStateFrame4043.cpp, PlayerStorage.cpp, PlayerShotInitialize.cpp, PlayerShotCallbacks.cpp | [Player state](PLAYER_STATE4043_NATIVE_FRONTIER.md), [task lifetime](PLAYER_TASK_LIFETIME.md), [shot initializer frontier](PLAYER_SHOT_INITIALIZATION_FRONTIER.md) |
| Stage background | StageResource.hpp, StageResourceScript.cpp, StageResourceObjectDraw.cpp, StageResourceObjectVisibility.cpp, StageResourceCursor.hpp, StageResourceRenderPasses.cpp | [Stage VM](STAGE_BACKGROUND_UPDATE_RECONSTRUCTION.md), [object-layer checkpoint](TH20_RECONSTRUCTION_FOCUS.md); separate early-pass frontier remains open |
| Graphics device | Graphics.hpp, GraphicsDeviceStartup.cpp, AnimationDeviceReset.cpp | [Graphics layout](GRAPHICS_VIEWPORT_LAYOUT_RECONSTRUCTION.md), [device reset states](WINDOW_DEVICE_RESET_STATES_BOSS1954_FULL_SOURCE_FRONTIER.md) |
| Front and dialogue | FrontFrame.cpp, FrontFrameSupport.cpp, DialogueExecuteFrame.cpp, FrontInfDialogueCommand626.cpp | [Front frame](FRONT_FRAME_EXACT.md), [dialogue VM](DIALOGUE_EXECUTE_FRAME_FRONTIER.md), [dialogue command frontier](FRONT_INF_DIALOGUE_COMMAND626_SOURCE_FRONTIER.md) |
| Text and glyphs | AsciiTextRender578.cpp, AnimationRendererCenteredText586.cpp, GlyphMaskComposite2245.cpp | [ASCII frontier](ASCII_TEXT_RENDER578_NATIVE_FRONTIER.md), [centered frontier](ANIMATION_RENDERER_CENTERED_TEXT_586_NATIVE_FRONTIER.md), [glyph compositor](GLYPH_MASK_COMPOSITE2245_STRICT_EXACT.md) |
| Stone controller and record | StoneEnemyControllerLifetime.cpp, StoneEnemyRecord.cpp, StoneEnemyRecordUpdate.cpp, StoneAttackInitialize.cpp | [controller factory frontier](STONE_CONTROLLER_CREATION.md), [attack initialization](STONE_ATTACK_INITIALIZE.md), [position leaves](ORIGIN_GAME_POSITION_AND_RANGE_LEAVES.md) |
| Sound and random stream | SoundNotification.cpp, GameRandom.hpp, GameRandomStream.cpp, AnimationRendererRandomPulse92.cpp | [Sound worker](SOUND_NOTIFICATION_WORKER244_EXACT.md), [reference review](REFERENCE_REVIEW.md) |
| Archive and resource loading | ArchiveLzss.cpp, ArchiveLzssEncode.cpp, PbgFile.cpp, PbgFileAllocation.cpp | [archive resources](ARCHIVE_RESOURCE_EXACT_RECONSTRUCTION.md), [allocation profiles](PBG_FILE_ALLOCATION_PROFILE.md) |

## Authoritative ledgers

| File in `config/` | Records |
| --- | --- |
| functions.csv | Provisional physical boundaries, reviewed source names, status and source paths |
| function-origins.csv | Authored/compiler/library classification |
| reccmp-functions.csv | Physical source mappings |
| implemented.csv | Source-presence registration |
| matches.csv | Confirmed authored local exact credit |
| match-units.toml | Complete comparison units, source/object/profile/symbol/extent and relocation anchors |
| reference-function-reviews.csv | Hash-bound reference implementation decisions |

Read these ledgers rather than inferring coverage from file names or declarations.
Library/compiler support may have its own exact comparison unit but receives no
game-authored credit. A source-present function can remain nonexact; a local
exact match is not proof of whole-game linkage, runtime behavior or Factory
acceptance.

## Locating and rebuilding a provider

    scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
    scripts/repo-python scripts/replay-exact-units.py --source src/SelectedOwner.cpp

Use the actual source/include closure and recorded per-unit compiler profile.
Canonical objects and receipts are ignored local artifacts; their paths are
defined by match-units.toml. Missing cache files are not source gaps. See
[build and matching](BUILD_MATCHING.md), [workflow](RE_WORKFLOW.md) and
[oracles](ORACLES.md). Do not compile every source simply because a historical
note names a missing artifact.

The old `src/StageResourceObjectDraw.for.cpp` is a historical noncanonical
experiment, not an alternative production provider. It is retained at this
handoff because many existing compiler receipts fingerprint it. Retire or move
it only with a deliberate receipt-input migration; no such migration is needed
for the next native reconstruction task.
