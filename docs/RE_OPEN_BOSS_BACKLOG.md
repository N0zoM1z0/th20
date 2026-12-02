# TH20 — open native reconstruction Bosses and source frontiers

This is a working priority map; the [current handoff](RE_HANDOFF.md) selects
the next bounded task. Historical measurements retain their evidence dates;
original native addresses/sizes and status are corroborated against
`config/functions.csv` and the original PE evidence named below.
For authoritative admission status, consult `config/match-units.toml`,
`config/matches.csv` and the [short handoff](RE_HANDOFF.md). A game
function is **not exact** merely because its caller or all children
are exact. Historical proof documents preserve their original
source/byte mismatches; some old status prose predates later commits.

## A. Major source-present, still NONEXACT game functions

Game loading is closed: [the complete 4,119-byte body and 4,152-byte owned
contribution](GAME_LOADING_EXACT.md) have canonical exact proof. Front frame,
drawing and enable are also accepted. The
[Ascii queue/score roots](ASCII_SCORE_QUEUE_EXACT.md) are accepted;
the [deeper SDK copy-chain frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md)
remains private and nonexact.

PlayerShot's frame/bounds, following/phase/homing/sweep/cancellation callbacks,
[seven motion callbacks](PLAYER_SHOT_MOTION_CALLBACK_FRONTIER.md) and the
[growing beam](PLAYER_SHOT_GROWING_BEAM_RECONSTRUCTION.md) are
accepted, along with [continuous, explosion and visual hits](PLAYER_SHOT_SECONDARY_HIT_RECONSTRUCTION.md),
[effect hit and damage completion](PLAYER_SHOT_EFFECT_HIT_RECONSTRUCTION.md)
and the [853-byte controller update](PLAYER_SHOT_CONTROLLER_RECONSTRUCTION.md#the-853-byte-controller-update).
The [2,949-byte initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md) retains a
private NONEXACT candidate and needs independent table identities. The
[1,652-byte hit callback](PLAYER_SHOT_BEAM_HIT_FRONTIER.md) now has a complete
private byte/relocation proof. Canonical validation was interrupted for the
requested handoff; the full candidate and partial build cache are preserved,
and public source is restored. Publication and acceptance remain pending.

The [2,227B GDI text core](GLYPH_TEXT_CORE2227_STRICT_EXACT.md) and
[2,245B glyph compositor](GLYPH_MASK_COMPOSITE2245_STRICT_EXACT.md) are now
whole exact. The [151B insertion and allocator construction](GLYPH_QUEUE_FORWARDING_STRICT_EXACT.md)
are now exact as support code; the separate 35B offset wrapper remains open.

The former **508B/511B Renderer list-update pair is no longer open**:
[CORE/RECON-1110 whole native strict exact proof](ANIMATION_RENDERER_LIST_508_511_STRICT_EXACT.md)
recovered the original `/sdl` class-key preclear, with **82/82** prior
strict units preserved. Keep the original 40B list constructor and 42B reset
on their *separate* NONEXACT helper backlog; they were not credited here.
A [bounded 40B constructor double-tail probe](ANIMATION_RENDERER_LIST_HELPERS_40_42_NATIVE_FRONTIER.md)
now reproduces all 40 original code bytes in length/16 i386 instructions,
34/36 ordinary bytes, original folded E8; two ModRM bytes and the reason
for the same-address duplicate tail write remain open and are **not**
canonically accepted.

| Original physical Boss | What is recovered; genuine next work |
| --- | --- |
| **Animation main Draw** `0x00443880`, **5,993B/1,501 native i386** | `src/AnimationDrawBoss.cpp` retains all 123 ordered E8 roles and both switch-table partitions. Current retained build: **5,977B/1,497**, native **0x204 frame**, **84/123** physical E8 sites and **23/32** HIGHLOW site/target pairs. The first-result stores and frame discrepancy are closed. Four scalar register-source reloads remain, accounting for the 16B deficit. [Current C2 scorecard and source proof](ANIMATION_DRAW_BOSS_C2_DEBUG_TRACE.md#2026-11-27-current-parent-scorecard-after-first-result-local-recovery). **NONEXACT**, zero parent exact credit. |
| **Renderer ANM resource group decoder** `0x0044EBF0`, **336B/83-i386** | `src/AnimationFileGroupParse336.cpp` now leaves the actual reader-size output uninitialized, as in native code. The earlier 336B candidate zeroed the wrong slot: native entry zero is at `[ebp-0x120]`, output is `[ebp-0x10C]`. Current candidate **326B/82**, with all six call/eight data roles and the remaining instruction/branch protocol preserved; the unmatched 10B zero store and four-byte frame allocation remain open. No inert local is added. The 1,022B loader and 269B preloader retain their exact evidence. [Native slot and source proof](ANIMATION_FILE_GROUP336_NATIVE_FRONTIER.md). |
| **ASCII text render and submit** `0x0044B020` **578B**, `0x0044FFF0` **294B** | `src/AsciiTextRender578.cpp` and `src/AsciiTextSubmit294.cpp` remain NONEXACT. The 578B renderer's 574B candidate has five SSE operand-byte differences; the 294B submit's 292B candidate lacks two original compiler NOPs after cleanup. Owned submit EH code and metadata are independently exact. [578B conversion controls](ASCII_TEXT_RENDER578_CONVERSION_CONTROLS.md), [294B cleanup controls](ASCII_TEXT_SUBMIT294_CLEANUP_CONTROLS.md). |
| **Centered narrow Renderer text** `0x0044ADD0` **586B/140-i386** | `src/AnimationRendererCenteredText586.cpp` remains NONEXACT. Native order is advance → strlen → length conversion → quarter span → sprite half → subtraction. Keep the real narrow-character ABI; neither the 582B typed-length control nor the same-length reordered formula restores that sequence. [Current expression-order controls](ANIMATION_RENDERER_CENTERED_TEXT_586_NATIVE_FRONTIER.md#2026-11-26-expression-order-controls-after-the-narrow-abi-correction), [narrow CRT proof and separately exact 417B caller](RENDERER_TEXT_NARROW_CRT_ABI.md). |
| **200-particle virtual grid update** `0x0045C360`, **2,884B/768-i386** | The complete maintained body is **2,888B/770**, with the native **0x19C frame**, **99/99 signature-checked E8 destinations**, **25 data roles**, **6/99** physical E8 sites and total displacement delta **430**. The postfix `Timer::operator++(int)` ABI is corrected; the old 2,875B prefix candidate matched only 98/99 actual destinations. Four-byte local-slot displacement and x87/SSE materialization remain open. [Current source/native frontier](ANIMATION_PARTICLE_GRID_UPDATE_2884_TYPED_OWNER_SOURCE_FRONTIER.md), [Timer/lifetime proof](ANIMATION_PARTICLE_GRID_UPDATE_2884_ESI_POLAR_LIFETIME_CONVERGENCE.md). **SOURCE-PRESENT/NONEXACT**; exact child methods do not establish parent exactness. |
| **Enemy mesh lifetime** `0x004A4190`, **1,649B** | `src/EnemyMesh.cpp` has reconstructed behavior but is not whole strict exact. [Original work](ENEMY_MESH_LIFETIME_RECONSTRUCTION.md). |
| **Window D3D9 reset-state Boss** 0x0041A2C0, **1,954B/507-i386** | Maintained source is 1,911B/499-i386 with all 43 game E8 roles and 47 PE data-target roles in order, but the original GS-cookie/stack lifetime remains unmatched; NONEXACT. [Full source frontier](WINDOW_DEVICE_RESET_STATES_BOSS1954_FULL_SOURCE_FRONTIER.md). |

## B. Very large native dispatcher Bosses still NONEXACT

- **Bullet extended command** `0x0047DCF0`, **12,140B**. The natural-C++ source
  in `src/BulletRunExtendedCommands.cpp` now represents all **34/34 primary
  command IDs** (31 gameplay handlers plus three shared no-op entries); the
  12,140B parent remains NONEXACT. Commands 4/9/13/18/24/27 cover the nested
  subtype/style switches, Bullet pattern fire, angle/speed transition, Enemy
  creation and both Laser lifetimes. The next frontier is whole-parent
  ABI/SEH/stack/codegen convergence and the separate 41,967B Enemy ECL dispatcher.
  Preserve original branch/table boundaries; see the
  [34/34 primary source frontier](BULLET_12140_PARTIAL_CPP_DISPATCHER_FRONTIER.md),
  [complex branch closure](BULLET_12140_PRIMARY_OPCODE_34_OF_34_RESTORED.md),
  [command-9 call proof](BULLET_12140_COMMAND9_STYLE_ANIMATION_FRONTIER.md), and
  [original command coverage verifier](../scripts/verify-bullet-command-call-coverage.py).
- **Enemy ECL opcode dispatcher** at 0x0048C010, **41,967B**. CORE/RECON-1196–1199/1210–1215/1245–1269
  maintain the partial natural-C++ root entry and wire the complete 400–448 movement
  family, nine Pattern cases, 21 bounds/health/controller/state cases, five controller
  selection/clear cases, six timer/mode/runtime-time cases, five Card/health cases,
  front sound/gauge/title cases 516/519/527/534/548, laser reset 539,
  membership 549, fog 551, controller setters 553/554, animation/sound Boss
  555, bit flag 552, selected-position Boss 324, script-control cases
  800/801/802, reserved selector 569, global-owner opcodes
  524/575, StageResource selection/callback opcodes 622–626/631, four indexed parameter-copy cases and the
  independently maintained opcode fragments. The focused root host now executes
  the production 549/551/553/554/555 helpers, with real controller setter
  leaves, Context-retarget/operand-failure tests and full BulletController
  owner-image checks. It also executes 800/801/802 script-control paths with
  real EclManager reset/select, EnemyPhase filtering and VM XY destination
  checks; selector/call maps for 324/549/551/553/554/555/800/801/802 are checked.
  The 328B `SoundInf::enqueue` dependency
  is now whole strict exact (all 15 relocations). CORE/RECON-1245 also fixes
  the shared scalar allocator's unconditional destroy_at call for trivial
  intrusive nodes; 130/130 affected units pass across 17 source-scoped objects.
  The 1,457B shared shot-command branch 609/610/611/612 is now also executed
  by the root host using the real writable-shot COW selector and PMR vector;
  all four explicit/cursor and base/extended variants plus partial-write
  exception behavior are covered. The native 29-E8 map and 26-call COFF
  helper order are checked (CORE/RECON-1246).
  The four large Laser cases 702/703/711/713 are now also executed in the
  root host using real parameter lifetimes, writable-shot COW and late Context
  selection; the factory remains a capture-only test boundary. Their 2,699B /
  607-head / 62-E8 native maps and 47 ordered COFF relocations are checked
  (CORE/RECON-1247).
  The 572B opcode-614 queue-copy branch is now also executed in the root
  host with the real PMR forward_list and exact 119B typed record assignment.
  Full record/shared metadata ownership, self-copy, both growth paths and
  second-operand exception-before-mutation are covered; the original
  572B/129-head/19-E8 case and ordered COFF calls are verified. The assignment
  leaf replays 1/1 exact (CORE/RECON-1249).
  The 175B opcode-616 paired radial cancellation branch is now executed in
  the root host with the real 320B BulletController and 288B LaserController
  cancel_near Bosses. Tests cover live Enemy position aliasing during Bullet
  traversal, Context retargeting before the Laser phase, Bullet/Laser state
  filters, virtual circle-cancel arguments and radius exception-before-effects.
  Bullet::cancel and concrete Laser::cancel_circle remain explicit leaf test
  boundaries; the 47-unit COFF / 111-source ASan/UBSan root verifier passes
  (CORE/RECON-1254).
  The 627/628 pair each restore a separate 182B capped radial-cancellation
  branch and now execute the complete 401B BulletController::cancel_near_limited
  Boss plus 288B LaserController::cancel_near Boss. The native 99,999 limit,
  effects/mode arguments, live Context/position retargeting, Bullet state/field
  filters, effect-bit reset and radius exception-before-side-effects are
  checked under ASan/UBSan; both 7-E8 maps are pinned (CORE/RECON-1255).
  Opcode 632's 252B borrowed script-pointer branch now executes the production
  helper with both integer indexes before real writable metadata COW, PMR
  command-vector growth and the borrowed EclInstruction+0x1C payload pointer.
  Shared-owner preservation, old command data and second-index exception
  before COW/growth are tested; its 10-E8 map and ordered COFF relocations are
  checked (CORE/RECON-1256).
  The 622–626/631 StageResource cluster is now routed through the production
  root helper. Opcode 622 calls the whole 133B `StageResourceOwner::select_record`
  leaf, which strictly replays all 132 ordinary bytes plus its Timer assignment
  relocation; its variable-stride records, negative sentinel and miss-preserving
  Timer/offset behavior are host-tested. Opcode 623 captures the Context
  EnemyController before the operand and calls the real bit-0 setter. 624/631
  install the two original Bullet callback targets; 625/626 read the separate
  overlapping zero-table views. The six native case blocks total 337B/64
  instruction heads/9 ordered E8 calls. StageResource subsystem ownership is
  established but original source origin remains unknown (CORE/RECON-1269).
  The 653B `EnemyState::spawn_from_opcode()` Boss at `0x00496FB0` is now
  whole-function strict exact: all 577 ordinary bytes and 19 original
  relocation destinations match. Both float-default call sites preserve the
  native outgoing stack-slot/load order through an identity C++ cast; no asm
  or padding is used. Source origin remains unknown (CORE/RECON-1263).
  Opcode 629 now dispatches through its original three-entry member callback
  table to two complete natural-C++ EnemyState callback Bosses. The 758B
  rotated-animation rectangle body and 291B all-active-Bullet reset body now
  strictly replay all 59 original relocations and all 813 ordinary bytes; the
  rectangle's separate 10B INT3 alignment tail is not source credit. Real
  AnimationHandle resolution, geometry, Bullet intrusive traversal, Timer,
  color, field and Player setters remain exercised; original 6.0f/10.0f
  globals, callback table and all 51 E8 call sites are pinned (CORE/RECON-1262).
  Opcode 630 now awards score through the real Session owner and enqueues the
  popup through Context+0x1C and the strict-exact 255B ItemRewardPopupQueue
  Boss. Native 109B/24-instruction/5-E8 case, -1 marker, live Enemy position,
  Context retarget and operand exception are tested (CORE/RECON-1261).
  The 39B Bullet::set_timer_4d8 wrapper is independently strict exact, with
  all 35 non-relocation bytes and its single Timer::operator=(float) REL32
  checked against the original PE (CORE/RECON-1260).
  The 203B opcode-617 Player-relative angle branch is now executed in the
  root host with real Player construction, Context::player and
  Player::position_ref leaves, existing atan2 and float-destination writeback.
  Two independent live Player lookups preserve Context retargeting between VM
  operands; direct atan2(0,0)==0 behavior and second-operand exception
  preservation pass under ASan/UBSan. Context/DamageQueryProtocol affected
  replay passes 17/17. The shared 17B +4 getter is not double-credited
  (CORE/RECON-1253).
  The 243B opcode-618 shared queued-polar case is now executed in the root
  host using the real ensure-only shared_shot, pair extraction, Vector3
  constructor and polar leaf. Argument order, XY-only publication, shared
  metadata ownership and second-float exception-before-growth pass the native
  branch verifier and ASan/UBSan root host (CORE/RECON-1252).
  The 250B opcode-620 shared queued-vector case is now executed in the root
  host with the real ensure-only shared_shot selector and std::pair access.
  The -990.0f threshold, COMISS/JBE NaN path, shared metadata ownership and
  second-operand exception order are tested; the 48-unit COFF/root-host
  verifier passes (CORE/RECON-1251).
  The 148B opcode-619 writable metadata radial-offset branch is now executed
  through the production helper and real writable_shot COW selector. Ordered
  pair extraction, float operand 1 after COW, radial field_00 writeback and
  exception-after-clone/before-store are checked against the original
  148B/35-instruction/7-E8 case.
  The 163B opcode-633 queued-record decrement is also executed through the
  production helper. Its six-call native map, writable-shot COW, pair
  extraction, wrapping uint32 decrement, signed high-bit clamp and
  selector-exception-before-COW are checked under ASan/UBSan. The 48-unit
  locked-profile COFF / 112-source root verifier passes for both cases.
  The 346B opcode-621 mesh lifecycle is now also executed in the root host
  with real allocator templates and EnemyMeshOwner release; zero/negative/
  positive radius and operand-exception order are covered. RenderMesh
  ctor/dtor and allocator startup remain host fixtures. The int32 view cast
  binds the existing exact 213B MeshResourceAccess specialization. EnemyMesh
  7/7, MeshInterfaces 10/10 and MeshResourceAccess 8/8 affected replays pass
  (CORE/RECON-1248).
  The 196B opcode-712 rectangle-cancel branch is now executed in the root
  host through its production helper and the real 707B rectangle-cancel Boss.
  Rotated geometry, states 1/2, state/field gates, the second 384x448 viewport
  filter and second-float exception order are covered. Opcode 518 also uses
  the real 242B BulletController cancel-all and 19B active-list methods. The
  456B AnimationPoolOwner resolver and 662B Bullet::cancel remain host
  boundaries. BulletRectangleCancellation 1/1, RectangleCollisions 12/12,
  BulletCollisionHandle 2/2, AnimationGeometry 6/6 and BulletCancellation
  2/2 affected exact replays pass (CORE/RECON-1250).
  The 626B FrontInf command parent is
  still 622/626 and the 156B Dialogue allocator remains NONEXACT. The root remains
  incomplete/NONEXACT; continue restoring the other inline case families and converge
  the complete original 41,967B body, stack, calls and switch data.
- **Animation VM update** `0x0042B5D0`, **39,470B**. The complete 161-opcode
  semantic C++ body is now source-present in `src/AnimationUpdate39470.cpp`;
  the typed `AnmInstruction` header/variable-operand model preserves all 505
  original call targets. Current 39,764B COFF candidate remains NONEXACT
  (19/505 E8 offsets coincide, first fourteen consecutive sites aligned; aggregate
  E8 offset distance 53,958; no exact parent credit). Continue converging the whole-body instruction, relocation
  and stack layout, not just the leaves.
  [Native VM report](ANIMATION_UPDATE_VM_RECONSTRUCTION.md).

## C. Smaller outstanding ABI and ownership frontiers

- **Player state-frame bindings** at `0x004F7430`: the complete maintained 4,072B contribution matches ordinary bytes, but independent relocation bindings, especially the zero-vector anchor, remain open. The 4,043B code body is source-present/authored and NONEXACT. Thirteen physical dependencies now replay exact. [Native scope and next evidence](PLAYER_STATE4043_NATIVE_FRONTIER.md).

These should be addressed *alongside* major Bosses, not instead of them.

- The **104B polygon draw wrapper** has an original saved-ESI lifetime
  mismatch despite surrounding 233B/827B/1,204B exact parents.
  [Scoped proof](ANIMATION_POLYGON_MOTION_CALLERS_76_104_FRONTIER.md).
- **Three separate 75B Vector2 array constructors** retain a
  `struct`/`class`/`noexcept` and shared-header ABI issue; changing
  the global declaration affects a huge existing exact include closure.
  [Whole original evidence](ANIMATION_VECTOR2_ARRAY_60_64_61_NOEXCEPT_FRONTIER.md).
- **35B PMR glyph offset vector insertion**, 108B/488B growth and
  original 158B glyph task-node constructor differ under modern STL.
  Preserve genuine PMR allocator/ownership behavior.
  [35B](GLYPH_MASK_EMPLACE35_NATIVE_FRONTIER.md),
  [growth](GLYPH_OFFSET_PMR_FIVE_PARENTS_NATIVE_FRONTIER.md),
  [158B node](GLYPH_QUEUE_NODE_CTOR158_NATIVE_FRONTIER.md).

## D. Recent large exact closures — do NOT rework as pending

- **Player main frame, 3,111B**, and **movement, 555B** are now whole strict exact. Preserve their separate C++20/C++14 profiles and complete call/data proofs. [Main frame](PLAYER_MAIN3111_STRICT_EXACT.md), [movement](PLAYER_MOVEMENT555_STRICT_EXACT.md).

- **Window frame scheduler** 0x004193E0, **884/884B strict exact**:
  239 i386, 32 E8 calls, 21 PE HIGHLOW fields and 672 ordinary bytes.
  [Whole proof](WINDOW_FRAME_SCHEDULER_BOSS884_STRICT_EXACT.md).
- **Window frame pipeline and controllers:** the 113B pipeline, 164B/385B
  Presenters, 370B/433B/583B controllers, 574B screenshot scene, 31B repeat
  selector, 346B clock, 32B dispatch and 88B pending-capture leaf are exact.
  The separate 1,954B D3D9 reset-state Boss remains NONEXACT (listed in A).
- **Graphics D3D9:** 846B camera matrix, 194B device transform, 284B viewport
  clip switch, 136B resource release and 53B worker-close leaf are exact.
- **Card:** 875B update, 797B draw, 645B clock plus 37B callback, 121B
  registration plus two 13B callback bridges, 32B HUD leaf and 38B/41B archive
  selectors are exact. The [1,896B Card start](CARD_START1896_STRICT_EXACT.md)
  is now exact, including its owned exception code and metadata. The 602B
  finish was already [whole exact](CARD_FINISH_602_STRICT_EXACT.md); the
  6,073B battle controller remains open.
- **Animation resources/rendering:** 1,022B loader, 269B preloader, 182B
  find/wait, 40B file lookup, 417B formatted-text caller and the four
  BGRA/ARGB texel helpers are exact. The adjacent 586B narrow text caller
  and 294B submit remain open.
- **Textures and surfaces:** 2,745B texture finalizer, 562B uploader, 439B
  surface copy and 581B surface effect are exact.
- **Filesystem and provenance:** the 157B game-file existence helper is exact.
  The four texel helpers' 692B are reclassified as custom game code, not
  counted twice. See the [evidence index](EVIDENCE_INDEX.md) for the complete
  proof map and additional exact leaves.

## Safe continuation contract

The canonical status source is the live CSV/TOML, not this dated list.
Use the original immutable target with hash checks and exact physical
E8/PE HIGHLOW proof before accepting an original body. Keep meaningful
C++ with correct owner, ABI, original branches, EH and return semantics;
no padding, asm, fabricated locals, shortened extent or false authored
credit. `git status` dirt belongs to the active agent and must be
resolved, not ignored. Commit stable source work with the session's requested prefix;
only replay source units actually touched, never a full cold replay.
For documentation/ignored-artifact-only cleanup there are **zero affected
native units** and no reason to rebuild MSVC objects.
