# Source and build ownership

Production declarations and implementations live in `src/`. Each owner has one
canonical declaration and one semantic body independent of its compiler profile.
Translation-unit placement is maintained build ownership; it does not establish
the original game's translation-unit partition.

## Navigation

The private candidates linked below remain outside `src/` and the canonical
unit graph until their reviewed source and fresh public builds are accepted.

| Protocol | Maintained source | Focused evidence |
| --- | --- | --- |
| PlayerShot frame, bounds and controller setup | PlayerShotFrame.cpp, PlayerShotFrameBounds.cpp, PlayerShotControllerInitialization.cpp, PlayerShotControllerUpdate.cpp, PlayerShotControllerFrame.cpp, PlayerShotDispatch.cpp | [Frame and bounds](PLAYER_SHOT_FRAME_RECONSTRUCTION.md), [controller firing/setup](PLAYER_SHOT_CONTROLLER_RECONSTRUCTION.md), [outer frame](PLAYER_SHOT_CONTROLLER_FRAME.md); the live-shot initializer remains private. |
| PlayerShot records and acquisition | PlayerShotRecordDispatch.cpp, PlayerShotAcquisition.cpp, PlayerShotAllocation.cpp | [Signed-clock dispatch and group reuse](PLAYER_SHOT_RECORD_DISPATCH.md), [class construction and value initialization](PLAYER_SHOT_ACQUISITION.md). |
| PlayerShot following/phase beams and homing | PlayerShotFollowBeam.cpp, PlayerShotPhaseBeam.cpp, PlayerShotHoming.cpp, EnemyNearestTarget.cpp | [Following beam](PLAYER_SHOT_FOLLOW_BEAM_RECONSTRUCTION.md), [phase beam](PLAYER_SHOT_PHASE_BEAM_RECONSTRUCTION.md), [homing and EnemyHandle ownership](PLAYER_SHOT_HOMING_RECONSTRUCTION.md) |
| PlayerShot targeted sweep and integer Timer forwarding | PlayerShotTargetedSweep.cpp, PlayerShotSweepInterfaces.cpp, Timer.cpp, PlayerStorage.cpp, NativeParticleGridGroup.hpp | [Complete callback, Timer add/operator roles and direct particle Timer ownership](PLAYER_SHOT_TARGETED_SWEEP_RECONSTRUCTION.md) |
| WeaponStone creation, initialization and resource-owning destruction | WeaponStoneCreation.cpp, WeaponStoneInitialize.cpp, WeaponStoneLifetime.cpp, AnimationFileLoadForward.cpp | [Complete creation/destruction and EH graph](WEAPON_STONE_CREATION_LIFETIME_EXACT.md), [initialization protocol](WEAPON_STONE_INITIALIZATION_EXACT.md) |
| WeaponStone mesh update and task bridges | WeaponStoneProgressMesh.cpp, WeaponStoneTaskCallback.cpp, WeaponStoneProgressCallback.cpp | [Complete mesh update](WEAPON_STONE_PROGRESS_MESH_RECONSTRUCTION.md), [frame task bridge](WEAPON_STONE_TASK_CALLBACK_EXACT.md) |
| WeaponStone frame and Game bit-6 return | WeaponStoneUpdateMain.cpp, GameControllerFlag6.cpp, GameController.hpp | [Complete 1,018-byte state update and byte-return caller protocol](WEAPON_STONE_FRAME_EXACT.md) |
| WeaponStone requested selections and configuration | WeaponStoneConfiguration.cpp, WeaponFactory.hpp, WeaponStoneInfo.hpp, PlayerRecord.hpp, Weapon.hpp | [Complete delegates, typed factory table and Weapon release chain](WEAPON_STONE_CONFIGURATION_EXACT.md) |
| WeaponStone mesh and particle rings | WeaponStonePhaseEffect.cpp, WeaponStoneProgressEffect.cpp, MeshResourceAccess.cpp | [Complete 581/467-byte roots and canonical allocator ownership](WEAPON_STONE_EFFECT_INITIALIZERS_EXACT.md) |
| WeaponStone activation and stage reset | WeaponStoneActivation.cpp, WeaponStoneStageReset.cpp, WeaponStoneInfo.hpp, PlayerRecord.hpp, OverlayCounter.hpp, NativeCardFinishViews.hpp | [Complete enable, component mapping and 834-byte reset with scoped configuration tables](WEAPON_STONE_ACTIVATION_FRONTIER.md) |
| Shared task activation and Bullet enable | TaskInfo.cpp, TaskCallbackActivation.cpp, TaskInfo.hpp, Bullet.hpp | [One semantic body and physical owner, actual deleting fallback and all function slots](TASK_CALLBACK_ACTIVATION_EXACT.md) |
| Bullet controller creation and lifetime protocols | Bullet.hpp, BulletController.cpp, BulletInitialize.cpp, BulletCreation.cpp, BulletStageReset.cpp, BulletControllerLifetime.cpp, ShotMetadataVectorInstantiation.cpp | [Creation and class category](BULLET_CREATION_EXACT.md), [initialization and callbacks](BULLET_INITIALIZATION_EXACT.md), [reset and true array storage](BULLET_STAGE_RESET_EXACT.md), [lifetime and corrected shared-pointer ownership](BULLET_CONTROLLER_LIFETIME_EXACT.md) |
| Animation lifetime/parameters | Animation.hpp/cpp, AnimationFile.hpp/cpp, AnimationParameters.cpp | [Lifetime](EXACT_ANIMATION_LIFETIME_RECONSTRUCTION.md), [File/template arrays](ANIMATION_FILE_LIFETIME_RECONSTRUCTION.md), [PMR retirement](ANIMATION_PMR_RETIREMENT_RECONSTRUCTION.md), [descriptors/binding](ANIMATION_DESCRIPTOR_RECONSTRUCTION.md) |
| Animation pool allocation and recycled slot | AnimationPoolAllocate.cpp, AnimationRuntimeOwner.hpp, Animation.hpp, IntrusiveLink.hpp | [Complete original 298B Animation pool allocate/reuse boss exact](ANIMATION_POOL_ALLOCATE_298_EXACT_RECONSTRUCTION.md), typed natural +0x6000718 free-list and folded helper roles, huge Renderer lifetime remains separate |
| Direct Animation script loading and VM owner forwarding | AnimationFileScriptLoad.cpp, AnimationPoolUpdate.cpp, AnimationFile.hpp, AnimationRuntimeOwner.hpp | [338B native script load + 21B VM forward whole strict exact](ANIMATION_DIRECT_SCRIPT_359_EXACT_RECONSTRUCTION.md), two newly reconstructed native roots, giant Animation VM still NONEXACT |
| Animation traversal/templates | AnimationChildren.cpp, AnimationBinding.cpp, AnimationFile.hpp/cpp | [Children](ANIMATION_CHILDREN_RECONSTRUCTION.md), [binding](ANIMATION_BINDING_RECONSTRUCTION.md) |
| Animation frame/geometry/operands | AnimationUpdates.cpp, AnimationGeometry.cpp, AnimationOperands.cpp | [Updates](ANIMATION_UPDATE_RECONSTRUCTION.md), [geometry](ANIMATION_GEOMETRY_RECONSTRUCTION.md), [operands](ANIMATION_OPERAND_RECONSTRUCTION.md), [17 origin-reviewed exact gameplay methods](ANIMATION_FRAME_5527_EXACT_ORIGIN_AUDIT.md) |
| Animation callback protocol | AnimationCallback.hpp/cpp, Bullet.hpp, BulletStyle.hpp | [Callbacks](ANIMATION_CALLBACK_RECONSTRUCTION.md) |
| Whole native ECL/Bullet/Animation/Archive game-source origin audit | EclFileLoader.cpp, ConfigurationValue.cpp, PlayerStorage.cpp, BulletController.cpp, Card.cpp, Item.cpp, EnemyControllerConstruction.cpp, EclArguments.cpp, ScriptStackCopy.cpp, ShotMetadata.cpp, AnimationChildren.cpp, ArchiveLzssTree.cpp, Session.cpp, DamageQueryProtocol.cpp | [21 original 251–556B game methods, 6,836B whole strictly exact](ECL_BULLET_ANIMATION_6836_EXACT_ORIGIN_AUDIT.md), real 11,110B ECL runtime callers and 41,967B Enemy ECL parent still nonexact |
| ECL stack/runtime/manager/loader | ScriptStack*, EclRuntime*, EclManager*, EclLoader*, EclFileLoader* | [Whole tick](EXACT_ECL_TICK_RECONSTRUCTION.md), [call protocol](EXACT_ECL_CALL_RECONSTRUCTION.md), [buffers](ECL_BUFFER_RECONSTRUCTION.md) |
| Game exact Animation/ECL/Player/Item leaf and medium original methods | AnimationChildren.cpp, AnimationBinding.cpp, AnimationParameters.cpp, EclManagerAsync.cpp, Item.cpp, PlayerStorage.cpp, ScriptStack.cpp | [Seven original game-owned full strict methods /1,283 native bytes with authentic large-game original E8 caller graphs](GAME_PLAYER_ANIMATION_ECL_SEVEN_ORIGINAL_1283_EXACT_ORIGIN.md). Actual whole native sources preserved across seven affected-only canonical MSVC cold object rebuilds, 66/66 old units strict; the Player main parent is now [whole exact](PLAYER_MAIN3111_STRICT_EXACT.md), while the 12,140B Bullet and 41,967B Enemy parents remain NONEXACT. |
| Graphics, Player, Bullet, Item, replay, Progress and Archive game owner construction | Graphics.cpp, Player.cpp, PlayerRecord.cpp, Bullet.cpp, Item.cpp, ProgressStorage.cpp, ArchiveLzss.cpp, InputState.cpp, PbgFile.cpp | [Ten whole original authored game-owner functions (941–319B), 6,057 exact native bytes](GAME_OWNER_CONSTRUCTION_6057_EXACT_ORIGIN_AUDIT.md); original project-specific constructor/data/codec xrefs, no full-program link claim |
| Whole native Enemy / Motion game bosses | EnemyAnimation.cpp, EnemyState.cpp, EnemyVariables.cpp, EnemySpawnApplication.cpp, EnemyTick.cpp, MotionUpdates.cpp | [Ten original 416–967B whole Enemy/Motion methods, 7,204B native authored exact](ENEMY_MOTION_7204_EXACT_ORIGIN_AUDIT.md); original 41,967B Enemy ECL dispatcher still NONEXACT |
| Enemy movement/script/parameters | EnemyStateExecuteOpcode.cpp, EnemyStateMovementOpcode.cpp, EnemyStatePatternOpcode.cpp, EnemyStateControlOpcode.cpp, EnemyStateDynamicParameterOpcode.cpp, EnemyState*Opcode.cpp, Enemy*, Motion*, ShotMetadata*, Laser* | [Movement](EXACT_ENEMY_UPDATE_RECONSTRUCTION.md), [whole dispatcher](CORE_ENEMY_DISPATCH_LAYOUT.md), [702/703/711/713 natural-C++ Laser fragments](ENEMY_41967_LASER_702_703_711_713_SOURCE_FRONTIER.md), [609–612 queued-command fragment](ENEMY_41967_609_612_SHOT_COMMAND_SOURCE_FRONTIER.md), [700/701 queued-parameter fragment](ENEMY_41967_700_701_QUEUED_PARAMETERS_SOURCE_FRONTIER.md), [602–604 shared-parameter fragment](ENEMY_41967_602_604_SHARED_PARAMETERS_SOURCE_FRONTIER.md), [600/601 reset/fire fragment](ENEMY_41967_600_601_SHOT_FIRE_SOURCE_FRONTIER.md), [614 whole-record queue copy](ENEMY_41967_614_QUEUE_COPY_SOURCE_FRONTIER.md), [632 borrowed script pointer](ENEMY_41967_632_SCRIPT_POINTER_SOURCE_FRONTIER.md), [621 EnemyMeshOwner/RenderMesh lifecycle](ENEMY_41967_621_MESH_OPCODE_SOURCE_FRONTIER.md), [555 sound/AnimationFile spawn](ENEMY_41967_555_ANIMATION_SPAWN_SOURCE_FRONTIER.md), [553/554 controller setters](ENEMY_41967_553_554_CONTROLLER_SETTERS_SOURCE_FRONTIER.md), [temporaries](EXACT_ENEMY_TEMPORARY_RECONSTRUCTION.md) |
| Enemy rank destinations and script time | EnemyScriptAdvance.cpp, EclSelection.cpp, EclArguments.cpp | [Rank/control protocol](ENEMY_RANK_CONTROL_RECONSTRUCTION.md) |
| Front HUD frame, draw, score and enable | HudGauge.hpp/cpp, FrontCreation.cpp, FrontStageLoading.cpp, FrontStageRetirement.cpp, FrontScoreAdvance.cpp, FrontFrame.cpp, FrontFrameSupport.cpp, FrontDraw.cpp, FrontDrawSupport.cpp, FrontEnable.cpp | [Owner](FRONT_OWNER_RECONSTRUCTION.md), [frame](FRONT_FRAME_EXACT.md), [drawing](FRONT_DRAW_EXACT.md), [enable](FRONT_ENABLE_EXACT.md) |
| Text queue/resource owner | TextLine.hpp/cpp, FrontDrawSupport.cpp | [AsciiInf storage](ASCII_OWNER_RECONSTRUCTION.md), [accepted formatting interfaces](FRONT_DRAW_EXACT.md), [private enqueue/grouped-score candidates](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md) |
| Game creation, lifetime, loading and stage frames | GameControllerCreation.cpp, GameControllerLifetime.cpp, GameControllerLoading.cpp, GameControllerFrame.cpp, GameControllerStart.cpp | [Creation](GAME_CREATION_EXACT.md), [lifetime](GAME_CONTROLLER_LIFETIME_EXACT.md), [complete loading](GAME_LOADING_EXACT.md), [frame](GAME_FRAME_EXACT.md), [stage startup](GAME_STAGE_START_EXACT.md) |
| Dialogue initialization and ready state | DialogueText.hpp/cpp, HudGauge.hpp/cpp, AnimationHandle.hpp/cpp | [Whole Dialogue owner and callbacks](DIALOGUE_OWNER_RECONSTRUCTION.md) |
| Laser controller storage/context | LaserParameters.hpp/cpp, Context.hpp/cpp | [Dialogue cancellation receivers](DIALOGUE_OWNER_RECONSTRUCTION.md); [original 936B typed Laser parameter lifetime provenance](LASER_PARAMETERS_936_ORIGINAL_GAME_EXACT_ORIGIN.md) from 12,140B Bullet + 41,967B Enemy original commands, both giants still NONEXACT |
| Scheduler/observation/locking | FunctionChain*, IntrusiveLink*, LockRegistry*, DiagnosticAllocator* | [Scheduler](FUNCTION_CHAIN_CONTROLLER_RECONSTRUCTION.md), [allocation/release](FUNCTION_CHAIN_ALLOCATION_EXACT_RECONSTRUCTION.md), [iteration](CORE_ITERATION_EXACT_RECONSTRUCTION.md) |
| Whole collision geometry and polygon/ellipse sampling | RectangleCollisions.cpp, CollisionShapes.cpp, CollisionGeometry.hpp | [19 whole native exact authored functions, 13,360B](GEOMETRY_ORIGIN_13360_EXACT_RECONSTRUCTION.md), [original rectangle/segment protocol](EXACT_RECTANGLE_COLLISIONS_RECONSTRUCTION.md) |
| Player main frame and movement | PlayerMainFrame.cpp, PlayerMovement.cpp, Player.hpp | [3,111B main strict exact](PLAYER_MAIN3111_STRICT_EXACT.md), [555B movement strict exact](PLAYER_MOVEMENT555_STRICT_EXACT.md); preserve their separate C++20/C++14 profiles. |
| Player death transition | PlayerDeathProtocol.cpp | [Complete 663B transition and eleven exact dependencies](PLAYER_DEATH_STATE_RECONSTRUCTION.md), including Enemy flags, effect publication and record clamps. |
| Player seven-state frame and dependencies | PlayerStateFrame4043.cpp, PlayerStateNativeAccessors.cpp | [Complete 4,072B maintained contribution, NONEXACT](PLAYER_STATE4043_NATIVE_FRONTIER.md); [helper and return-ABI evidence](PLAYER_STATE_NATIVE_ACCESSORS_STRICT_EXACT.md). The Shot and death calls are independently bound. |
| Legacy compiler/STL shared_ptr ownership | ShotSharedPtrMoveLegacy.cpp, ShotMetadata.hpp, EclLoaderBuffer.cpp | [Complete original 63B `std::shared_ptr<EtamaArgInf>` move-assignment strict exact library unit](SHOT_SHARED_PTR_LEGACY_MOVE_63_EXACT_COMPILER_SUPPORT.md), 8B physical std::move/addressof alias no duplicate original credit; C++20 compatibility specialization isolated and excluded from authored game coverage; [original whole 46B shared_ptr<EtamaArgInf> move constructor and 54B _Ptr_base real STL source](BULLET_SHARED_PTR_LEGACY_CTOR_100_LIBRARY_EXACT.md), actual 12,140B Bullet game E8 caller and 63B existing exact parent E8, original code 100B library-excluded; one native source replay 3/3 exact |
| Bullet emitter complete original game boss and real old STL helpers | BulletEmitter.cpp, ShotSharedPtrMoveLegacy.cpp, Bullet.hpp, BulletStyle.hpp, ShotMetadata.hpp | [Entire 3,735B native Bullet emission boss now strict exact](BULLET_EMITTER_3735_3832_STRICT_EXACT_RECONSTRUCTION.md), including **3,832/3,832** whole compiler-code, original post-body NOP and 13+11 jump-table bytes, **129 independently anchored original E8/HIGHLOW relocations** and true 4.0f initial velocity scalar; one new source/provider strict 1/1 cold replay. Historical nonexact x87/order notes are superseded. Separate 12,140B Bullet command dispatcher still NONEXACT. |
| Bullet original **12,140B /2,490-x86** extended-command dispatcher | `src/Bullet.hpp`, `src/BulletRunExtendedCommands.cpp`; individually strict command/Animation child sources | **SOURCE-PRESENT, PARTIAL, NONEXACT parent**: 34/34 primary command IDs are now represented in natural C++; 31 gameplay handlers plus the three native shared no-op entries. The parent remains NONEXACT. No canonical whole-parent unit and zero 12,140B exact credit. Independently original-PE-verified **210 physical E8**, **208/210 canonical exact-callee occurrences**, other two compiler runtime, **34+8+11 real switch pointers /53 PE HIGHLOW**, plus 38 in-body HIGHLOW. [34/34 primary opcode C++ frontier](BULLET_12140_PARTIAL_CPP_DISPATCHER_FRONTIER.md), [command-13/18/24 branch closure](BULLET_12140_PRIMARY_OPCODE_34_OF_34_RESTORED.md), [command-9 style/Animation branch](BULLET_12140_COMMAND9_STYLE_ANIMATION_FRONTIER.md), [original 12,140B CFG](BULLET_12140_THREE_SWITCH_NATIVE_CFG_RECONSTRUCTION.md), [live original-call verifier](../scripts/verify-bullet-command-call-coverage.py), [latest exact Animation subtrees](ANIMATION_RETIRE_SUBTREE_362_EXACT_RECONSTRUCTION.md). |
| **Whole 3,159B quad-submit original game Boss** and 2,725B/1,163B renderer state Bosses | `src/AnimationQuadSubmit.cpp`, `src/AnimationQuadTextureStates.cpp`, `src/AnimationQuadBlendState.cpp`, `src/AnimationQuadSubmitOwner.hpp` | **All three game bodies whole strict exact**. Quad is 3,159B physical game code /3,180B genuine NOP+case table contribution, with 41 original E8 and 96 in-body +5 table HIGHLOW fields; real 20B standard `round(float)` wrapper is **library/exclude**. [Current whole quad proof](ANIMATION_QUAD_SUBMIT_3159_STRICT_EXACT.md), [library origin](ANIMATION_STD_ROUND_FLOAT_20_LIBRARY_EXACT.md), [texture](ANIMATION_QUAD_TEXTURE_STATES_2725_STRICT_EXACT.md), [blend](ANIMATION_QUAD_BLEND_STAGE_1163_STRICT_EXACT.md). Earlier 3,212B NONEXACT parent proposal is historical. |
| **5,993B Animation Draw dispatcher** | `src/AnimationDrawBoss.cpp`, `src/AnimationDrawModeOwner.hpp` | **SOURCE-PRESENT, NONEXACT**. The retained candidate is 5,977B/1,497 instructions with the native 0x204 frame. First-result stores are recovered; four register-source scalar reloads remain open. [Current C2 scorecard](ANIMATION_DRAW_BOSS_C2_DEBUG_TRACE.md#2026-11-27-current-parent-scorecard-after-first-result-local-recovery). |
| **Polygon Motion group and 827B dynamic source** | `src/AnimationPolygonMotionGroup233.cpp`, `src/NativePolygonSegmentSlot.hpp`, `src/AnimationPolygonPalette120.cpp`, `src/AnimationPolygonIteratorLeaves.cpp`, `src/AnimationPolygonDynamics827.cpp`, `src/AnimationPolygonMotionCall104.cpp`, `src/AnimationPolygonWidths8.cpp` | **233B group draw /296B group configuration /140B group tick /120B palette /47B registry wrapper all whole strict exact**. Seven original 19B–32B counted-range helpers strict exact with original authorship `unknown/review`. The **827B dynamics parent is now whole strict exact**; the **104B outline wrapper** remains SOURCE-PRESENT/NONEXACT. [827B strict proof](ANIMATION_POLYGON_DYNAMICS_827_STRICT_EXACT.md), [strict group](ANIMATION_POLYGON_MOTION_GROUP_233_23_19_STRICT_EXACT.md), [104B frontier](ANIMATION_POLYGON_MOTION_CALLERS_76_104_FRONTIER.md). |
| Bullet command-11 whole source and typed polar link alias | BulletCommand11.cpp, MotionMath.cpp, Bullet.hpp | [Complete 1,404B original strict exact command-11 boss and shared 89B polar](BULLET_COMMAND11_1404_EXACT_RECONSTRUCTION.md); 12,140B parent remains open |
| Gameplay ownership/damage | Player*, Bomb*, Bullet*, Item*, Context*, Session*, Damage*, HitCtrlInf* | [Player/SHT](PLAYER_SHT_RECONSTRUCTION.md), [Bomb](BOMB_OWNER_RECONSTRUCTION.md), [Item](ITEM_OWNER_RECONSTRUCTION.md), [damage](DAMAGE_QUERY_PROTOCOL_RECONSTRUCTION.md), [Region allocation/ownership](DAMAGE_REGION_ALLOCATION_EXACT_RECONSTRUCTION.md), [four exact Player-frame effects/Enemy leafs](PLAYER_FRAME_LEAF_120_EXACT_RECONSTRUCTION.md) |
| Archive/File/resource I/O | ArchiveLzssEncode.cpp, ArchiveLzss.cpp, Archive*, PbgFile*, GameFileIo*, GameResourceIo* | [Complete original 1,036B LZSS compressor strict exact](ARCHIVE_LZSS_COMPRESS_1036_EXACT_RECONSTRUCTION.md), paired 706B decoder; [resource graph](ARCHIVE_RESOURCE_EXACT_RECONSTRUCTION.md), [historical write frontier](ARCHIVE_WRITE_RECONSTRUCTION.md) |
| Progress persistence | Progress*, SecureCrt.hpp | [File protocol](PROGRESS_FILE_EXACT_RECONSTRUCTION.md), [loading/lifetime](PROGRESS_LOAD_LIFETIME_EXACT_RECONSTRUCTION.md), [parser](PROGRESS_FILE_PARSE_RECONSTRUCTION.md) |
| Graphics/mesh/sound | Graphics*, RenderMesh*, MeshResourceAccess*, SoundInf.hpp, SoundLoading.cpp | [Texture formats/accessors](ANIMATION_TEXTURE_FORMAT_RECONSTRUCTION.md), [mesh](RENDER_MESH_RECONSTRUCTION.md), [mesh flags](MESH_FLAGS_EXACT_RECONSTRUCTION.md), [sound](SOUND_PROTOCOL_RECONSTRUCTION.md) |
| Shared math/time/random | Vector*, Angle*, Timer*, ClockScalar*, Interpolation*, GameRandom* | [Interpolation](EXACT_INTERPOLATION_RECONSTRUCTION.md), [random/locks](EXACT_LOCK_RANDOM_RECONSTRUCTION.md), [ten whole native game interpolation exact bodies](INTERPOLATION_BOSSES_8571_EXACT_ORIGIN_AUDIT.md); [seven complete 199B original Bullet Vector3/Float interpolation tangent and Timer methods, 114-object 542-old-unit strict closure](BULLET_199_INTERPOLATION_TANGENT_TIMER_EXACT.md) |
| Input device frame and owner | InputDeviceFrame.cpp, InputState.hpp/cpp, InputInf.hpp/cpp | [Whole native 3,490B polling boss strict exact](INPUT_DEVICE_POLL_3490_EXACT_RECONSTRUCTION.md), [device construction](INPUT_DEVICE_BUTTON_CTORS_442_EXACT_RECONSTRUCTION.md) |
| Platform/UI/value components | Window*, Input*, Cursor*, text/flags/record owners | [Reference evidence index](EVIDENCE_INDEX.md) |

Bullet type/color accessors and its script callback currently share
AnimationCallback.cpp. OverlayCounter::add_reward lives in Item.cpp and uses the
real Item controller. These are actual maintained definitions, not undefined
fixture interfaces. AnimationEntryCallback describes the observed VM-entry hook;
the former Hit label had no evidence for a collision trigger.

## Authoritative ledgers

| File | Records |
| --- | --- |
| config/functions.csv | Provisional target boundaries and reviewed status |
| config/function-origins.csv | Authored/compiler/library classification |
| config/reccmp-functions.csv | Unique physical source mappings |
| config/implemented.csv | Source-presence list |
| config/matches.csv | Confirmed authored exact functions |
| config/match-units.toml | Complete physical units, source/object/profile/symbol/extents/anchors |
| config/reference-function-reviews.csv | Hash-bound reference implementation decisions |

Read these ledgers rather than inferring coverage from file names or a header's
method declarations. An accepted caller may call an independently anchored,
undefined dependency. A folded implementation can explain several semantic
roles without duplicate physical credit. Runtime/library units do not silently
become authored exact functions.

The current handoff and generated progress separate physical strict units,
mapped whole nonexact functions and authored coverage. Private diagnostic/support probes
are not production admission. AnimationFile::clear is now maintained in
AnimationFileClear284.cpp and has a complete canonical unit.
The complete [922B AnimationFile spawn producer](ANIMATION_FILE_SPAWN_922_STRICT_EXACT.md) is now source-present and strict exact. The five existing MeshResourceAccess helper
origins are reviewed in [the resource audit](MESH_RESOURCE_ORIGIN_AUDIT.md).
EnemyMesh.cpp owns nested mesh retirement and typed scalar release;
MeshInterfaces.cpp owns EnemyMeshOwner value allocation and emits the defaulted
constructor. See [ownership](ENEMY_MESH_LIFETIME_RECONSTRUCTION.md) and
[allocation evidence](ENEMY_MESH_ALLOCATION_EXACT_RECONSTRUCTION.md).
MeshResourceAccess.cpp owns the parameterized RenderMesh scalar factory under its
verified C++17 profile; see [allocation evidence](MESH_ALLOCATION_EXACT_RECONSTRUCTION.md).
Graphics accessors fold to existing physical units without duplicate credit.
The actual File destructor also emits complete SDK string-retirement units;
their library/compiler origins remain separate from authored exact coverage.
Do not use stubs or forced unresolved linkage to claim a whole-program product.

PbgFileAllocation.cpp owns the scalar Pbg::File factory under its verified local
profile without /EHsc; PbgFile.cpp retains the File/IFile methods and destructor
EH profile. Archive, Progress, Player SHT and DamageQuery fixtures link this provider. See
[allocation profile and admission](PBG_FILE_ALLOCATION_PROFILE.md).

EclRuntimeLifetime.cpp owns both Runtime and asynchronous-node scalar factories.
IntrusiveLink.hpp exposes the same five-pointer protocol through a public class
declaration; native layout and noexcept construction are preserved. The complete
ECL fixture uses production node allocation. See
[node allocation](ECL_NODE_ALLOCATION_EXACT_RECONSTRUCTION.md).

Animation.hpp declares the actual 65,536-record AnimationPool; Animation.cpp owns
its construction, defaulted destruction and the shared slot lifetime. The full
owner fixture uses real geometry/callback retirement. See
[pool lifetime](ANIMATION_POOL_LIFETIME_RECONSTRUCTION.md).

GameRandomStream.cpp owns the complete raw uint16 sampler alongside next/seed.
It advances the engine under the same real mutex and bypasses modulus division.
The Enemy movement opcode candidate remains private whole-root source work;
it is not an implemented production dispatcher or a separate exact unit. See
[movement source frontier](ENEMY_DISPATCH_MOVEMENT_RECONSTRUCTION.md).
EnemyInitialization.cpp owns the complete phase/timeout producers; EnemyState.hpp
retains implicit member defaults for life/time and both complete name arrays.
The original private constructor guess is superseded by independent evidence
from value construction and complete strict replay. See
[phase protocol](ENEMY_PHASE_PRODUCER_INVESTIGATION.md).
Session.cpp owns the field70 predicate and mutating field1F4 queries;
PlayerRecord.cpp owns the wrapping fieldDC/E0 updates. These support four more
paths in the same private whole-dispatcher draft. See
[state opcode frontier](ENEMY_DISPATCH_STATE_RECONSTRUCTION.md) for source and
fixture boundaries; the production dispatcher remains undefined.
EnemyPattern.cpp owns the count/kind/duration/radius operations; ItemSpawn.cpp
owns the complete drop and scatter protocols alongside the real Item producer.
Enemy.cpp owns the actual entity flag query. Seven complete dependencies are
strict exact; the full scatter source remains 628/native630 and nonexact. The
same private dispatcher draft includes all nine observed callers. See
[drop protocol](ENEMY_DROP_PROTOCOL_RECONSTRUCTION.md).
EnemyData.cpp owns checked selected-slot publication, scalar handle assignment
and the Data flag-bit write; EnemyHealth.cpp owns raw-health reads and scaled
writes. The current private dispatcher also includes life, boss, bounds and
timer paths. Scalar-return and checked-helper emission remain separate open
boundaries. See [health and boss state](ENEMY_HEALTH_BOSS_STATE_RECONSTRUCTION.md).
Card.cpp owns three complete flag requests/writes; EnemyHealth.cpp owns scaled
mode selection. CardStartSpell1896.cpp and CardFinishSpell602.cpp own the complete
[1,896B start](CARD_START1896_STRICT_EXACT.md) and
[602B finish](CARD_FINISH_602_STRICT_EXACT.md) bodies, both strict exact. Ten more private dispatcher
paths preserve decoding, live metadata and post-call health/Timer sequencing.
See [Card caller protocol](ENEMY_CARD_STATE_RECONSTRUCTION.md).

## Build freshness and local products

Use scripts/repo-python, the compile wrapper and recorded per-source profiles.
Canonical products and their receipts are ignored build artifacts; their current
paths come from match-units.toml. Shared source/header changes require affected
fresh compilation and strict replay. Retain current canonical products and useful, hard-to-reproduce
compiler contexts; retire obsolete snapshots and rebuildable products as
described in [the workflow](RE_WORKFLOW.md). See [oracles](ORACLES.md) and
[build/matching](BUILD_MATCHING.md).

EnemySpawning.cpp owns four complete Controller clear variants over the real
observer list; EnemyState.cpp owns the bit30 query. Enemy.hpp declares the genuine
whole defeat boundary. EnemySpawnApplication.cpp now maintains its complete
accepted source and independently replayed EH code/data. Six integrated clear,
selection and return paths extend the same private whole-root candidate; see
[clear protocol](ENEMY_CLEAR_PROTOCOL_RECONSTRUCTION.md).

EnemyController.hpp now uses the native normalized Angle at +128. Enemy.cpp
forwards animation-file lookup through the actual Context/Controller, whose full
resource dispatcher remains undefined. ItemResourceOwners.hpp separates the
identified file pointers from scalar cursor words; ItemLifecycleAccess.cpp owns
the complete effect-handle selection and tagged publication protocol. See
[defeat resources](ENEMY_DEFEAT_RESOURCE_RECONSTRUCTION.md).

WeaponStoneInfo.hpp declares the independently identified 0xB4 StoneEnemyController;
WeaponStoneInfo.cpp owns its construction, byte getter and process-slot access.
StoneEnemyRecord.hpp/.cpp define the 0x34 list record, strict-exact constructor,
exact DiagnosticAllocator factory and exact controller append/initializer wrapper;
the 1,847-byte UI initializer and resource retirement remain open.
Player.cpp, PlayerStorage.cpp, PlayerRecord.cpp and GeometryMetrics.cpp own the
remaining maintained defeat dependencies. The ten complete roots and three SDK
callback helpers are strict exact. PlayerFeedback's actual counter getter reads
+38 and folds to the existing physical duration-getter unit without duplicate
credit. The list constructor and SDK callback invocation retain separate emission
differences. See [whole defeat acceptance](ENEMY_DEFEAT_RECONSTRUCTION.md).

PlayerStorage.cpp owns the actual Timer-backed Feedback operations; the complete
update remains 114/native115 and nonexact. PlayerRecord.cpp owns all four reward
channels and the complete dispatcher/table. EclSelection.cpp owns indexed loader
selection, cached Manager routing and the direct index setter. The integrated
defeat fixture uses these actual bodies and the maintained ECL reset, with
remaining VM/resource calls explicitly captured. See
[defeat state protocols](ENEMY_DEFEAT_STATE_RECONSTRUCTION.md).

- [Enemy opcode 551 Fog and typed StageResource owner](ENEMY_41967_551_FOG_SOURCE_FRONTIER.md)
- [Enemy opcodes 514/521 phase and borrowed timeout-name fragments](ENEMY_41967_514_521_PHASE_SOURCE_FRONTIER.md)
- [Enemy opcode 549 intrusive membership query](ENEMY_41967_549_MEMBERSHIP_SOURCE_FRONTIER.md)
- [EnemyState / Enemy / EclRuntime argument forwarding boundary](ENEMY_ARGUMENT_FORWARDING_BOUNDARY.md)
- [Enemy shared Card Spell Start opcodes 522/528/531/532/533](ENEMY_41967_522_528_531_532_533_CARD_START_SOURCE_FRONTIER.md)
- [ASCII text renderer and unsigned-length correction table](ASCII_TEXT_RENDER578_NATIVE_FRONTIER.md)

- `src/CardTextPayloadNative.cpp` — original Card text capture constructors, copy/move/destructor and the exact 108B PMR string move constructor (`card_pmr_string_move_108`).

- `src/CardStartSpell1896.cpp` — original Card `std::function` callable constructor (102B), `_Reset` (65B), 7B callable predicate, and 1,896B `Card::start_spell` source candidate.

- `src/CardTextCallback111.cpp` — original nested `NativeCardTickCallback` std::function constructor (102B), `_Reset` (90B), 53B erased-target constructor, six-method `_Func_impl_no_alloc` vtable, 14B invoke bridge, 34B callback operator and 22B event-4 wrapper, in addition to the 111B Card text callback.

The shared original 66B `IntrusiveList<T>::prepend` boundary at `0x0044A6B0` is mapped to the natural template owner in `IntrusiveLink.hpp`; its 15 callers and remaining two-byte CMP operand-order codegen difference are tracked in [the focused frontier](INTRUSIVE_LIST_PREPEND_66_SHARED_CALLER_FRONTIER.md). It is reconstructed, not strict exact.

| Enemy ECL opcode dispatch root | EnemyStateExecuteOpcode.cpp, EnemyStateMovementOpcode.cpp, EnemyStatePatternOpcode.cpp, EnemyStateControlOpcode.cpp, EnemyStateDynamicParameterOpcode.cpp, EnemyState*Opcode.cpp | [41,967B partial whole-root C++ source frontier](ENEMY_STATE_EXECUTE_OPCODE_41967_PARTIAL_SOURCE_FRONTIER.md), [506–510/556/567/568/572 Pattern cases](ENEMY_41967_PATTERN_506_510_556_567_568_572_SOURCE_FRONTIER.md), [500–559/566 bounds/health/controller cases](ENEMY_41967_CONTROL_500_559_HEALTH_SELECTION_SOURCE_FRONTIER.md), [529/530/570/571 indexed parameter copies](ENEMY_41967_DYNAMIC_PARAMETER_529_530_570_571_SOURCE_FRONTIER.md); movement 400–448 and selected independently reconstructed opcode families wired; full native root NONEXACT |
