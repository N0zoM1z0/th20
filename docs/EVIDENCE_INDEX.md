# TH20 original-native evidence index

For live repository status, **first read the [current handoff](RE_HANDOFF.md)**,
[accepted author-code ledger](../config/matches.csv), and
[strict unit graph](../config/match-units.toml). The following detailed
investigations preserve their **original dated checkpoint observations**;
earlier `NONEXACT`, missing-source, object-count or scope claims are
not current facts when newer canonical units supersede them. They also use
the class names of their time (Animation, GameController, AnimationPoolOwner
and others); [ORIGINAL_NAMES.md](ORIGINAL_NAMES.md) maps them to the current
original names.

## Start here: current state and remaining bosses

- [Remaining authored functions](RE_OPEN_BOSS_BACKLOG.md): the live bounded
  work queue and compiler/evidence blockers.
- [Whole-game link](GAME_LINK.md): link procedure, view binding and the
  headless runtime smoke that reaches Stage 1 gameplay.
- [Position independence](POSITION_INDEPENDENCE.md) and
  [replay testing](REPLAY_TESTING.md): the reordered link and the frame-by-frame
  Lunatic all-clear comparison with the original.
- [Semantic reconstruction](SEMANTIC_RECONSTRUCTION.md),
  [batch history](SEMANTIC_HISTORY.md), [original names](ORIGINAL_NAMES.md)
  and the [member-name proposals](semantic-name-proposals).
- [Position independence](POSITION_INDEPENDENCE.md): reference, storage and
  demo-replay checks for the regular and reordered game links.
- [Replay comparison](REPLAY_TESTING.md): frame-exact capture of a full
  Lunatic all-clear replay; both links match the original on every stage.
- [StageResource object-layer checkpoint](evidence/TH20_RECONSTRUCTION_FOCUS.md):
  locally exact draw and cursor, separate early render frontier and Factory status.
- [Animation-list sentinel composition](evidence/INTRUSIVE_LIST_SENTINEL_COMPOSITION.md):
  three exact list leaves and native caller closure.
- [Sound notification worker](evidence/SOUND_NOTIFICATION_WORKER244_EXACT.md):
  244-byte worker exact with genuine local state.
- [Ribbon and Polygon container recovery](evidence/RIBBON_POLYGON_NATIVE_CONTAINER_RECONSTRUCTION.md):
  actual fixed arrays, packed color and standard-library fill bodies.

- [Trophy notification task](evidence/TROPHY_TASK.md): typed native task, award persistence, deque, initialization and complete 564-byte update.

- [TitleInf members](evidence/TITLE_INF_RECONSTRUCTION.md): the title task (`game/title.cpp`), both dispatchers, draw and update states, the typed 0x5978-byte layout, and the MSVC `/Od` findings.
- [Title records and achievements](evidence/TITLE_RECORDS_AND_ACHIEVEMENTS.md): player-data, score-entry and achievement updates, their switch tables, and the shared preview and record helpers.

- [EffectMenuWindowInf](evidence/EFFECT_MENU_WINDOW_RECONSTRUCTION.md): six exact functions (1,081 bytes), the first complete sprite effect class. It also records the braced-list temporary, `__autoclassinit2` and `noexcept` constructor findings, plus the matched ShortLine3 effect and the probes that narrow its open `__autoclassinit2` allocation.

- [Exact ledger owner promotion](evidence/EXACT_OWNER_LEDGER_PROMOTION.md): 584 units that already replayed exactly now carry authored credit (38,981 bytes), after origin review settled their bodies. Exactly replaying units with unresolved origins still need origin review.

- [PlayerShot beam-hit reconstruction](evidence/PLAYER_SHOT_BEAM_HIT_FRONTIER.md) — canonical 1,652-byte callback and four controls totaling 1,820 bytes; four authored roots add 1,769 bytes and geometry origin remains pending. Motion value conversion, effect publication scope and ordered z stores close all 416 parent instructions and 72 relocations. Independent initializer evidence binds the beam origin. All 1,540 affected units pass in 511 providers, with complete old runtime and eight nonexact contexts preserved.

- [Beam line-circle intersections](evidence/GEOMETRY_LINE_CIRCLE_INTERSECTIONS.md) — complete 322-byte callee, 90 native heads and ten independent relocations. A used square-root value preserves native multiplication order. One new provider and both existing beam consumers pass complete replay; all old products remain unchanged. Generic geometry origin remains pending.

- [PlayerShot continuous, explosion and visual hits](evidence/PLAYER_SHOT_SECONDARY_HIT_RECONSTRUCTION.md) — ten exact roots add 1,809 bytes, with all 536 native instruction heads and 106 relocations checked. Recovers SHT radius-growth storage and natural list arguments, and gives the existing scale-range body its actual Animation owner. All 946 affected units pass in 293 fresh providers, with complete old runtime and VM/context preservation.

- [PlayerShot effect hit and damage completion](evidence/PLAYER_SHOT_EFFECT_HIT_RECONSTRUCTION.md) — exact 380/216-byte parents, RGB/event controls and signed Shot +0x114 storage; six roots add 693 bytes. All 889 affected units pass in 283 fresh providers, with complete old runtime and context preservation.

- [PlayerShot growing beam](evidence/PLAYER_SHOT_GROWING_BEAM_RECONSTRUCTION.md) — exact 447-byte callback and 47-byte scale setter; C++14 argument sequencing and braced Vector2 materialization close the parent without shared ABI changes. All 274 affected units pass in 85 fresh providers, with complete runtime/context preservation.

- [PlayerShot motion callbacks](evidence/PLAYER_SHOT_MOTION_CALLBACK_FRONTIER.md) — seven exact roots add 1,189 authored bytes; independent float-18 identity, grouped two-float/six-word storage and 272/272 scoped comparisons in 83 fresh providers, with complete runtime/context preservation.

- [PlayerShot delayed cancellation strip](evidence/PLAYER_SHOT_CANCELLATION_STRIP_RECONSTRUCTION.md) — exact 711-byte authored callback and complete 39-byte origin-pending Motion frozen setter; 522/522 scoped comparisons in 146 fresh providers, with complete runtime and context preservation.

- [PlayerShot targeted sweep and integer Timer protocol](evidence/PLAYER_SHOT_TARGETED_SWEEP_RECONSTRUCTION.md) — exact 844-byte callback, two 29-byte bridges and independently located 13/39/44-byte EH graph; three authored roots add 902 bytes. All 1,559 affected units pass in 459 fresh providers, with complete old runtime and frontier preservation under the Timer role correction and redundant particle-adapter removal.
- [PlayerShot homing and nearest Enemy selection](evidence/PLAYER_SHOT_HOMING_RECONSTRUCTION.md) — exact 887/386-byte bodies and full-EAX target filters; coherent EnemyHandle ownership, four authored roots add 1,395 bytes, with 516/516 affected comparisons in 143 fresh providers and complete runtime/frontier preservation.
- [PlayerShot phase beam and target identifier](evidence/PLAYER_SHOT_PHASE_BEAM_RECONSTRUCTION.md) — exact 1,230-byte frame and 17-byte phase getter; independently corroborated EnemyHandle at Shot +0xA0, one constructor relocation role correction, and 316/316 affected comparisons in 93 fresh providers with complete runtime/frontier preservation.
- [PlayerShot beam frame](evidence/PLAYER_SHOT_FOLLOW_BEAM_RECONSTRUCTION.md) — exact 1,534-byte frame, complete sound cancellation and SHT/weapon/geometry interfaces; fifteen authored roots add 2,362 bytes, with 1,135/1,135 affected comparisons in 335 fresh providers and all seven nonexact frontiers preserved.
- [PlayerShotController initialization, firing and weapon dispatch](evidence/PLAYER_SHOT_CONTROLLER_RECONSTRUCTION.md) — complete 853-byte firing frame with 39 independently bound relocations and the primary-stage join, alongside the accepted pool initialization and weapon dispatch. Source-only replay passes 1/1 in one fresh provider; all old canonical products and context receipts are preserved.
- [PlayerShot frame and corner bounds](evidence/PLAYER_SHOT_FRAME_RECONSTRUCTION.md) — exact 1,198-byte frame, 781-byte predicate and typed damage protocol; six authored roots add 2,116 bytes, with 1,373 affected units in 379 fresh providers and complete runtime/frontier preservation.
- [PlayerShot initializer helper owners](evidence/PLAYER_SHOT_INITIALIZATION_HELPERS.md) — fourteen canonical authored roots add 622 bytes across helpers and five callbacks. Distinguishes dual-set option selection and the Shot animation file at Player +0x24 from existing primary-only interfaces. All 733 affected units in 159 providers pass with complete old runtime and three nonexact contexts conserved. The initializer remains private with two unresolved data identities.
- [Target selection and wave launch initialization](evidence/PLAYER_SHOT_TARGET_INITIALIZATION.md) — canonical 228/374-byte callbacks and 25-byte pattern getter add 627 authored exact bytes; the 47-byte Angle multiplication is exact with origin pending. Fresh scoped replay passes 1,458 units in 409 providers, with nine affected contexts conserved. Original SHT amplitude corroborates selector 2.
- [Shot length and random launch initialization](evidence/PLAYER_SHOT_SPREAD_INITIALIZATION.md) — six canonical authored roots add 1,017 exact bytes, with 292 native heads and 60 independent relocations. Nested position arguments preserve RNG evaluation order; float alignment identifies the 5/600/90 constants. All 304 affected units in 95 providers pass, with old runtime and two contexts conserved; typed table subsequences remain independent evidence.
- [Horizontal target and sweep initialization](evidence/PLAYER_SHOT_HORIZONTAL_INITIALIZATION.md) — six canonical authored roots add 737 exact bytes across the 590/46-byte callbacks and four bit queries. The origin-pending scalar forwarder and whole 13/39/44-byte EH graph also match. All 453 affected units in 131 providers pass with complete old runtime and four contexts conserved. A compiled twelve-entry initialize prefix remains independent data evidence.
- [Player death-state transition](evidence/PLAYER_DEATH_STATE_RECONSTRUCTION.md) — twelve canonical authored roots add 1,591 exact bytes. All 775 affected units / 156 providers pass, including the complete folded 13/39/44-byte notification EH graph. Complete old runtime, seven contexts and protected products are conserved; the state-frame death call is independently bound.
- [PlayerShotController outer frame](evidence/PLAYER_SHOT_CONTROLLER_FRAME.md) — four canonical authored roots add 947 exact bytes with complete 13/39/44-byte EH ownership. All 463 affected units / 137 providers pass; old runtime and four contexts are conserved under one independently proved state-frame caller correction.
- [PlayerShot record dispatch and group reuse](evidence/PLAYER_SHOT_RECORD_DISPATCH.md) — five canonical authored roots add 888 exact bytes. All 342 affected units / 103 providers pass; complete old runtime, both live contexts and protected products are conserved. Signed clocks, Option evaluation and kind-2 reuse retain native behavior. The called initializer and its two data identities remain nonexact.
- [PlayerShot acquisition and class construction](evidence/PLAYER_SHOT_ACQUISITION.md) — two canonical authored roots add 293 exact bytes, with the complete 92-byte generic factory origin-pending. All 393 affected units in 110 fresh providers pass; complete old runtime and both contexts are conserved under the reviewed class-key correction. Defaulted class semantics and a separate EHs-c- factory preserve the constructor exception trait.
- [Readonly owner ambiguity](evidence/PLAYER_SHOT_INITIALIZATION_FRONTIER.md#whole-readonly-contribution-ambiguity) — two complete 268-byte / 57-relocation matches put the zero-only symbol four bytes apart. The whole-block match does not close either initializer relocation.
- [Readonly Shot origin construction control](evidence/PLAYER_SHOT_INITIALIZATION_FRONTIER.md#readonly-origin-construction-control) — ordinary const Vector3 emits BSS/CRT initialization and constinit bit_cast is rejected; a frozen constexpr body emits readonly storage and the exact 46-byte native constructor. Public type and canonical graph stay unchanged.
- [PlayerShot final reviewed random initializers](evidence/PLAYER_SHOT_RANDOM_TAIL_INITIALIZATION.md) — two canonical authored roots add 164 exact bytes. All 334 affected units in 100 fresh providers pass, with complete old runtime and both contexts conserved. The independent 32-entry prefix covers all nonzero functions in its reviewed interval; full bounds remain open.
- [PlayerShot position and retained-target initialization](evidence/PLAYER_SHOT_POSITION_INITIALIZATION.md) — seven canonical authored roots add 1,343 exact bytes; the complete 32-byte Motion helper remains origin-pending. All 599 affected units in 166 fresh providers pass, with complete old runtime and seven contexts conserved. Includes both full target CFGs, eight Ghidra-omitted jumps and a 29-entry typed prefix.
- [PlayerShot random-angle initialization](evidence/PLAYER_SHOT_ANGLE_INITIALIZATION.md) — three canonical authored callbacks add 354 exact bytes, with the 141-byte RNG utility origin pending. All 606 affected units in 157 fresh providers pass, with complete old runtime and six contexts conserved. The native RNG denominator and eighteen-entry typed prefix remain independently proved.
- [Record-driven target and Option initialization](evidence/PLAYER_SHOT_RECORD_INITIALIZATION.md) — five canonical authored roots add 1,115 exact bytes: 608/236/226-byte callbacks and 25/20-byte controller views. All 320 affected units in 97 providers pass, including whole 13/39/44-byte EH ownership, with old runtime and two contexts conserved. The sixteen-entry typed prefix and folded no-op remain independent evidence without duplicate credit.
- [Original SHT selector evidence](evidence/PLAYER_SHOT_RESOURCE_SELECTORS.md) — read-only extraction of the hash-verified original archive finds 856 records across two SHT files. The unknown selector is always zero; observed ranges do not establish table extents or addresses. Selector-2 amplitude data corroborates the native wave initializer.
- [PlayerShot initialization frontier](evidence/PLAYER_SHOT_INITIALIZATION_FRONTIER.md) — complete 2,972-byte private contribution, including its switch table: 124/126 independently bound fields and 2,964/2,972 bytes agree. Initialize/update/hit prefixes establish their bases; the zero-only callback table at +0x1B7, origin at +0x21D and full native table bounds remain open. The beam's origin proof depends on this initializer and cannot close it in return.
- [Yellow Reimu2 PlayerOption motion](evidence/PLAYER_OPTION_YELLOW_REIMU2_MOTION.md) — exact 652-byte callback and three 26-byte member-pointer initializers; 224/224 affected units in 70 fresh providers, with all old runtime contributions preserved.
- [Yellow Marisa2 PlayerOption motion](evidence/PLAYER_OPTION_YELLOW_MARISA2_MOTION.md) — exact 671-byte callback, 33/70/94-byte geometry and 26-byte initializer; Angle storage correction, 1,747/1,747 affected-unit replay and six unchanged nonexact frontiers.
- [StoneYellowMarisa2Inf option and phase protocol](evidence/STONE_YELLOW_MARISA2_RECONSTRUCTION.md) — exact 726/513-byte phase/option bodies and 279/332/84-byte frame/callback bodies; independent closure/producer graphs, shared Reimu2 implementation and scoped 8/8 plus 3/3 replay.
- [StoneYellowReimu2Inf option and phase protocol](evidence/STONE_YELLOW_REIMU2_RECONSTRUCTION.md) — complete exact 726/513-byte option/phase and 279/332-byte frame bodies, 75-byte callback and 39-byte handle retirement; original RTTI corrects the writable callback reference. All 1,347 affected units pass; six nonexact frontiers retain complete candidates and runtime contributions.
- [StoneBlueReimu2Inf phase update](evidence/STONE_BLUE_REIMU2_PHASE_EXACT.md) — complete 493-byte derived Weapon update, independently established 0x40-byte layout/vtable slot, animation follow and ordered rectangle cancellation; all 147 instructions and 27 relocations match.
- [LaserController rectangle cancellation](evidence/LASER_RECTANGLE_CANCELLATION_EXACT.md) — complete 338-byte state/flag-filtered virtual traversal, independently bound shared iterator EH graph and preserved BlueReimu2 phase consumer.
- [WeaponStone creation and destruction](evidence/WEAPON_STONE_CREATION_LIFETIME_EXACT.md) — complete creator/destructor, real virtual failure cleanup, allocation EH graph and all three vtable method slots; two omitted compiler entries inventoried.
- [WeaponStone initialization](evidence/WEAPON_STONE_INITIALIZATION_EXACT.md) — complete 237-byte setup, Context binding/publication, resource wrapper and enabled callback protocol; simple support origins remain pending.
- [WeaponStone task callback](evidence/WEAPON_STONE_TASK_CALLBACK_EXACT.md) — complete thirteen-byte cdecl update bridge, native priority/userdata publication and preserved frame result, independently corroborated by the now exact initialization owner.
- [WeaponStone progress-mesh update](evidence/WEAPON_STONE_PROGRESS_MESH_RECONSTRUCTION.md) — complete 1,780-byte updater, preserved clipping alpha, live mesh reads, used radius constant, observable Angle arithmetic and all owned control flow.
- [WeaponStone frame and flag width](evidence/WEAPON_STONE_FRAME_EXACT.md) — complete 1,018-byte update, observed AL consumption, shared phase cleanup, real cancellation argument temporaries and all owned control flow.
- [WeaponStone requested selections and factories](evidence/WEAPON_STONE_CONFIGURATION_EXACT.md) — complete configuration delegates and component reader, independently bound two-by-nine function table, real inheritance of main selection and the full Weapon release chain.
- [WeaponStone mesh and particle rings](evidence/WEAPON_STONE_EFFECT_INITIALIZERS_EXACT.md) — complete 581/467-byte initializers; real parameter lifetimes, corrected branch/literal evidence and existing canonical allocator ownership.
- [WeaponStone activation and stage reset](evidence/WEAPON_STONE_ACTIVATION_FRONTIER.md) — complete 252-byte enable, 116-byte component dispatch and 834-byte reset; scoped table lifetimes close the former three-NOP gap with one-provider replay.
- [Shared task activation and real Bullet enable](evidence/TASK_CALLBACK_ACTIVATION_EXACT.md) — two complete source roles share one physical 53-byte owner; actual weak deleting fallbacks, full function-pointer slots and the 46-byte TaskInfo deleting entry are checked.
- [Bullet creation and natural compiler preclear](evidence/BULLET_CREATION_EXACT.md) — complete typed allocation and factory, RTTI-supported class category, shared cleanup and a canonical SDK ownership-level check.
- [Bullet draw-group argument staging](evidence/BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md) — fresh 283-byte baseline; direct arguments, scalar braces, permissive mode and private getter visibility remain nonexact with preserved full inputs.
- [Bullet initialization and frame callbacks](evidence/BULLET_INITIALIZATION_EXACT.md) — complete 602-byte resource/Context/free-pool setup, disabled scheduler registration and both suppression-aware callbacks.
- [Bullet controller lifetime and shared metadata cleanup](evidence/BULLET_CONTROLLER_LIFETIME_EXACT.md) — complete 258-byte destructor plus owned alignment, sized deleting wrapper, full SDK cleanup chain and corrected former vector-destructor attribution.
- [Bullet stage-reset storage and range protocol](evidence/BULLET_STAGE_RESET_EXACT.md) — actual SDK array ownership, complete 592-byte reset, seventeen SDK contributions and preserved complete shared-header consumers.
- [Front stage-resource loading](evidence/FRONT_STAGE_LOADING_EXACT.md) — complete loader and live-record/stage selectors, full structured stage data, one current-row owner and original prefetch transfer/order.
- [Primary Progress profile](evidence/PROGRESS_PRIMARY_PROFILE_EXACT.md) — complete live profile lookup, canonical process pointer and actual ownership of Card fallback and dialogue metadata accessors.
- [Card creation](evidence/CARD_CREATION_EXACT.md) — complete factory/allocation, class-key evidence for natural compiler preclear, actual Card initialization and queue-compatible C callbacks.
- [Front frame update](evidence/FRONT_FRAME_EXACT.md) — complete timer/digit/boss/dialogue frame, real Animation pointer slots, phase-health observations and preserved return widths.
- [Front drawing and signed numeric text](evidence/FRONT_DRAW_EXACT.md) — both complete draw members, feedback display, saved clock decoding, genuine Ascii buffers, signed numeric overloads and full charconv/EH support evidence.
- [Front callback and resource enable protocol](evidence/FRONT_ENABLE_EXACT.md) — complete callback activation, seven/seven/two animation creation, viewport flags, live profile/progress paths, marker gate and handle cleanup.
- [StoneMenu transition and configuration protocol](evidence/STONE_MENU_TRANSITION_EXACT.md) — complete three-mode transition and guarded configuration protocol, scalar handle layout, checked nine-slot inventory, one canonical shared event-four owner and complete Cursor exclusion query.
- [StoneMenu update reconstruction](evidence/STONE_MENU_UPDATE_FRONTIER.md) — 8,686-byte body, seven-slot dispatch, gauge data, and the 13-byte registration bridge.
- [StoneMenu draw and stock counts](evidence/STONE_MENU_DRAW_RECONSTRUCTION.md) — 3,704-byte body, relocated text data, and the progress queries' shared lock-guard EH.
- [StoneMenu initialization](evidence/STONE_MENU_INITIALIZATION.md) — text catalog and parser, scene slot ownership, factory and global RTTI.
- [Front boss-profile marker](evidence/FRONT_PROFILE_MARKER_EXACT.md) — complete signed marker selection and handle spawn, four indexed stage script/marker groups and unchanged complete stage data.
- [Ascii submission and grouped-score formatting](evidence/ASCII_SCORE_QUEUE_EXACT.md) — complete queue/shadow/character methods, grouped formatter, signed SDK conversion tables and EH support; the deeper C++17/20 copy chain remains open.
- [Front displayed-score advance and publication](evidence/FRONT_SCORE_ADVANCE_EXACT.md) — complete mixed-width score progression, mutating continue snapshot, original bit-3 set/check sequence and typed result-HUD ownership.
- [Game first-frame and delayed stage start](evidence/GAME_STAGE_START_EXACT.md) — complete normal/saved-background startup, original virtual task order, real spawn parameters, fade/handle helpers and direct Graphics worker ownership.
- [Game frame entry points and draw resets](evidence/GAME_FRAME_EXACT.md) — complete update/draw callbacks, signed scene deadline, saved Background state, native input guard and ordered AnimationPool reset methods.
- [Complete Game loading](evidence/GAME_LOADING_EXACT.md) — full 4,119-byte orchestration, owned switch table, live record/resource decisions, writable defaults and all success/failure transitions.
- [Native stage-row layout](evidence/STAGE_DEFINITION_NATIVE_LAYOUT.md) — complete row extent and filename/voice fields, independently corroborated script-group stride, unchecked selectors and shared message-path behavior; the later marker reconstruction models four complete script/marker groups.
- [ItemInf and FrontInf creation](evidence/ITEM_FRONT_CREATION_EXACT.md) — complete typed allocation, distinct factory failure paths, Front initialization and three frame bridges; allocation EH and append-only diagnostics preserved.
- [Game loading Progress selection](evidence/GAME_LOADING_PROGRESS_EXACT.md) — complete profile bounds, mode-selected configuration tables, recursive integrity checks and signed -2 window exit request.
- [DiagnosticAllocator template origins](evidence/ORIGIN_GAME_ALLOCATOR_TEMPLATE_REVIEW.md) — typed factory labels, lock-slot release paths and complete allocation unwind maps.
- [Process Session and timer origins](evidence/ORIGIN_SESSION_STATE_REVIEW.md) — original Context construction callback, table lookups, game progress/flag methods and timer operations.
- [Motion, angle and vector operation origins](evidence/ORIGIN_MOTION_VALUE_PROTOCOL_REVIEW.md) — original typed receivers and complete motion value, mode, bounds and arithmetic methods.
- [Geometry, animation values and x86 float adapter origins](evidence/ORIGIN_GEOMETRY_ANIMATION_VALUES_REVIEW.md) — original typed shape and resource calls, sprite construction operands, and CRT float-to-double roles.
- [Interpolation lifecycle and factor origins](evidence/ORIGIN_INTERPOLATION_LIFECYCLE_REVIEW.md) — whole typed game constructors, begin/stop/factor operations and Fog/Wonder Stone caller bindings.
- [PlayerRecord load/progression origin review](evidence/ORIGIN_PLAYER_RECORD_LOAD_FIELDS_REVIEW.md) — live record call sites and complete setters, clamp getters and four-way selector; folded field aliases stay pending.
- [Game loading state and live-record reset](evidence/GAME_LOADING_STATE_EXACT.md) — complete PlayerRecord/PlayerTable reset protocol and Session load-state accessors, with the original 32-to-64-bit score ABI and scaled-bound ordering.
- [Game creation and deferred loading](evidence/GAME_CREATION_EXACT.md) — complete 73/17/175/164-byte allocation, callback, creation and Graphics launch; actual return types, class preclear and both full EH graphs.
- [Popup initialization and drawing](evidence/ITEM_REWARD_POPUP_DRAW_EXACT.md) — complete 200/1,326-byte methods, draw callback and seven rendering helpers; disabled registration, actual Ascii owner and direct quad submission.
- [Popup allocation and update](evidence/ITEM_REWARD_POPUP_RUNTIME_EXACT.md) — complete 73/413/13/54/92-byte contributions, original class initialization and the shared thirteen-plus-five record traversal.
- [Front stage-resource retirement](evidence/FRONT_STAGE_RETIREMENT_EXACT.md) — complete 183-byte dialogue and Session-gated file/message cleanup; shared allocator fold independently verified.
- [WeaponStone transition retirement](evidence/WEAPON_STONE_RETIREMENT_EXACT.md) — complete 103-byte lifecycle and shared 55-byte Renderer file-retirement entry.
- [Effect lifetime and request initialization](evidence/EFFECT_LIFETIME_EXACT.md) — aggregate defaults preserve both default constructors and complete owner construction, destruction and 1,024-request reset.
- [Enemy transition retirement](evidence/ENEMY_TRANSITION_RETIREMENT_EXACT.md) — complete 362-byte mutation-aware deletion and ordered resource/callback reset, with its full iterator EH and PMR name-vector graph.
- [Ascii transition-animation creation](evidence/ASCII_TRANSITION_ANIMATION_EXACT.md) — complete 174-byte transition and canonical 20-byte member-file getter shared by Card and VM consumers.
- [StoneEnemyController lifetime](evidence/STONE_ENEMY_CONTROLLER_LIFETIME_EXACT.md) — typed 186-byte destructor, 32-byte global retirement and complete deletion/allocator/EH graph; closes Game's former unidentified HUD call.
- [Context player and popup lifetime](evidence/CONTEXT_PLAYER_POPUP_LIFETIME_EXACT.md) — ordered hit/player retirement, popup slot release and the complete TaskInfo-derived SmallScoreInf model with two shared ScoreEntry arrays.
- [Sound request and channel retirement](evidence/SOUND_RETIREMENT_EXACT.md) — complete GetStatus/Stop lifecycle, request sentinel and 90-channel cleanup; distinct from COM ownership release.
- [SoundInf and streaming wave origins](evidence/ORIGIN_SOUND_STREAM_OWNER_REVIEW.md) — process ownership, nine-command dispatch, streaming wave state and container support.
- [GameController destruction and Session gates](evidence/GAME_CONTROLLER_LIFETIME_EXACT.md) — complete scene-dependent retirement, real owner interfaces, shared noexcept data and generated deletion.
- [Context controller release protocol](evidence/CONTEXT_CONTROLLER_RELEASE_EXACT.md) — eight real owning slots and indexed release wrappers, shared virtual destruction and canonical scene-resource consumers.
- [LaserController creation and frame entry points](evidence/LASER_CONTROLLER_CREATION_EXACT.md) — five complete Controller entries, context publication and clock gates; shared reset remains an explicit separate frontier.
- [Line and Infinite typed creation](evidence/LASER_LINEAR_CREATION_EXACT.md) — joint 92-byte allocations and unchanged 88/87-byte defaulted constructors, shared preclear and complete Controller/clone consumers; corrected compiler origins.
- [Infinite command dispatcher](evidence/LASER_INFINITE_COMMAND_DISPATCH_EXACT.md) — complete 350-byte code and 399-byte contribution, including all switch tables; four opcodes, cursor limit and active-command gate.
- [Line boundary reflection](evidence/LASER_LINE_BOUNDARY_REFLECTION_EXACT.md) — complete 1,717-byte opcode-6 step, 434 heads and 65 independent relocations; four edge tests, suppressed creation, real parameter mutation and command completion.
- [Line and Infinite rectangle hit counts](evidence/LASER_LINEAR_RECTANGLE_HITS_FRONTIER.md#ordinary-coff-probes) — both bodies match in canonical ordinary COFF with `/fp:strict` (3,342 bytes, 136 relocations).
- [Line and Infinite segment cancellation](evidence/LASER_LINEAR_SEGMENT_CANCELLATION_EXACT.md) — complete 972/742-byte splitters, implicit Type0 copy, low-bit transfer and independently located EH code/data.
- [Line and Infinite shape cancellation](evidence/LASER_LINEAR_SHAPE_CANCELLATION_EXACT.md) — six complete polygon/ellipse/star methods, 7,279 bytes and 189 independent relocations; distinct endpoint/effect/full-hit handling and one-time star radius computation.
- [Base defaults, Line clone and Beam creation](evidence/LASER_BASE_DISPATCH_EXACT.md) — Base/Curve/Beam 34-entry dispatch arrays, real Base link detach and derived polar ownership, pointer-returning 56-byte clone, 39-byte Beam retirement, exact unsigned-bit setter and joint 92/122-byte allocation/construction.
- [Curve allocation and concrete virtual defaults](evidence/LASER_CURVE_CREATION_EXACT.md) — complete 92-byte typed allocation, defaulted 159-byte constructor, seven real Base defaults and all 34 Curve dispatch fields; unchanged 492-byte Controller caller and corrected compiler origin.
- [Base Laser construction](evidence/LASER_BASE_CONSTRUCTOR_RECONSTRUCTION.md) — complete 522-byte body and five owned INT3 bytes, aggregate flag/word-pair initialization, floating factors and independent typed-link/noexcept EH support.
- [Curve segment retirement and remaining shape cancellation](evidence/LASER_CURVE_SEGMENT_CANCELLATION_EXACT.md) — complete 802-byte mutable-mask splitter, 690/694-byte ellipse/star methods, corrected 28/26-byte Timer core/facade and full compiler EH code/data ownership.
- [Curve rectangle hits and Enemy animation selection](evidence/LASER_CURVE_RECTANGLE_HITS_EXACT.md) — complete 1,116-byte hit/overlap/weight protocol, 45-byte real Enemy member and 33-byte library index; independent Line constant bindings, original query order and six-argument virtual ABI.
- [Curve polygon cancellation](evidence/LASER_CURVE_POLYGON_CANCELLATION_EXACT.md) — complete 683-byte sample/mask retirement protocol, six-argument virtual ABI and ten canonical relocations.
- [Curve wait command and local proximity](evidence/LASER_CURVE_WAIT_PROXIMITY_EXACT.md) — complete 123-byte countdown and 272-byte rotated interval test; full integer results, native comparison order, all three derived definitions at the shared physical address and 14 canonical relocations.
- [Curve command-7 player homing](evidence/LASER_CURVE_COMMAND7_EXACT.md) — complete 526-byte step, first-sample origin, player-relative target velocity and interpolation; original unreachable else join, 32-bit return and 20 canonical relocations.
- [Curve destruction and owned cleanup](evidence/LASER_CURVE_LIFETIME_RECONSTRUCTION.md) — authored 122-byte destructor with five owned INT3 bytes, 176-byte forward-chain/buffer cleanup and compiler deleting wrapper; full typed allocator/noexcept folds and corrected cleanup return ABI.
- [Beam, Infinite and Line default lifetimes](evidence/LASER_DEFAULT_LIFETIMES_EXACT.md) — six complete compiler-generated destructors/wrappers (333 bytes), natural member order, sized deletion and weak-default vtable slots.

- [Laser Controller destruction and bulk cleanup](evidence/LASER_CONTROLLER_LIFETIME_RECONSTRUCTION.md) — complete 231-byte traversal, 129-byte destructor plus owned padding and 97-byte allocator release; sized deleting wrapper and shared noexcept EH remain compiler credit only.

- [Laser Controller draw](evidence/LASER_CONTROLLER_DRAW_RECONSTRUCTION.md) — complete 263-byte group-12 draw traversal, shared Controller provider and independently anchored folded EH graph.

- [Laser Controller frame and referenced release](evidence/LASER_CONTROLLER_FRAME_RECONSTRUCTION.md) — complete 694-byte update, 39-byte unlink and 103-byte game allocator reference protocol; wrapped retirement phase, surviving iterator, virtual destruction and independent EH metadata.

- [Laser frame parents and shared interfaces](evidence/LASER_FRAME_PARENTS_RECONSTRUCTION.md) — complete Curve update and Curve/Infinite/Line draws; float Timer and Angle operators, texture V access and the shared Animation submission owner.

- [Line Laser endpoint and draw parent evidence](evidence/LASER_DRAW_ENDPOINT_RECONSTRUCTION.md) — complete 110-byte endpoint with explicit zero Z and translated X/Y; actual +0x20 parent addresses and the shared Animation submission contract to reconcile next.

- [Laser update parents](evidence/LASER_UPDATE_RECONSTRUCTION.md) — complete Infinite/Line +0x1C methods (235/268 bytes), separate sprite scale lookups, animation sequence, postfix timer and Curve's remaining float Timer wrapper.

- [Laser player collision and graze consumers](evidence/LASER_PLAYER_COLLISION_RECONSTRUCTION.md) — complete Curve/Infinite/Line +0x4C methods (720/930/817 bytes), 73 independently bound relocations, original dormant branch and radius writes, record selection and tint protocol.

- [Laser hit-record construction](evidence/LASER_HIT_RECORD_RECONSTRUCTION.md) — complete 118-byte constructor and Curve/Infinite/Line +0x10 builders (582/579/573 bytes); typed 0x3C flag-bearing records, optional output ABI and 51 independent relocation fields.

- [Laser parameter flag views and exact assignments](evidence/LASER_PARAMETER_FLAG_ASSIGNMENT_EXACT.md) — complete Type0/Type1/Type3 assignments (236/324/216 bytes); aggregate-before-raw copy protocol and rejected full-width bitfield control.

- [Line Laser command draining, motion and culling](evidence/LASER_LINE_ADVANCE_RECONSTRUCTION.md) — complete 1,484-byte body, all 427 native heads and 29 independent relocations; command retries, paired float scales and endpoint culling.

- [Infinite Laser motion and phase advance](evidence/LASER_INFINITE_ADVANCE_RECONSTRUCTION.md) — complete 1,207-byte body plus alignment and switch table; 37 independent relocation fields, native owner correction and four-phase timing protocol.

- [Infinite Laser initialization](evidence/LASER_INFINITE_INITIALIZE_RECONSTRUCTION.md) — complete 986-byte body, 30 independent relocations and corrected planar offset and command/handle sequence.

- [Line Laser initialization](evidence/LASER_LINE_INITIALIZE_RECONSTRUCTION.md) — complete 1,284-byte body and 41 independently bound relocations; corrected width, planar radial offset, length predicate and float scales.

- [Curve command draining and sample rebuild](evidence/LASER_CURVE_SAMPLE_REBUILD_RECONSTRUCTION.md) — complete 1,600-byte +0x18 virtual, corrected counted-return ABI, 482 native heads including two omitted by Ghidra, and 21 independent relocations.

- [Curve parameter assignment and initializer](evidence/LASER_CURVE_INITIALIZATION_RECONSTRUCTION.md) — complete 278-byte by-value assignment, 2,665-byte initializer and 40-byte animation callback; typed sample/vertex buffers, 67 initializer relocations and 74/74 affected-unit validation.

- [Curve path interval lookup and step equations](evidence/LASER_CURVE_PATH_EQUATION_RECONSTRUCTION.md) — complete 172-byte selector and 843-byte three-mode step evaluator; 31 independent relocation fields and 19/19 affected-source replay.

- [Curve Laser command interpreter](evidence/LASER_CURVE_COMMAND_DISPATCH_RECONSTRUCTION.md) — complete 3,817-byte body, 3,934-byte contribution, 114 relocations and independent EH code/metadata anchors; literal argument lowering and native integer/mask semantics.

- [Sprite effect factories and virtual origins](evidence/ORIGIN_SPRITE_EFFECT_CLASS_REVIEW.md) — original RTTI and allocation labels, two owned switches and the ScreenSwitch constructor unwind path.
- [TaskInf-derived lifetimes and callbacks](evidence/ORIGIN_TASK_CLASS_LIFETIME_REVIEW.md) — relocated vptr writes, original base calls and complete constructor unwind maps.
- [Weapon stone virtual method origins](evidence/ORIGIN_WEAPON_STONE_VTABLE_REVIEW.md) — original 30-slot class tables, 83 distinct game functions, and the two complete shot-offset jump tables.
- [Weapon-stone factories and constructors](evidence/ORIGIN_STONE_ALLOCATION_LIFETIME_REVIEW.md) — original diagnostic/RTTI pairs and sized allocation cleanup.
- [Compiler-emitted array lifetimes](evidence/ORIGIN_COMPILER_ARRAY_LIFETIME_REVIEW.md) — fixed stride/count wrappers and two independent compiler emissions of the nonthrowing iterator.
- [MSVC scalar deleting destructor wrappers](evidence/ORIGIN_SCALAR_DELETING_WRAPPERS_REVIEW.md) — 86 complete wrappers, independently emitted controls, ordinary destructor edges and original vtable or direct-call bindings.
- [Pbg file and LZSS owner boundaries](evidence/ORIGIN_PBG_LZSS_OWNER_REVIEW.md) — original file slots and persistent compression-tree callers.
- [Animation, effect and renderer value origins](evidence/ORIGIN_ANIMATION_EFFECT_VALUES_REVIEW.md) — typed original callers, data-registered callbacks and nonrelocated false xrefs.
- [Animation file loader library origins](evidence/ORIGIN_ANIMATION_FILE_STL_REVIEW.md) — original filesystem/PMR call graph and bounded CRT wrapper.
- [Polygon STL range and iterator origins](evidence/ORIGIN_ANIMATION_POLYGON_RANGES_REVIEW.md) — typed original radius/vertex ranges and a separately identified folded entry.
- [Player, item and combat state origins](evidence/ORIGIN_PLAYER_ITEM_COMBAT_REVIEW.md) — original shot-data and damage-query call paths with retained compiler controls.
- [Enemy and ECL owner bindings](evidence/ORIGIN_ENEMY_ECL_OWNER_REVIEW.md) — opcode leaves, argument bridges and typed original lifetime/loader callers.
- [HUD, graphics and save-state callers](evidence/ORIGIN_GAME_HUD_GRAPHICS_SAVE_CALLERS_REVIEW.md) — independently bound receiver roles, complete caller extents and switch tables.
- [Animation, sound and game-control callers](evidence/ORIGIN_GAME_DISPLAY_SOUND_CALLERS_REVIEW.md) — original receiver flow and guarded native switch tables.
- [Original Session and AsciiInf receiver callers](evidence/ORIGIN_GAME_SESSION_ASCII_CALLERS_REVIEW.md) — complete game callers with verified register flow from process globals to typed calls.
- [Native FunctionChain callback origins](evidence/ORIGIN_FUNCTION_CHAIN_CALLBACKS_REVIEW.md) — relocated callback and userdata registrations, bridges and terminal game members.
- [Intrusive links, workers, and cursor/control origins](evidence/ORIGIN_INTRUSIVE_WORKER_CURSOR_REVIEW.md) — typed original call roles, complete worker unwind and mixed leaves held out.
- [Enemy, Bomb and ECL lifetime and state origins](evidence/ORIGIN_ENEMY_SCRIPT_LIFETIMES_REVIEW.md) — original RTTI/registration operands, health receivers and game element construction.
- [Front, Card, Progress and replay value origins](evidence/ORIGIN_FRONT_PROGRESS_VALUES_REVIEW.md) — typed interface calls, relocated element constructors and original replay header.
- [Original Japanese game diagnostics and UI operands](evidence/ORIGIN_GAME_JAPANESE_DIAGNOSTICS_REVIEW.md) — CP932 and UTF-16LE operand paths and owned native scopes.
- [Game resource and product operands](evidence/ORIGIN_GAME_RESOURCE_OPERANDS_REVIEW.md) — original asset, configuration and application-specific call arguments.
- [Game source-location call sites](evidence/ORIGIN_GAME_SOURCE_LOCATIONS_REVIEW.md) — TH20 file/line operands verified in full original callers, including their unwind scopes.
- [MSVC STL archive helpers](evidence/ORIGIN_MSVC_STL_ARCHIVE_HELPERS_REVIEW.md) — complete filesystem, synchronization and vector contributions.
- [CRT math dispatch, sign tests and string utilities](evidence/ORIGIN_CRT_LEAF_UTILITIES_REVIEW.md) — whole shared x87 section, typed signbit calls and complete archive utilities.
- [CRT cosine and binary math dispatch origins](evidence/ORIGIN_CRT_COSINE_BINARY_DISPATCH_REVIEW.md) — whole cosine and x87 sections, descriptor targets, and x86 float adapters.
- [MSVC stream buffers, locale facets and aligned resource](evidence/ORIGIN_STL_STREAM_BUFFER_REVIEW.md) — original RTTI, vptr writes and complete lifetime scopes.
- [MSVC character conversions](evidence/ORIGIN_STL_CHARCONV_REVIEW.md) — original integer and floating paths with complete archive-backed threshold and Ryu power tables.
- [MSVC format parser and integer writer dependencies](evidence/ORIGIN_STL_FORMAT_INTEGER_DEPENDENCIES_REVIEW.md) — original typed parser, output, locale and numeric conversion calls.
- [MSVC format parser and diagnostic origins](evidence/ORIGIN_STL_FORMAT_DIAGNOSTICS_REVIEW.md) — original diagnostic forwarding and full `format_error` throw metadata and epilogue.
- [MSVC exception and error-category origins](evidence/ORIGIN_CXX_ERROR_TYPES_REVIEW.md) — original RTTI, concrete vptr writes and separate EH scopes.
- [UCRT time, directory and integer conversions](evidence/ORIGIN_UCRT_TIME_DIRECTORY_INTEGER_REVIEW.md) — complete pinned UCRT contributions bound to the original PE.
- [CRT process arguments and environment](evidence/ORIGIN_CRT_PROCESS_ARGUMENTS_REVIEW.md) — whole parser/expander and VC startup leaves, excluding unresolved environment-state owners.
- [UCRT locale selection and qualification](evidence/ORIGIN_UCRT_LOCALE_SELECTION_REVIEW.md) — modern locale names, downlevel LCIDs, wide locale caching and BCP 47 parsing.
- [UCRT integer formatting and secure string output](evidence/ORIGIN_UCRT_FORMATTED_OUTPUT_REVIEW.md) — full `output.obj` leaves and the secure formatter, with folded output-policy aliases.
- [UCRT formatted input and conversion](evidence/ORIGIN_UCRT_FORMATTED_INPUT_REVIEW.md) — whole `input.obj` contributions, three terminal INT3s, bound formatting and conversion callees, and folded adapter aliases.
- [PMR vector capacity and rollback origins](evidence/ORIGIN_PMR_VECTOR_CAPACITY_REVIEW.md) — checked element strides, capacity arithmetic and original allocator/rollback call roles.
- [Allocator-aware element construction origins](evidence/ORIGIN_STL_ALLOCATOR_CONSTRUCTION_REVIEW.md) — native placement copies, tuple forwarding and matching backout strides.
- [Allocator-aware value initialization and guarded storage origins](evidence/ORIGIN_STL_VALUE_INITIALIZATION_REVIEW.md) — empty-tuple placement, vector resize and one-link node rollback.
- [Uninitialized move and storage retirement origins](evidence/ORIGIN_STL_STORAGE_RETIREMENT_REVIEW.md) — matched element strides, vector replacement and forward-list retirement.
- [Narrow, wide and PMR string storage origins](evidence/ORIGIN_STL_STRING_CAPACITY_REVIEW.md) — original inline capacities, character widths, growth and copy scopes.
- [String lifetime, character traits and allocation support](evidence/ORIGIN_STL_STRING_LIFETIME_REVIEW.md) — native union lifetimes, aligned allocation and typed exception paths.
- [Title, Session and Trophy state boundaries](evidence/ORIGIN_TITLE_TROPHY_STATE_REVIEW.md) — render dispatch, input and animation state, locked profile queries and trophy storage.
- [Front result, display state and progress boundaries](evidence/ORIGIN_FRONT_RESULT_STATE_REVIEW.md) — result cursor and draw paths, live display receivers, sound timing and progress updates.
- [PauseInf menu reconstruction](evidence/PAUSE_MENU_RECONSTRUCTION.md) — exact outer update and transition methods, owner layout, and the large dispatcher's two tables.
- [Trophy award deque and result cursor storage](evidence/ORIGIN_TROPHY_DEQUE_STORAGE_REVIEW.md) — PMR deque map/iterator boundaries, Trophy resource callers and four-byte vector append.
- [Cursor stack, Title exclusions and menu state](evidence/ORIGIN_CURSOR_DEQUE_VECTOR_REVIEW.md) — standard-allocator deque, pointer-copy cleanup and the Title vector peer.
- [MSVC formatting output in the Shot loader](evidence/ORIGIN_STL_FORMAT_OUTPUT_REVIEW.md) — argument packing, RTTI-bound count and output buffers, pointer copy and unwind.
- [MSVC thread, conversion and string archive leaves](evidence/ORIGIN_RUNTIME_ARCHIVE_LEAVES_REVIEW.md) — Win32 thread and error imports, x86 conversions, and UCRT string/locale routines.
- [ECL cache, name vectors and AsciiInf callback lists](evidence/ORIGIN_ECL_CONTAINER_NESTING_REVIEW.md) — typed list/node layouts, piecewise pair construction, PMR string movement and rollback.
- [Filesystem path conversion, composition and status](evidence/ORIGIN_FILESYSTEM_PATH_CONSUMERS_REVIEW.md) — Windows root parsing, string conversion lifetimes and typed path errors.
- [Windows startup input, frame resources and PNG capture](evidence/ORIGIN_WINDOWS_IMAGE_AND_INPUT_REVIEW.md) — registered dialog, device and frame ownership, GDI+ SDK wrappers and unwind.
- [MSVC narrow stream extraction and buffer lifetimes](evidence/ORIGIN_STL_STREAM_EXTRACTION_REVIEW.md) — input/output sentries, getline catch scopes, streambuf and locale lifetimes.
- [Glyph queue and mask STL storage origins](evidence/ORIGIN_GLYPH_STL_STORAGE_REVIEW.md) — complete PMR list, vector and callable storage routines with five linked EH scopes.
- [Game callback bodies behind `std::function`](evidence/ORIGIN_GAME_CALLBACK_PAYLOAD_REVIEW.md) — original closure RTTI, actual game call targets, lock-guard cleanup and the StoneEnemy switch.
- [MSVC `std::function` construction and reset](evidence/ORIGIN_STD_FUNCTION_PUBLIC_LIFETIME_REVIEW.md) — public constructors, placement/heap reset and distinct guard unwind chains.
- [MSVC erased-callable construction and invocation](evidence/ORIGIN_STD_FUNCTION_SUPPORT_REVIEW.md) — concrete vptr constructors, invoke adapters and `_Global_new` with complete unwind actions.
- [MSVC erased-callable virtual methods](evidence/ORIGIN_STD_FUNCTION_VIRTUAL_REVIEW.md) — 53 RTTI-backed tables, 185 newly reviewed virtual bodies, and the common noexcept handler.
- [Process static initialization and exit callbacks](evidence/ORIGIN_LINKER_STATIC_LIFETIME_REVIEW.md) — the full PE `.CRT$XCU` band, twelve `atexit` invokers and the 49-action PMR-array unwind map.
- [VCRuntime FindHandler owner](evidence/CRT_FIND_HANDLER_OWNER_REVIEW.md) — one complete 930B/300-instruction parent plus INT3; every relocation independently bound, rethrow/specification replacement, next-try catch continuation and complete recursive/noexcept/foreign terminal paths.
- [bad_exception identity and standard exception message lifetime](evidence/CRT_BAD_EXCEPTION_MESSAGE_LIFETIME_REVIEW.md) — ten pending origins plus one recovered destructor; 579B code, full 342B class/throw/string data and six alignment bytes, natural header variants and rejected base/derived deleting alias.
- [VCRuntime throw records and unexpected rethrow](evidence/CRT_THROW_UNEXPECTED_EH_REVIEW.md) — two pending origins plus three recovered entries; whole 198B instructions/six INT3 and 88B C++ EH, WinRT/pure throw parameters and one metadata-proven handler among thirty candidates.
- [VCRuntime foreign-exception search](evidence/CRT_FOREIGN_EXCEPTION_SEARCH_REVIEW.md) — one whole 309B body plus INT3; breakpoint/translator exclusions, real EncodePointer sentinel and last-handler nonstandard ellipsis eligibility.
- [VCRuntime catch entry, rethrow and final cleanup](evidence/CRT_CATCH_ENTRY_LIFETIME_REVIEW.md) — three pending origins plus four recovered entries; complete 592B instructions and 40B SEH table, parent-state rethrow unwind, two finally entries and ordered exception/context restoration before destruction.
- [x86 catch guards, translators and continuation transfer](evidence/CRT_CATCH_TRANSLATOR_TRANSFER_REVIEW.md) — ten whole 962B contributions/two INT3; stack guard layouts, translator nonlocal return, central SafeSEH, frame-link protocol and one shared public handler with incoming EAX FuncInfo.
- [VCRuntime catch-object construction](evidence/CRT_CATCH_OBJECT_CONSTRUCTION_REVIEW.md) — two pending origins plus six recovered entries; complete 472B instructions/two INT3 and 60B SEH/callback state, COM+/WinRT paths, copy contracts and virtual-base constructor argument.
- [VCRuntime frame unwinding, state and rethrow filters](evidence/CRT_FRAME_UNWIND_STATE_REVIEW.md) — eight pending origins plus five recovered entries; whole 607B instructions/two INT3 and 40B SEH, reconciled finally overlap, signed byte-state reads/full writes and complete NLG call-frame protocol.
- [VCRuntime FrameHandler3 dispatch and type matching](evidence/CRT_FRAME_DISPATCH_TYPE_MATCH_REVIEW.md) — three whole 409B contributions, six relocation roles; early ellipsis/bad_alloc success, unwind/search/forward-compatibility gates and fifteen rejected wrapper callees.
- [VCRuntime type comparison and member-call bridges](evidence/CRT_TYPE_COMPARISON_MEMBER_BRIDGES_REVIEW.md) — five whole 137B contributions and three INT3; decorated-name comparison, AL equality return, guard-ignored thiscall bridges and raw exception-specification pointer.
- [UCRT thread parameters, startup and exit](evidence/CRT_THREAD_LIFECYCLE_ORIGIN_REVIEW.md) — five pending origins plus recovered startup/filter/handler; full 493B code/INT3 and 28B SEH table, folded destructor/release, callback ABI and combined module release/thread exit.
- [VCRuntime API caches and downlevel fallbacks](evidence/CRT_VCRUNTIME_API_CACHE_REVIEW.md) — nine whole 623B bodies, five INT3 and complete 312B data/alignment; raw XCHG publication, first-module export failure, TLS callback loss and real calloc/wcsncmp providers.
- [VCRuntime startup, lock ownership and per-thread state](evidence/CRT_VCRUNTIME_STATE_ORIGIN_REVIEW.md) — ten whole 486B bodies plus fourteen INT3 and 72B state; one-lock geometry, static/dynamic 40B PTD, LastError/sentinel protocol and rejected UCRT/lifecycle aliases.
- [CRT exception-object lifetime and termination scopes](evidence/CRT_EXCEPTION_LIFETIME_TERMINATION_REVIEW.md) — ten pending origins and seven recovered entries; whole 538B instructions/four INT3, full 60B SEH/strong callback data, distinct destructor throw predicates and UCRT/VCRuntime termination state.
- [CRT image validation, SSE2 exception repair and NLG markers](evidence/CRT_EXCEPTION_VALIDATION_NLG_REVIEW.md) — nine pending origins and three recovered partitions; whole 518B instructions/39 INT3, complete 44B SEH/NLG, original PE interval arithmetic, inclusive context bounds and real guard-nop identity.
- [CRT SEH4 dispatch, collided unwind and cookie initialization](evidence/CRT_SEH4_COOKIE_DISPATCH_REVIEW.md) — nine pending origins and recovered shared unwind handler; full 877B instructions/48 INT3, complete 68B cookie layout, address-based cookie XOR and distinct dispatch/collided-unwind protocols.
- [CRT frame setup, cookie teardown and aligned stack probes](evidence/CRT_FRAME_STACK_HELPER_ORIGIN_REVIEW.md) — nine library origins in eight whole 350B instruction contributions plus five INT3; exact stack/register contracts, GS-versus-catch slot identity and rejected aligned-epilog substring.
- [UCRT onexit registries and reentrant callback execution](evidence/CRT_ONEXIT_REGISTRY_BOUNDARY_REVIEW.md) — twelve pending origins and three recovered compiler entries; whole 964B instruction scope, five INT3 and 124B registries/SEH/EH, real guarded actions, reverse traversal with changed bounds and rejected quick-wrapper alias.
- [UCRT exit cleanup modes, TLS callbacks and CLR termination](evidence/CRT_EXIT_CLEANUP_BOUNDARY_REVIEW.md) — eleven pending origins and four recovered entries; whole 818B instruction scope, 13 INT3 and 184B complete state/strings/SEH/EH, actual guarded closure, mode-specific cleanup and rejected termination getters.
- [UCRT signal actions, raise boundaries and exception filtering](evidence/CRT_SIGNAL_ACTION_BOUNDARY_REVIEW.md) — nine pending origins and three recovered entries; whole 1,102B instruction scope, complete 228B state/tables/SEH, corrected raise overlap and original encoded-null/local-reset behavior.
- [UCRT application-type state and accessor identities](evidence/CRT_APP_TYPE_STATE_ORIGIN_REVIEW.md) — two full accessor bodies, complete BSS/alignment and real GUI startup value; named descriptor caller and shared storage reject fourteen ordinary-byte lookalikes.
- [UCRT lowio initialization and inherited handles](evidence/CRT_LOWIO_INITIALIZATION_ORIGIN_REVIEW.md) — three pending origins and three recovered entries; four whole 492B contributions, full alignment/SEH/516B shared state, original startup-block checks, no-console fallback and retirement without nhandle reset.
- [UCRT descriptor arrays and handle association protocols](evidence/CRT_DESCRIPTOR_LIFETIME_ORIGIN_REVIEW.md) — eleven pending origins plus recovered finally entry; full 841B code/28B SEH, 64×56B array lifetime, actual lock imports, sentinel-specific errors and handle reset without CloseHandle/FOPEN clearing.
- [UCRT wide classification and the full ctype table](evidence/CRT_WIDE_CLASSIFICATION_ORIGIN_REVIEW.md) — five whole 412B bodies plus all 258 table words and pointer slot; WEOF/UTF-8 thresholds, raw classification masks and rejected six-byte getter candidates.
- [UCRT UTF-8 state, resumed counts and surrogate boundaries](evidence/CRT_UTF8_STATE_ORIGIN_REVIEW.md) — ten whole 1,554B bodies plus complete fallback states/literal; single-wide replacement versus surrogate output, resumed-count undercount and state changes before short-buffer exits.
- [UCRT wide-to-multibyte conversion and final-byte truncation](evidence/CRT_WCSTOMBS_SECURE_ORIGIN_REVIEW.md) — three whole 949B bodies; actual locale-wrapper direction, default-substitution rejection, five-byte fallback and policy's final terminator overwrite after whole-character conversion.
- [UCRT secure multibyte-to-wide counts and direction identities](evidence/CRT_MBSTOWCS_SECURE_ORIGIN_REVIEW.md) — three complete library bodies and recovered 29B cookie/EH handler, all five INT3 and full FuncInfo; original DBCS retry/truncation and rejected opposite-direction wrapper/epilogue candidates.
- [UCRT byte-counter loads and wide adapter count rules](evidence/CRT_WIDE_COUNT_ADAPTER_ORIGIN_REVIEW.md) — three whole 194B bodies; load-before-limit byte counter, mapping's included null, comparison's excluded null and raw zero/negative-count result branches.
- [UCRT narrow locale adapter counts and sort-key bytes](evidence/CRT_NARROW_LOCALE_ADAPTER_ORIGIN_REVIEW.md) — three whole 820B bodies; strict query versus fixed fill flags, actual versus queried counts, direct sort-key output and both rejected 32B freea variants beside the retained shared owner.
- [UCRT code-page population and six-byte UTF-8 reset](evidence/CRT_MULTIBYTE_POPULATION_ORIGIN_REVIEW.md) — four complete bodies and all 308B range/name/string data; retained old ctype bits, WORD validity versus DWORD query, double resolver and original fallback/case-generation branches.
- [UCRT multibyte synchronization and corrected ownership](evidence/CRT_MULTIBYTE_UPDATE_BOUNDARY_REVIEW.md) — eleven pending origins and two recovered fragments; full 160B updater, guarded publication, secure copy, 1,130B state/tables/SEH and initializer's ignored failure status.
- [UCRT refresh identities and conversion flag rules](evidence/CRT_LOCALE_REFRESH_CONVERSION_ORIGIN_REVIEW.md) — eight whole bodies, identical-byte refresh pairs distinguished by real globals/callees; full numeric flag cases, cdecl/stdcall boundaries and UTF default-output pointer rewriting.
- [UCRT allocating locale-info queries and secure copies](evidence/CRT_LOCALE_INFO_COPY_ORIGIN_REVIEW.md) — six complete library bodies, original DWORD-clear/byte-result widths, malloca stack/heap protocol and guard state; bounded/truncating copies and a rejected 32B freea variant beside the retained shared 30B owner.
- [UCRT monetary, numeric and time component lifetimes](evidence/CRT_LOCALE_COMPONENT_LIFETIME_ORIGIN_REVIEW.md) — eight whole library bodies across 2,789B; resolved FID cleanup identities, thirteen/five lconv fields, all 87 time-string slots, original failure values and unchecked name-copy flow.
- [UCRT locale references and corrected update-thread ownership](evidence/CRT_LOCALE_REFCOUNT_BOUNDARY_REVIEW.md) — ten pending origins and two recovered fragments; overlapping 128B primary becomes five partitions of the full 129B owner, with complete scope metadata, real reference/return contracts and preserved new-before-old replacement order.
- [UCRT PTD allocation, FLS lifetime and errno ownership](evidence/CRT_PTD_FLS_ERRNO_ORIGIN_REVIEW.md) — twenty-four pending origins and three recovered heads, full reentrancy/failure protocol, four SEH owners and complete shared compiler metadata; writable errno fallbacks and the full 45-record OS-error table.
- [UCRT secure strings, cached PTD and invalid-parameter dispatch](evidence/CRT_SECURE_STRING_INVALID_PARAMETER_ORIGIN_REVIEW.md) — fifteen library entries across a complete 2,133B interval; full SIMD owners, all 27 INT3 bytes, encoded handler/initializer identity, deferred PTD state and retained Watson RET despite its noreturn contract.
- [UCRT policies, WinRT wrappers and random-provider lookup](evidence/CRT_POLICY_WINRT_RANDOM_ORIGIN_REVIEW.md) — eight whole library contributions, complete API identities/data and secure-process guard; distinct missing-API contracts, cached thread policy and uncached exit policy.
- [UCRT downlevel locale tables and Konkani lookup failure](evidence/CRT_DOWNLEVEL_LOCALE_TABLE_ORIGIN_REVIEW.md) — five complete library bodies, both 228-record tables and all 389 literals; original reverse-table inversion, finite search/control evidence and retained nonreturning copy-error path.
- [UCRT locale wrappers and shared enumeration cleanup](evidence/CRT_LOCALE_WINAPI_WRAPPER_ORIGIN_REVIEW.md) — eighteen pending origins and one recovered 3B SEH entry; seventeen whole code contributions, full callback/scope-table ownership, same-shape API identities and distinct direct/cached forwarding contracts.
- [UCRT late-bound API cache and locale capability](evidence/CRT_WINAPI_THUNK_CACHE_ORIGIN_REVIEW.md) — eighteen complete entries, full module/function tables and referenced data; protection/race/failure paths, correct CompareStringEx capability identity and a rejected same-shape thread-attach assignment.
- [UCRT lifetime roots and static callbacks](evidence/CRT_UCRT_LIFETIME_CALLBACK_ORIGIN_REVIEW.md) — ten complete bodies, six recovered heads, paired table aliases, actual cookie-valued encoded-null operands and resolved original matherr initializer caller; distinct terminating/normal retirement paths.
- [CRT heap lifetime, initializer rollback and in-place resize](evidence/CRT_HEAP_LIFECYCLE_EXPAND_ORIGIN_REVIEW.md) — four recovered handle heads, paired original startup records, complete initializer executors and LFH-aware failed-contraction success path.
- [CRT heap bases, aligned owners and new-mode state](evidence/CRT_HEAP_ALIGNED_ALLOCATION_ORIGIN_REVIEW.md) — twenty-five entries across seven whole contributions, complete 5,124B aligned owner, all 220 INT3 bytes, retry/overflow/resize/fill paths and independently named heap imports.
- [CRT memory copy/fill and independent CPU dispatch state](evidence/CRT_MEMMOVE_CPU_DISPATCH_REVIEW.md) — complete 1,396B memmove, 346B memset and 794B ISA initializer; both internal tables, original unreachable jump/alignment, count-sensitive fill tail and full 24B state provider.
- [CRT memcmp and its complete residual table](evidence/CRT_MEMCMP_OWNER_REVIEW.md) — complete 5,060B owner, 1,727 instructions, original 3B NOP and all 32 tail cases; normalized byte-order result and complete internal relocation/reachability proof.
- [CRT narrow/wide first and last character search](evidence/CRT_STRING_SEARCH_ORIGIN_REVIEW.md) — four complete owners, 926B/360 instructions, independent ISA levels, internal strchr entry, original page/alignment checks and zero-search results.
- [UCRT scalar string comparison and length](evidence/CRT_SCALAR_STRING_OWNER_REVIEW.md) — complete strcmp/strncmp/strlen members across 416B, all internal/following alignment, normalized unsigned-byte results and original count/page-crossing protocol.
- [UCRT formatting buffer ownership and growth](evidence/CRT_FORMATTING_BUFFER_ORIGIN_REVIEW.md) — five complete contributions, 244B/95 instructions, two physical halves, deferred errno, preserved allocation failure, transfer ordering and unconditional releases.
- [UCRT format length and character-width mappings](evidence/CRT_FORMAT_TYPE_MAPPING_ORIGIN_REVIEW.md) — two complete owners across 133B, all twelve selectors/five code pointers and x86 enum sizes; narrow character policy and original 64-bit options ABI.
- [UCRT decimal insertion and trailing-zero cropping](evidence/CRT_DECIMAL_OUTPUT_ORIGIN_REVIEW.md) — two complete owners, 204B/96 instructions; supplied locale fields, exponent/hexadecimal branches and original carry/copy order through the terminator.
- [UCRT integer parsing and string-source positions](evidence/CRT_STRING_INTEGER_PARSE_ORIGIN_REVIEW.md) — six complete contributions, 724B/293 instructions, sticky overflow and signed limits, cached/actual errno distinctions, end publication and byte/word unget ownership.
- [UCRT floating-output owner and cached-locale updater](evidence/CRT_FLOAT_OUTPUT_OWNER_ORIGIN_REVIEW.md) — complete 439B/91B owners, precision/storage/postprocessing protocol and all thirteen call roles; SelectAny variants resolve the old 89B/91B epilogue question.
- [UCRT floating-format dispatch, layout and rounding](evidence/CRT_FP_DISPATCH_FORMATTING_ORIGIN_REVIEW.md) — fifteen complete contributions, 3,385B/1,379 instructions plus two INT3, full 124B data and eight alignment bytes; all decimal/hex/special paths and packed fenv controls.
- [UCRT decimal digit rounding and strflt-to-string](evidence/CRT_STRFLT_DECIMAL_ROUNDING_ORIGIN_REVIEW.md) — three complete owners, 426B/197 instructions; ordered validation, generated/trailing digit tests, tie parity, overflow carry and unchanged mantissa ownership.
- [UCRT binary-to-decimal digits and big-integer division](evidence/CRT_BINARY_DECIMAL_DIGITS_ORIGIN_REVIEW.md) — two complete contributions, 6,564B/1,893 instructions plus INT3, full 2,528B data and four alignment bytes; exact fractions, all 38 packed powers, nine-digit chunks and trailing-digit remainder protocol.
- [UCRT floating environment packing and restoration](evidence/CRT_FENV_ENVIRONMENT_ORIGIN_REVIEW.md) — seven complete owners, 1,279B/465 instructions and 51 INT3; exact enum/void ABIs, separate x87/SSE fields, partial writes/readback and the original feholdexcept low/high mask asymmetry.
- [UCRT ceil boundaries and x87 log10 entries](evidence/CRT_LOG10_CEIL_ORIGIN_REVIEW.md) — seven disjoint entries, 832B/229 instructions and 98B scoped data; four recovered heads, corrected 32B ceil entry and preserved intrinsic/shared algorithms.
- [UCRT libm error records and complete switch ownership](evidence/CRT_LIBM_ERROR_SUPPORT_ORIGIN_REVIEW.md) — complete 660B contribution, 539B/143 instructions, both 60B tables and all 39 relocation roles; void ABI, guarded callbacks, distinct errno/underflow paths and original NaN/default handling.
- [UCRT SSE log10 entries, tables and return contracts](evidence/CRT_SSE_LOG10_ORIGIN_REVIEW.md) — four entries, 1,319B/296 instructions and 25B original alignment, full 2,592B data; recovered stack-input head, distinct XMM0/ST(0) interfaces, all 65 table rows and preserved canonical bank limit.
- [UCRT special-value classification, rounding and except1](evidence/CRT_MATH_SPECIAL_ROUND_ORIGIN_REVIEW.md) — three complete owners, 447B/170 instructions and 24 INT3; integer-only special classification, caller-mode FRNDINT, double-returning exception/callback paths and raw control restoration.
- [UCRT umatherr name lookup and callback/control order](evidence/CRT_UMATHERR_NAME_TABLE_ORIGIN_REVIEW.md) — complete 255B/84-instruction owner, full 29-record name table/29 strings and 38 relocation roles; double result, original-type errno choice and control restoration before callback.
- [UCRT double decomposition helper](evidence/CRT_DECOMP_ORIGIN_REVIEW.md) — complete 270B/83-instruction decomp in two independent SDK members; one reviewed shift-helper call, real double/int32-pointer ABI, original zero/subnormal/special-bit behavior and five INT3.
- [UCRT rand state and rand_s error/output order](evidence/CRT_RANDOM_API_ORIGIN_REVIEW.md) — two complete owners, 105B/36 instructions and six REL32 roles; per-thread recurrence, resumable invalid-parameter result, provider AL return and no output reset after provider failure.
- [UCRT narrow classification masks and locale restoration](evidence/CRT_NARROW_CLASSIFICATION_ORIGIN_REVIEW.md) — three whole owners, 467B/192 instructions, 14 relocation roles and 33 INT3; integer mask results, refreshed/current locale selection and complete packed-byte conversion/guard cleanup.
- [Recovered UCRT SSE2 math initializer](evidence/CRT_SSE2_INITIALIZER_ORIGIN_REVIEW.md) — complete 16B/5-instruction head, real C-initializer record, four-byte common state and three DIR32 roles; full feature-query BOOL store followed by an unconditional integer-zero success return.
- [UCRT stdio initialization, retirement, locks and buffer release](evidence/CRT_STDIO_LIFETIME_ORIGIN_REVIEW.md) — five complete owners, 380B/137 instructions and 184B data; two recovered startup/exit heads, three full standard-stream records, allocation fallback, cleanup order and import-distinguished lock wrappers.
- [UCRT fcloseall counting and complete finally owner](evidence/CRT_STDIO_CLOSEALL_ORIGIN_REVIEW.md) — full 171B/57-instruction contribution and 28B scope table; successful-close count, retirement after returned EOF, original index loop and shared normal/exception lock release.
- [UCRT shared flush and complete lock owners](evidence/CRT_STDIO_FLUSH_ORIGIN_REVIEW.md) — ten entries/eight whole contributions, 687B/289 instructions and 56B SEH; no-op counting without input-buffer reset, post-lock recheck, complete nested cleanup and pre-write buffer reset/commit order.
- [UCRT commit validation and complete descriptor unlock](evidence/CRT_LOWIO_COMMIT_ORIGIN_REVIEW.md) — four entries/two whole contributions, 287B/96 instructions and 28B SEH; recovered exception prefix, no-console versus invalid-parameter paths and raw OS error with fixed EBADF.
- [UCRT write_internal cached errors and complete unlock](evidence/CRT_LOWIO_WRITE_OWNER_ORIGIN_REVIEW.md) — full 273B/91-instruction owner and 28B SEH; recovered six-byte exception entry, caller-owned cached error fields, validation/recheck distinction and unchanged delegated result.
- [UCRT write_nolock dispatch and console selector](evidence/CRT_LOWIO_WRITE_DISPATCH_ORIGIN_REVIEW.md) — two complete owners, 665B/241 instructions and 21 relocation roles; full 12B result ABI, Unicode-input validation, cached locale/console routing and progress-before-error return choice.
- [UCRT text-write translation and byte accounting](evidence/CRT_LOWIO_TEXT_WRITE_ORIGIN_REVIEW.md) — three complete owners, 758B/266 instructions and 19 relocation roles; prepared LF counts on short/failing ANSI/UTF16 output, UTF8 drain loop and full-chunk input-byte accounting.
- [UCRT console conversion, input state and complete EH](evidence/CRT_LOWIO_CONSOLE_WRITE_ORIGIN_REVIEW.md) — 1,109B/394 instructions, recovered handler, full 292B table/FuncInfo and 20 INT3; UTF8/DBCS buffering, input-byte credit, original LFCR order and dual-cookie NoExcept handler.
- [UCRT mbtowc state and console handle lifetime](evidence/CRT_CONSOLE_CHARACTER_ORIGIN_REVIEW.md) — six complete owners, 524B/189 instructions and 32B state/literal/exit registration; retained partial UTF8 state, original DBCS error fallback, WORD output and one invalid-handle retry.
- [UCRT 64-bit nolock seek and full result handling](evidence/CRT_LOWIO_SEEK64_ORIGIN_REVIEW.md) — two complete owners, 161B/64 instructions and six relocation roles; full EDX:EAX result, cached API errors, success-only EOF clearing and same-shaped locked-wrapper rejection.
- [UCRT fclose cleanup and complete exceptional unlock](evidence/CRT_STDIO_FCLOSE_ORIGIN_REVIEW.md) — four complete contributions, 400B/164 instructions and full 28B scope; recovered six-byte restore, original flush/close/name failure precedence, atomic final stream reset and public-wrapper relocation identity.
- [UCRT descriptor close and shared standard handles](evidence/CRT_LOWIO_CLOSE_ORIGIN_REVIEW.md) — three complete contributions, 468B/171 instructions and full 28B scope; recovered three-byte restore, distinct validation/recheck errors, stdout/stderr sharing and unconditional reset before saved-error mapping.
- [UCRT x86 ASCII comparison and normalized sign](evidence/CRT_ASCII_STRNICMP_ORIGIN_REVIEW.md) — complete 97B/48-instruction helper with no relocations; original count/read order, unsigned folding, -1/0/+1 result and assembly-debug return-type limitation.
- [UCRT stricmp differences and locale synchronization](evidence/CRT_STRICMP_ORIGIN_REVIEW.md) — three complete owners, 448B/170 instructions and fifteen relocation roles; global-error sentinel, inline ASCII difference and lowercase-map comparison with conditional PTD sync restoration.
- [UCRT wide case comparison and WORD lowering](evidence/CRT_WIDE_CASE_COMPARE_ORIGIN_REVIEW.md) — five complete owners, 1,080B/384 instructions and 38 relocation roles; pointer checks before zero count, full differences, asymmetric lowering and reused physical validator/helper without duplicate credit.
- [UCRT power infinity handling and floating classification](evidence/CRT_POW_INFINITY_FPCLASS_ORIGIN_REVIEW.md) — two whole owners, 692B/217 instructions and sixteen relocation roles; full double/int32 ABI, current-mode parity, signed infinity/zero paths and ten classification flags, with 72B complete pooled constants.
- [VC cookie checking and complete failure-report state](evidence/CRT_SECURITY_COOKIE_FAILURE_ORIGIN_REVIEW.md) — five whole owners, 526B/124 instructions and 872B cookie/context/record data; actual fastcall/cdecl protocol, preserved tail attribution, fastfail/legacy capture and generic/range differences with original epilogues.
- [Recovered CRT purecall and handler getter](evidence/CRT_PURECALL_OWNER_REVIEW.md) — two missed entries across the complete 35B interval, original guarded callback/abort flow, 4B observed BSS and independent facet virtual roots; query_new_mode lookalike rejected.
- [CRT public floating control and bit conversion](evidence/CRT_FLOAT_CONTROL_PUBLIC_ORIGIN_REVIEW.md) — five complete API/converter owners, abstract hardware masks, ambiguity reporting, post-DAZ hardware re-read and all checked-control error/output paths.
- [CRT x87 state and MXCSR recovery ownership](evidence/CRT_FLOAT_STATE_ORIGIN_BOUNDARY_REVIEW.md) — raw signed old-word returns, complete 222B DAZ owner split into normal/SEH partitions, recovered filter/handler and full 28B scope table.
- [CRT math exception dispatch and encoded callbacks](evidence/CRT_MATH_EXCEPTION_ORIGIN_BOUNDARY_REVIEW.md) — eleven entries, shared 83B assembly bridge, both complete embedded switch tables and resumable exception paths; four methods agree on one encoded callback slot and conditional startup registration.
- [CRT x87 control, tangent and shared exits](evidence/CRT_X87_CONTROL_TANGENT_ORIGIN_REVIEW.md) — seventeen entries including six recovered heads; false 755B tangent span resolved, full common/SSE sections and tables retained. Three wrong math-adapter bindings corrected; 84/84 affected units strictly replayed.
- [ScalarMath acos/atan adapters](evidence/SCALAR_MATH_ACOS_ATAN_35_EXACT.md) — complete 35B leaves with independently corrected CRT destinations; source exact, origins unknown/review.
- [CRT math dispatch and corrected disjoint boundaries](evidence/CRT_MATH_DISPATCH_ORIGIN_BOUNDARY_REVIEW.md) — four oversized spans resolved; complete default/SSE groups, intrinsic and stack interfaces, retained atan instruction and full shared coefficient tables.
- [CRT allocation origins and corrected aligned-new boundary](evidence/CRT_ALLOCATION_ORIGIN_BOUNDARY_REVIEW.md) — 3,046B false span becomes 52B parent plus shared 28B throw helper; complete new-handler text/SEH, encoded state, missed restore prefixes and natural 36B SDK constructor emission.
- [STL random-device and condition-broadcast leaves](evidence/CRT_RANDOM_CONDITION_LEAF_ORIGIN_REVIEW.md) — complete 33B/20B bodies plus one INT3; nonreturning range error and PE-bound broadcast identity despite identical signal opcodes.
- [CRT optional Win32 APIs and time fallback](evidence/CRT_OPTIONAL_WIN32_API_ORIGIN_BOUNDARY_REVIEW.md) — complete 52B missed initializer and 80B wrapper; independent startup slot, cached pointers and shared handler/EH ownership.
- [CRT ios_base lifetime and full cleanup range](evidence/CRT_IOS_BASE_LIFETIME_ORIGIN_BOUNDARY_REVIEW.md) — four SDK methods plus a recovered 29B compiler handler; stream counts, callback order, five-byte alignment and shared 36B EH metadata.
- [CRT character conversion and case-mapping origins](evidence/CRT_CHARACTER_CONVERSION_ORIGIN_BOUNDARY_REVIEW.md) — nine complete archive contributions; conversion state/results, packed DBCS case mapping and stack/heap buffer cleanup.
- [Facet virtual methods and SDK lifetime origins](evidence/CRT_FACET_VIRTUAL_LIFETIME_ORIGIN_REVIEW.md) — eight whole SDK/compiler contributions; atomic this+4 count, pointer-valued decrement, RTTI-linked phases and four/eight-byte deletion.
- [Locale implementation origins and exception guard cleanup](evidence/CRT_LOCALE_IMPLEMENTATION_ORIGIN_BOUNDARY_REVIEW.md) — seventeen `_Locimp`/name/global/temporary-locale entries; independent RTTI, 42B SDK cleanup emission and full one-state EH section.
- [CRT global retirement and SDK locale destructor](evidence/CRT_GLOBAL_RETIREMENT_ORIGIN_REVIEW.md) — twelve locale/facet/exit-stack contributions, natural 80B SDK emission and complete 29B handler/36B metadata; all six pending callback origins resolved.
- [CRT lock pools and corrected destructor boundary](evidence/CRT_LOCK_OWNERSHIP_BOUNDARY_REVIEW.md) — complete 31B destructor plus separate 9B locale unlock; eighteen reviewed entries, omitted startup/exit heads and two distinct lock pools.
- [CRT startup defaults and folded zero-return origins](evidence/CRT_STARTUP_DEFAULT_ORIGIN_BOUNDARY_REVIEW.md) — thirteen policy/TLS/SDK leaves; previously missing startup callers and locale records resolve the final inventoried thunk.
- [x86 integer-helper origins and result registers](evidence/CRT_INTEGER_ABI_ORIGIN_BOUNDARY_REVIEW.md) — eight full CRT helpers; complete byte identity, RET 16, and separate quotient/remainder register pairs.
- [CRT forwarding origins and full boundaries](evidence/CRT_FORWARDING_ORIGIN_BOUNDARY_REVIEW.md) — fifteen runtime bodies and forwarding heads; deallocation chain, exception count, conversion, environment widths and guard pointer independently corroborated.
- [Import-library origins and six-byte boundaries](evidence/IMPORT_THUNK_ORIGIN_BOUNDARY_REVIEW.md) — 31 independently PE-bound import stubs excluded; discontiguous runtime span counterexample retained for further review.

- [Player state-frame ownership and 4,072B contribution](evidence/PLAYER_STATE4043_NATIVE_FRONTIER.md) — complete maintained seven-state root and ordinary-byte match; independent relocation bindings remain open, no parent exact credit.
- [Player state native dependencies and return ABI](evidence/PLAYER_STATE_NATIVE_ACCESSORS_STRICT_EXACT.md) — thirteen exact physical helpers, integer power return, no folded-setter duplicate; complete affected header closure.
- [Exact 555B Player movement](evidence/PLAYER_MOVEMENT555_STRICT_EXACT.md) — C++14 conversion lifetime and real world-coordinate values; complete 17-call/ten-data replay, 92/92 affected units.
- [Exact 3,111B Player main frame](evidence/PLAYER_MAIN3111_STRICT_EXACT.md) — empty Timer condition restores native registers; complete 783 instructions, 67 calls and 37 data fields, one scoped provider.
- [Text-submit parameter cleanup and compiler controls](evidence/ASCII_TEXT_SUBMIT294_CLEANUP_CONTROLS.md) — incoming callback cleanup, bounded NRVO/debug/return controls, full 42B EH/44B metadata; the 294B parent remains NONEXACT.
- [Exact glyph function movement and swap](evidence/GLYPH_FUNCTION_SWAP188_NATIVE_FRONTIER.md) — complete 188B/125B/46B library bodies and 68B pump EH/60B metadata; 22/22 scoped units.
- [Exact glyph task allocator application](evidence/GLYPH_QUEUE_APPLY_STRICT_EXACT.md) — complete 78B/65B/17B/61B application chain, C++17 construction owner and 22/22 scoped units from two providers.
- [Exact glyph queue insertion and allocator forwarding](evidence/GLYPH_QUEUE_FORWARDING_STRICT_EXACT.md) — complete 151B/158B/31B/78B support functions and owned EH; one forwarding specialization, 18/18 scoped units, no authored-game credit.

- [Exact GDI glyph text core](evidence/GLYPH_TEXT_CORE2227_STRICT_EXACT.md) — complete 2,316B contribution, 99B EH code and 76B metadata; implicit temporary queue submission and reused X position; 10/10 scoped units.

- [Exact 1,896B Card spell start](evidence/CARD_START1896_STRICT_EXACT.md) — complete 512 instructions, 62 calls, 26 data fields, 66B EH code and 52B metadata; 8/8 scoped canonical comparisons.

The [current handoff](RE_HANDOFF.md) and
[open Boss backlog](RE_OPEN_BOSS_BACKLOG.md) are the **active state**;
entries below preserve dated evidence, not necessarily current acceptance.
Closed investigations retain their findings, maintained source and canonical
unit settings. Historical scratch logs, bulk exports and private probe snapshots
may have been retired; paths in dated notes describe the original investigation,
not the current local file inventory. Reproduce exact comparisons through the
canonical unit graph, and use the live ledgers for totals.

- **201B WeaponStoneInfo item-progress transition:** [whole strict exact](evidence/WEAPON_STONE_ITEM_PROGRESS_EXACT.md).
- **157B game file-existence wrapper:** [whole strict exact](evidence/GAME_FILE_EXISTS157_NATIVE_FRONTIER.md).
  The original receives a narrow `const char*` and constructs a local
  standard filesystem path; the former 155B path-copy source hypothesis
  was incorrect and is retained only as historical research.
- **Recently completed large game code:**
  [2,745B D3D9 alpha-fringe finalizer](evidence/ANIMATION_TEXTURE_FINALIZER2745_STRICT_EXACT.md)
  is **whole strict exact**, including `compare_size=2798` with all
  53B of genuine after-ret tables (table data never credited as function
  code). [562B texture uploader](evidence/ANIMATION_TEXTURE_UPLOAD562_STRICT_EXACT.md),
  [439B surface copy](evidence/ANIMATION_SURFACE_BLIT439_STRICT_EXACT.md),
  [581B surface effect](evidence/ANIMATION_SURFACE_EFFECT581_STRICT_EXACT.md),
  [1,022B ANM resource loader](evidence/ANIMATION_FILE_LOAD1022_STRICT_EXACT.md),
  [269B preloader](evidence/ANIMATION_FILE_PRELOAD269_STRICT_EXACT.md), and
  [182B file find/wait](evidence/ANIMATION_FILE_FIND_OR_LOAD182_STRICT_EXACT.md)
  are also independently exact.
- **5,993B Animation Draw dispatcher (still NONEXACT):**
  [current full-size mode35/45 source convergence](evidence/ANIMATION_DRAW_BOSS_5993_MODE35_MODE45_SITE_CONVERGENCE.md)
  preserves all 123 original E8 call roles, 32 native body HIGHLOW roles,
  the 0x204 stack and both native 49+31 pointer tables. The current source
  preserves native mode45/46 half-height evaluation order, names the recovered
  +0x4A8/+0x4AC horizontal/vertical anchors and emits a
  5,989B/1,501-instruction body: **109/123** E8 sites, **26/32** body
  data sites and **4,694/5,372** comparable non-relocation bytes match.
  The whole x87/SSE/branch output is not yet exact.
- **Two large Renderer update Bosses:**
  [508B +511B WHOLE STRICT EXACT](evidence/ANIMATION_RENDERER_LIST_508_511_STRICT_EXACT.md),
  all 60 original E8/10 HIGHLOW roles and full 1,019 original game bytes,
  with scoped **82/82** existing exact units protected. The original
  40B constructor/42B reset folded callees remain separately NONEXACT.
- **Renderer formatted sprite text:** [417B whole original native exact](evidence/ANIMATION_RENDERER_FORMATTED_TEXT_417_STRICT_EXACT.md)
  at `0x0044AC20`, with 114 i386 instructions, ten independently decoded
  E8 targets and three original HIGHLOW fields. The adjacent [586B centered
  Unicode Renderer source](evidence/ANIMATION_RENDERER_CENTERED_TEXT_586_NATIVE_FRONTIER.md)
  now reconstructs the complete control flow and width semantics, but its
  current 594B MSVC body retains an eight-byte SSE/stack frontier.
- **Particle-grid virtual Event** `0x0045D060`: [whole original
  51B/18-instruction strict exact](evidence/ANIMATION_PARTICLE_GRID_EVENT51_AGGREGATE_TIMER_STRICT_EXACT.md),
  one real E8 to a previously exact folded 26B forwarding helper, original
  group Timer constructor and eight dependent exact units preserved.
- [2,884-byte particle-grid update](evidence/ANIMATION_PARTICLE_GRID_UPDATE_2884_TYPED_OWNER_SOURCE_FRONTIER.md) — canonical unit `animation_particle_grid_update_2884`, with 99 call roles and 25 data roles. Earlier ESI, polar and lifetime experiments are retained in the evidence note.
- **Original input:** [3,490B InputDevice polling native exact](evidence/INPUT_DEVICE_POLL_3490_EXACT_RECONSTRUCTION.md)
  includes keyboard, DirectInput, XInput and input-history update,
  preserving the full original native `input_device_poll` source. Older
  text describing this parent as NONEXACT was stale.
- **Still open:** 5,993B Animation
  Draw, 2,245B glyph compositor, 2,227B GDI text core, 1,896B Card
  start, 336B ANM group parse, plus very large 12,140B Bullet, 41,967B
  Enemy ECL, and 39,470B Animation VM dispatch. Use the
  [open-function backlog](RE_OPEN_BOSS_BACKLOG.md) for exact addresses,
  maintained-source paths and individual original PE proofs.

## Historical investigation index — dated source-status statements

The entries below preserve original checkpoint hypotheses and exact proof
references, even when later native evidence corrected them. For example,
CORE/RECON-998's earlier **155B dynamic-texture NONEXACT frontier** was
superseded by [CORE/RECON-1032 full 155B strict exact](evidence/ANIMATION_DYNAMIC_TEXTURE_155_STRICT_EXACT.md);
CORE/RECON-1101's earlier **2,745B NONEXACT finalizer** was superseded
by [CORE/RECON-1103 2,745B and full 2,798B comparison exact](evidence/ANIMATION_TEXTURE_FINALIZER2745_STRICT_EXACT.md).
Use the physical game ledger/manifest for current acceptance, never an old
checkpoint's `SOURCE-ABSENT` or `NONEXACT` title.

- [CORE/RECON-998 — original 155B dynamic texture creator complete-source compiler frontier](evidence/ANIMATION_DYNAMIC_TEXTURE_155_NATIVE_COMPILER_FRONTIER.md) — full source, original 2 E8/5 HIGHLOW, native-sized 155B candidate but the format/vtable evaluation ordering remains NONEXACT.
- [CORE/RECON-997 — original 139B Renderer render-target creation strict exact](evidence/ANIMATION_RENDER_TARGET_139_STRICT_EXACT.md) — native D3D9 `CreateTexture`, 2 original E8 /3 HIGHLOW, whole 139B relocated C++20, +139 authored-game bytes; 155B adjacent dynamic creator separate.

- [CORE/RECON-999 — complete 32B/61B/19B/23B Card finish helper source and PE](evidence/CARD_SPELL_FINISH_FOUR_LEAVES_STRICT_EXACT.md) — four strict units from one source object, nine actual 602B original parent E8 sites, two game-authored heads/+93B; Card 602B/1896B parents remain open.

- [CORE/RECON-1000 — source-present whole 602B Card finish Boss and two 41B/23B exact leaves](evidence/CARD_FINISH_602_TYPED_SOURCE_AND_41_23_EXACT.md) — whole original 26 E8/13 HIGHLOW and 113-record scan, pinned C++ candidate NONEXACT 577B; real 32-bit play-state return corrects Ghidra bool, 23 new authored bytes.

- [CORE/RECON-1001 — original 71B Card HUD cleanup Boss plus 22B/34B Animation VM bridge strictly exact](evidence/CARD_HUD_CLEANUP_71_22_34_STRICT_EXACT.md) — genuine 602B parent call and six original E8, three complete accepted game-authored bodies/+127B, no invented inheritance.

- [CORE/RECON-1002 — complete 602B Card finish Boss now whole strict exact](evidence/CARD_FINISH_602_STRICT_EXACT.md) — original 172 instructions, all 26 E8/13 HIGHLOW, native local EBP-8 reuse, 602/602 canonical relocated replay and +602 authored bytes. Supersedes earlier Card finish NONEXACT hypothesis.

- [CORE/RECON-1003 — five exact complete native Card start helpers, 225 authored bytes](evidence/CARD_START_FIVE_225_STRICT_EXACT.md) — original 1,896B parent/62 E8/26 HIGHLOW, bit7/bit9/capture/HUD two-list/event2 chain, 15/15 scoped C++20 strict replay across five objects; parent not accepted.

- [CORE/RECON-1004 — whole original 1,522B/416-i386 Card HUD result Boss strict exact](evidence/CARD_HUD_RESULT_BOSS_1522_STRICT_EXACT.md) — both native 602B parent calls, all 51 original E8/19 PE HIGHLOW fields including 7 switch table entries, entire 1,552B original C++20 compiler contribution exact. +1 authored head/1,522B.

- [CORE/RECON-1005 — original 20B renderer AnimationFile borrowed getter, whole strict exact](evidence/CARD_HUD_FILE_GETTER20_STRICT_EXACT.md) — 3 genuine PE calls from complete 1,522B Card HUD result Boss, 20/20 and prior 1,552/1,552 rechecked in the same one cold object; origin uncredited.

- [CORE/RECON-1006 — whole-exact 42B BombController state predicate from Card start](evidence/CARD_START_BOMB_ACTIVE42_STRICT_EXACT.md) — original 1,896B parent E8 +0x1D6, true BombController+0x18 member, native `bool` and 42/42 localized strict replay. +42 authored bytes.

- [CORE/RECON-1007 — whole-original Card text payload 56B constructor, 23B destructor and 167B PMR string copy](evidence/CARD_TEXT_PAYLOAD_56_23_167_STRICT_EXACT.md) — native 1,896B Card start original callers, independent 7 E8/2 PE HIGHLOW, typed 36B capture, 3/3 pinned C++20 exact and provenance uncredited.

- [CORE/RECON-1008 — source-present 1,896B Card start Boss typed gameplay/PMR frontier](evidence/CARD_START1896_TYPED_NATIVE_FRONTIER.md) — independently original 62 E8/26 HIGHLOW, maintained 1,732B/472 x86 C++20 research candidate, 36B PMR capture and original script/record stages. NONEXACT, no parent credit.

- [CORE/RECON-1009 — whole-exact original 128B PMR spell-name char-string constructor](evidence/CARD_START_PMR_STRING_CHAR128_STRICT_EXACT.md) — original 1,896B Card start E8 +0x2D3, four genuine E8 and EH/cookie PE HIGHLOW; actual nonexact parent source emits 128/128 native exact. Generic uncredited.

- [CORE/RECON-1027 — whole 153B Card ASCII name-display task enqueue, strict exact](evidence/CARD_ASCII_TASK_QUEUE153_STRICT_EXACT.md) — true original 1,896B Card start E8, tracked recursive lock slot18, 40B std::function queue and true EH; complete six E8/three HIGHLOW; +153 authored game bytes.

- [CORE/RECON-1028 — whole 32B original Card ASCII task list push-back](evidence/CARD_ASCII_LIST_PUSH32_STRICT_EXACT.md) — native 153B parent E8, genuine 32B helper and original nested E8, both 153/153 and 32/32 exact in one pinned object, STL origin uncredited.

- [CORE/RECON-1196/1210–1215 — 41,967B EnemyState::execute_opcode partial C++ root](evidence/ENEMY_STATE_EXECUTE_OPCODE_41967_PARTIAL_SOURCE_FRONTIER.md) — complete 400–448 movement family plus maintained native routes 324/524/575/527/534/539/548/549/551/552/553/554/555/800/801/802 and reserved selector 569; focused selector/call-map and ASan/UBSan root-host checks; parent explicitly NONEXACT.
- [CORE/RECON-1200 — original 50B AnimationHandle recursive flag-0 setter strict exact](evidence/ANIMATION_HANDLE_SET_FLAG0_RECURSIVE50_STRICT_EXACT.md) — native 0x0044FA30, three original relocations, used by Enemy ECL opcode 503 and Card HUD; source owner remains unknown.
- [CORE/RECON-1201 — adjacent Enemy ECL animation flag cases 502/503 restored](evidence/ENEMY_STATE_EXECUTE_OPCODE_41967_PARTIAL_SOURCE_FRONTIER.md#animation-flag-cases-502503) — two original 1,472B/296-instruction switch blocks, eight ordered E8 targets, exact 50B clear/set leaves and targeted runtime regression; 41,967B root remains NONEXACT.
- [CORE/RECON-1202 — Enemy ECL opcode 517 ScreenInf creation fragment](evidence/ENEMY_OPCODE_517_SCREEN_EFFECT_SPAWN_FRONTIER.md) — original 99B/25-instruction case, operands read 2/1/0 and passed to the already exact 81B ScreenInf factory; targeted pointer/call-map and runtime argument checks, no duplicate callee credit.
- [CORE/RECON-1213 — Enemy ECL position, membership, fog and animation/sound cases](evidence/ENEMY_STATE_EXECUTE_OPCODE_41967_PARTIAL_SOURCE_FRONTIER.md) — native opcodes 324/549/551/555 mapped to 276B/53 instructions/11 calls, 95B/20/4, 257B/58/9 and 388B/81/10; root ASan/UBSan host executes the real helper paths with explicit owner boundaries and affected-only leaf replays. [Opcode-324 repeated position-read and destination call map](evidence/ENEMY_41967_324_SELECTED_POSITION_FRONTIER.md).
- [CORE/RECON-1214 — Enemy ECL opcodes 553/554 controller setters integrated into the maintained root host](evidence/ENEMY_41967_553_554_CONTROLLER_SETTERS_SOURCE_FRONTIER.md) — native 66B/14-instruction and 106B/22-instruction case maps, seven ordered E8 calls, real EnemyController/BulletController setters, Context-retarget and exception tests under ASan/UBSan, plus affected-only exact leaf replays.
- [CORE/RECON-1215 — Enemy ECL opcodes 800/801/802 script-control and phase restart](evidence/ENEMY_41967_800_801_802_SCRIPT_CONTROL_SOURCE_FRONTIER.md) — native 144B/168B/315B branches, 128 instruction heads and 25 ordered E8 calls; exact 40B EclManager::select wrapper; real runtime reset, script selection, selected handles, EnemyPhase filtering and XY VM destination tests under ASan/UBSan.
- [CORE/RECON-1245 — ECL trivial-node scalar release source correction](evidence/ECL_RUNTIME_TRIVIAL_DESTROY_AT_REPLAY_CORRECTION.md) — restores the original unconditional 5B empty destroy_at call in the 97B IntrusiveLink release body; EclRuntimeLifetime 12/12 and 130/130 affected units across 17 scoped source objects, with no whole-graph replay.
- [CORE/RECON-1246 — Enemy 609/610/611/612 shot-command branch executed in maintained root host](evidence/ENEMY_41967_609_612_SHOT_COMMAND_SOURCE_FRONTIER.md) — removes the false-returning test stub; real writable-shot COW selector and PMR BulletCommand vector run under ASan/UBSan; all four opcode modes and partial-write exception behavior; original 1,457B/314-instruction/29-E8 branch plus 26 ordered natural-C++ COFF relocations verified; 2/2 selector and 3/3 metadata dependency replays.
- [CORE/RECON-1247 — Enemy Laser opcodes 702/703/711/713 executed in maintained root host](evidence/ENEMY_41967_LASER_702_703_711_713_SOURCE_FRONTIER.md) — 2,699 native bytes / 607 CFG heads / 62 E8 calls; real LaserType0/1/2/3 lifetimes, writable-shot COW, PMR command copies and late Context retargeting under ASan/UBSan; capture-only factory boundary; 47 ordered COFF relocations; LaserParameters 12/12 and LaserFactory 1/1 exact replays.
- [CORE/RECON-1248 — Enemy ECL opcode 621 mesh-owner lifecycle executed in maintained root host](evidence/ENEMY_41967_621_MESH_OPCODE_SOURCE_FRONTIER.md) — removes the false-returning stub; real allocator templates and EnemyMeshOwner destructor; positive/zero/negative radius, owner replacement and operand-exception order; renderer-dependent RenderMesh ctor/dtor and allocator startup remain host fixtures; original 346B/70-head/7-E8 case and seven COFF relocations verified; EnemyMesh 7/7, MeshInterfaces 10/10 and MeshResourceAccess 8/8 affected exact replays.
- [CORE/RECON-1249 — Enemy ECL opcode 614 queue-copy branch executed in maintained root host](evidence/ENEMY_41967_614_QUEUE_COPY_SOURCE_FRONTIER.md) — removes the false-returning stub; real PMR forward_list and exact 119B typed record assignment; full record/shared metadata ownership, self-assignment, destination/source growth and second-operand exception-before-mutation; original 572B/129-head/19-E8 case and ordered natural-C++ COFF calls; assignment leaf replay 1/1 exact.
- [CORE/RECON-1250 — Enemy ECL opcode 712 rectangle bullet cancellation executed in maintained root host](evidence/ENEMY_41967_712_BULLET_CANCEL_SOURCE_FRONTIER.md) — original 196B/42-head/9-E8 case with all call sites/targets pinned; real 707B rectangle-cancel Boss and 669B geometry execute under ASan/UBSan; rotated geometry, state/field gates, viewport filter and operand exception; opcode 518 also links real 242B cancel-all/19B active-list; 456B pool resolver and 662B Bullet::cancel remain host boundaries; five affected-only exact replays pass.
- [CORE/RECON-1251 — Enemy ECL opcode 620 shared queued-vector update integrated into the maintained root host](evidence/ENEMY_41967_620_SHARED_QUEUED_VECTOR_SOURCE_FRONTIER.md) — original 250B/57-instruction/8-E8 branch; real ensure-only shared_shot and std::pair access; ordered X/Y writes, -990.0f boundary, COMISS/JBE NaN semantics and second-operand exception under ASan/UBSan; 47-unit locked-profile COFF/root-host verifier passes; parent remains NONEXACT and receives no byte credit.
- [CORE/RECON-1264 — Enemy opcodes 605–608 queued-shot properties](evidence/ENEMY_41967_605_608_QUEUED_SHOT_PROPERTIES_SOURCE_FRONTIER.md) — four original inline cases, 705B/164 x86/31 E8; shared speed/count fields, writable pair-second metadata COW stores, exact selector/case hash/call-map/store-width checks, and ASan/UBSan operand-order/exception coverage; parent remains NONEXACT.
- [CORE/RECON-1252 — Enemy ECL opcode 618 shared queued-polar update integrated into the maintained root host](evidence/ENEMY_41967_618_SHARED_QUEUED_POLAR_SOURCE_FRONTIER.md) — original 243B/55-instruction/10-E8 branch; real ensure-only shared_shot, std::pair extraction, Vector3 constructor and polar leaf; exact integer/float/float read order, XY-only writes, Z/vector_40 preservation, shared metadata ownership and second-float exception-before-growth; native PE, COFF and ASan/UBSan root-host checks pass; parent remains NONEXACT and receives no byte credit.
- [CORE/RECON-1265 — LaserController::find_laser native 230B leaf](evidence/LASER_CONTROLLER_FIND_LASER_230_SOURCE_FRONTIER.md) — exact 230B/70-instruction/11-E8 native body at 0x00498FF0; shared caller references from Enemy opcodes 704–710 and 714; natural intrusive-list iteration, +0x8C handle compare, second node_value return call, both iterator cleanup paths; i386 COFF and ASan/UBSan root-host lookup tests pass; all eight caller fragments 704–710/714 now have natural C++ source and focused root coverage; the 41,967B parent remains NONEXACT.
- [CORE/RECON-1266 — Enemy ECL opcode 704 Laser position lookup](evidence/ENEMY_41967_704_LASER_POSITION_LOOKUP_SOURCE_FRONTIER.md) — original selector-156 inline case 176B/37 x86/six E8 plus conditional `set_position` vcall; Context capture before integer handle read, real `LaserController::find_laser`, Vector3 and ordered float operands 1/2; live Context retarget, miss and exception-before-mutation tests under ASan/UBSan; locked-profile COFF order verified; siblings 705–710 and 714 are now restored as inline source fragments; the 41,967B parent remains NONEXACT.
- [CORE/RECON-1267 — Enemy ECL opcodes 705–710 Laser mutation fragments](evidence/ENEMY_41967_705_710_LASER_MUTATIONS_SOURCE_FRONTIER.md) — six inline cases, 724B/158 x86/31 E8 plus one virtual slot-0x44 erase; 705 three-word +0x704 Vector3, 706–709 conditional +0x7C/+0x78/+0x70/+0x714 setters, 710 erase-before-handle-clear; six natural C++ Laser setter leaves strictly replay 172/172 bytes in 6/6 units; native selector/hash/call maps, COFF relocation order and ASan/UBSan root behavior pinned; 41,967B parent remains NONEXACT.
- [CORE/RECON-1268 — Enemy ECL opcode 714 Laser parameter-flag virtual setter](evidence/ENEMY_41967_714_LASER_PARAMETER_FLAG_SOURCE_FRONTIER.md) — original selector-166 branch 136B/29 x86/four E8 plus slot-0x0C vcall; Context/handle/find order, vtable target capture before integer operand 1, miss/throw suppression and vptr-retarget root regression; Beam bit-zero flag at +0x730 naturally reconstructed (39/42 bytes, not strict exact); three non-Beam vtables share a 13B no-op physical target folded with an existing STL identity; parent remains NONEXACT.
- [CORE/RECON-1269 — StageResource variable-record selector whole 133B strict exact](evidence/STAGE_RESOURCE_RECORD_SELECTION_EXACT.md) — original variable-stride record scan, negative sentinel, kind/id match, selected offset and Timer assignment; all 133 bytes and the sole Timer assignment relocation replay exactly; StageResource subsystem known, origin remains unknown; Enemy opcodes 622–626/631 integrated into the partial root host.
- [CORE/EXACT-1252–1257 — six Laser mutation setter leaves](evidence/LASER_MUTATION_SETTER_LEAVES_EXACT.md) — `Laser::set_handle`, `set_parameter_vector_704`, `set_angle`, `set_parameter_field_714`, `set_field_7c` and `set_speed`; all 172 native bytes strictly replay in six natural C++ units from one cold object with zero relocations; these are the exact leaves used by Enemy opcodes 705–710, not parent-byte credit.
- [CORE/RECON-1253 — Enemy ECL opcode 617 Player-relative angle calculation integrated into the maintained root host](evidence/ENEMY_41967_617_PLAYER_ANGLE_SOURCE_FRONTIER.md) — original 203B/41-instruction/8-E8 branch; real Context::player, Player::position_ref, atan2 and float-destination paths; two live Player lookups preserve Context retargeting between operands; direct atan2(0,0)==0 semantics, real Player fixtures and second-operand exception preservation under ASan/UBSan; 17/17 affected Context/DamageQueryProtocol exact replays, 47 locked-profile COFF units and 111 focused host sources pass; shared 17B +4 getter is not double-credited and parent remains NONEXACT.
- [CORE/RECON-1254 — Enemy ECL opcode 616 paired Bullet/Laser radial cancellation integrated into the maintained root host](evidence/ENEMY_41967_616_BULLET_LASER_RADIAL_CANCEL_SOURCE_FRONTIER.md) — original 175B/37-instruction/7-E8 branch; real 320B BulletController::cancel_near and 288B LaserController::cancel_near Bosses; live position aliasing during Bullet traversal, Context retargeting before Laser phase, state filters, virtual circle-cancel arguments and radius exception-before-side-effects under ASan/UBSan; 47 locked-profile i386 COFF units and 111 focused host sources pass; Bullet::cancel and concrete Laser::cancel_circle remain explicit test boundaries; parent NONEXACT.
- [CORE/RECON-1255 — Enemy ECL opcodes 627/628 capped Bullet/Laser radial cancellation](evidence/ENEMY_41967_627_628_CAPPED_RADIAL_CANCEL_SOURCE_FRONTIER.md) — two original 182B/39-instruction/7-E8 cases; real 401B strict-exact BulletController::cancel_near_limited and 288B LaserController::cancel_near Bosses; native mode 0 / limit 99,999 / effects 0 then Laser mode 0 / argument 1; state/field filters, effect-bit reset, live Context/position retargeting and radius exception under ASan/UBSan.
- [CORE/RECON-1256 — Enemy ECL opcode 632 borrowed BulletCommand script pointer](evidence/ENEMY_41967_632_BORROWED_SCRIPT_POINTER_SOURCE_FRONTIER.md) — original 252B/62-instruction/10-E8 case; both integer indexes before writable metadata COW, real PMR vector size/resize/index, borrowed EclInstruction+0x1C pointer publication, old-command preservation and second-index exception before COW/growth; locked-profile COFF and maintained root host pass.
- [CORE/RECON-1257 — Enemy ECL opcode 619 writable metadata radial offset](evidence/ENEMY_41967_619_WRITABLE_METADATA_RADIAL_OFFSET_SOURCE_FRONTIER.md) — original 148B/35-instruction/7-E8 case; real writable_shot COW, ordered pair extraction, COW-before-float and exception-after-clone/before-store under ASan/UBSan.
- [CORE/RECON-1258 — Enemy ECL opcode 633 writable queued-record decrement](evidence/ENEMY_41967_633_WRITABLE_QUEUED_RECORD_DECREMENT_SOURCE_FRONTIER.md) — original 163B/41-instruction/6-E8 case; real writable_shot COW, ordered pair extraction, uint32 wrap/signed high-bit clamp and selector-exception-before-COW under ASan/UBSan.
- [CORE/RECON-1259 — Enemy ECL opcode 629 callback-table Bullet clearing](evidence/ENEMY_41967_629_BULLET_CLEAR_CALLBACK_SOURCE_FRONTIER.md) — original 46B indirect callback branch and table at 0x56FE8C; both natural-C++ callback Bosses now strictly replay their complete 758B/291B bodies (205/86 x86; 38/21 relocations; 606/207 ordinary bytes); the first Boss's ten INT3 alignment bytes are separately excluded; real AnimationHandle, rotated geometry, Bullet iterator/Timer/color/field and Player scale side effects remain covered by ASan/UBSan.
- [CORE/RECON-1260 — Bullet::set_timer_4d8 39B strict-exact wrapper](evidence/BULLET_TIMER_4D8_SETTER_EXACT.md) — all 35 non-relocation bytes match the original PE; one REL32 at +0x1C targets exact Timer::operator=(float) at 0x47C5F0; used by both opcode-629 callbacks.
- [CORE/RECON-1262 — Enemy opcode-629 callback Bosses strict exact](evidence/ENEMY_41967_629_BULLET_CLEAR_CALLBACK_SOURCE_FRONTIER.md) — complete 758B rotated-rectangle and 291B all-Bullet callback functions replay from natural C++; all 59 original relocation fields and 813 ordinary bytes match (205/86 instructions), with the rectangle function's 10B INT3 alignment tail explicitly outside the source extent.
- [CORE/RECON-1263 — EnemyState::spawn_from_opcode 653B Boss strict exact](evidence/ENEMY_SPAWN_FROM_OPCODE_653_STRICT_EXACT.md) — whole 653B/192-instruction native function, all 577 ordinary bytes and 19 relocation destinations strictly replay; identity C++ float casts preserve both original outgoing stack-slot/load sequences; source origin remains unknown and no authored byte credit is claimed.
- [CORE/RECON-1261 — Enemy ECL opcode 630 score popup](evidence/ENEMY_41967_630_SCORE_POPUP_SOURCE_FRONTIER.md) — original 109B/24-instruction/5-E8 case; real Session score accounting, Context +0x1C ItemRewardPopupQueue, live Enemy position and strict-exact 255B enqueue Boss; negative -1 marker, Context retarget and operand exception tests pass.
- [CORE/RECON-1203 — FrontInf dialogue release wrapper and Dialogue destroy_at helper strict exact](evidence/FRONT_DIALOGUE_RELEASE97_STRICT_EXACT.md) — 97B release wrapper plus 16B std::destroy_at helper, all original relocation targets and one-object cold replay; original receiver owner remains unknown and the 626B parent remains open.
- [CORE/RECON-1204 — SoundInf command queue writer and exact indexed-view leaf](evidence/SOUND_INF_ENQUEUE_323_NATIVE_FRONTIER.md) — natural C++ source for the 328B/31-slot queue writer (324B candidate, NONEXACT) plus the exact 23B SoundCommand array accessor and ASan/UBSan queue test.
- [CORE/RECON-1194/1195 — shared 66B IntrusiveList prepend boundary](evidence/INTRUSIVE_LIST_PREPEND_66_SHARED_CALLER_FRONTIER.md) — 15 physical callers, both original E8 roles, and a natural C++ candidate at 56/58 ordinary bytes; explicitly reconstructed, not strict exact.
- [CORE/RECON-1193 — Card tick callback execution chain exact](evidence/CARD_TEXT_CALLBACK111_STRICT_EXACT.md) — original 34B callback operator selects Card::info_handles[1] and calls the exact 22B event-4 wrapper.
- [CORE/RECON-1192 — Card tick erased-target vtable strict exact](evidence/CARD_TEXT_CALLBACK111_STRICT_EXACT.md) — all six original `_Func_impl_no_alloc` virtuals plus the 14B std::invoke bridge; `_Move` verified with its original 5B alignment span.
- [CORE/RECON-1191 — nested Card tick erased-target constructor exact](evidence/CARD_TEXT_CALLBACK111_STRICT_EXACT.md) — original 53B `_Func_impl_no_alloc<NativeCardTickCallback>` constructor with both E8 targets and vtable HIGHLOW.
- [CORE/RECON-1190 — nested Card text callback callable boundaries exact](evidence/CARD_TEXT_CALLBACK111_STRICT_EXACT.md) — original 102B NativeCardTickCallback std::function constructor and 90B _Reset, including both std::forward calls to 0x0040B280.
- [CORE/RECON-1188 — Card callable constructor and Reset strict exact](evidence/CARD_TEXT_CALLABLE_TEST7_STRICT_EXACT.md) — original 102B std::function constructor and 65B _Reset now exact with the original std::forward E8 to the shared 8B helper.
- [CORE/RECON-1187 — original 108B PMR string move constructor strict exact](evidence/CARD_TEXT_PAYLOAD_MOVE64_STRICT_EXACT.md) — whole 108/108 bytes, five original REL32 target roles and real 8B allocator std::move forwarding call; the 64B Card capture move remains exact.
- [CORE/RECON-1029 — original 64B Card text payload move constructor strict exact](evidence/CARD_TEXT_PAYLOAD_MOVE64_STRICT_EXACT.md) — true 66B wrapper E8, PMR move target and real copyable 36B capture; original generic/compiler ownership uncredited.

- [CORE/RECON-1030 — source-present 1,896B Card start real callable/ASCII task producer frontier](evidence/CARD_START1896_TEXT_TASK_CONSTRUCTION_FRONTIER.md) — directly constructed `std::function` prvalue into independently exact 153B lock-18 queue; current parent 1,750B/478 x86, original 1,896B/512 remains NONEXACT.

- [CORE/RECON-1031 — native 22B Card text capture PMR name getter whole exact](evidence/CARD_TEXT_CAPTURE_CSTR22_STRICT_EXACT.md) — true 111B callback original E8 +0x10, source `text.c_str()` with original PMR E8, 6/6 localized strict units, original generic source owner uncredited.

- [CORE/RECON-1032 — full original 155B Renderer dynamic D3D9 texture Boss now whole strict exact](evidence/ANIMATION_DYNAMIC_TEXTURE_155_STRICT_EXACT.md) — real native vtable-then-format local evaluation, 51 instructions, two original E8/five HIGHLOW, complete 155/155 natural C++20 and canonical exact. +155 game-authored bytes.

- [CORE/RECON-1034 — whole original 7B std::function callable test strict exact](evidence/CARD_TEXT_CALLABLE_TEST7_STRICT_EXACT.md) — real native 65B `_Reset` caller E8, complete 7/7 std::_Test_callable from existing Card-start source owner, generic source credit withheld.

- [CORE/RECON-1035 — complete original 578B text-rendering Boss source and five SSE-operand-byte frontier](evidence/ASCII_TEXT_RENDER578_NATIVE_FRONTIER.md) — real 111B Card callback E8, 294B submit thiscall ABI, 11 native E8/8 PE HIGHLOW, 578B/139-instruction C++ source 497/502 ordinary bytes. NONEXACT, no authored-game credit.

- [CORE/RECON-1036 — native 93B std::function copy and 20B destructor whole strict exact](evidence/ASCII_FUNCTION_COPY_DTOR_93_20_STRICT_EXACT.md) — real 578B ASCII render parent E8s, original two EH/HIGHLOW and three E8, one scoped canonical object with 2/2 exact, no authored-game credit.

- [CORE/RECON-1037 — original 111B Card text callback whole strict exact and 22B PMR getter receiver correction](evidence/CARD_TEXT_CALLBACK111_STRICT_EXACT.md) — native 4 E8/1 HIGHLOW, actual 0x00FFFFFF layer and c_str on capture+4; complete 111/111 and corrected 22/22 strict, 8/8 scoped units, +111 game-authored bytes.

- [CORE/RECON-1038 — whole exact 54B PMR String_val `_Myptr` below Card callback](evidence/CARD_TEXT_STRING_MYPTR54_STRICT_EXACT.md) — genuine 22B `c_str` original caller, two native E8 to already exact 42B/8B leaves, 3/3 canonical scope and 54/54 native bytes, generic source provenance uncredited.

- [CORE/RECON-1040 — complete-source native 294B Renderer text submit Boss, two real core paths](evidence/ASCII_TEXT_SUBMIT294_TYPED_NATIVE_FRONTIER.md) — original 294B/106 i386, 7 E8/2 HIGHLOW, 578B parent E8, natural by-value task and packed 8B result C++20 319B/112-i386 frontier, NONEXACT.

- [CORE/RECON-1041 — four whole-original standard function base helpers, 25/71/20/30B exact](evidence/ASCII_STD_FUNCTION_BASE_25_71_20_30_EXACT.md) — natural 578B text renderer source instantiates 146 bytes of standard runtime, actual 93B/20B parent native edges, full six-unit exact replay in existing one provider, zero authored-game credit.

- [CORE/RECON-1042 — complete 104B game-authored glyph canvas format fallback whole exact](evidence/GLYPH_CANVAS_FORMAT104_STRICT_EXACT.md) — authentic 2,227B text Boss E8, three original 681B surface-initializer calls and pixel-format fallback branches, full 104/104 natural C++20, +104 authored-game bytes.

- [CORE/RECON-1043 — three whole-exact 20B TH20 glyph canvas field getters](evidence/GLYPH_CANVAS_ACCESSORS_20_20_20_STRICT_EXACT.md) — original 2,227B and 2,245B glyph/text boss physical E8 calls, true HDC/pixel/stride receiver offsets, 4/4 exact in one canonical object, +3 authored/60B.

- [CORE/RECON-1044 — whole original 681B GDI glyph surface creation Boss typed source frontier](evidence/GLYPH_CANVAS_CREATE681_NATIVE_FRONTIER.md) — real 108B BITMAPV4HEADER, four native E8/four HIGHLOW, all three actual GDI IAT sites exact in source, maintained 684B/176-i386 candidate; original 104B fallback parent E8x3, NONEXACT.

- [CORE/RECON-1045 — whole exact 82B glyph pixel-format lookup](evidence/GLYPH_PIXEL_FORMAT_LOOKUP82_STRICT_EXACT.md) — six real 24B format descriptors/signed -1 sentinel, three native HIGHLOW and exact 681B caller E8, 82/82 original C++20, +82 game-authored bytes.

- [CORE/RECON-1046 — complete original 182B GDI glyph canvas cleanup whole strict exact](evidence/GLYPH_CANVAS_RELEASE182_STRICT_EXACT.md) — real original 681B parent E8, three genuine GDI import HIGHLOW, source bool return corrected from earlier void, 6/6 affected units exact, +182 authored bytes.

- [CORE/RECON-1047 — original whole 124B glyph canvas owner constructor strict exact](evidence/GLYPH_CANVAS_CONSTRUCTOR124_STRICT_EXACT.md) — physical 0x124-byte allocation, native 73B wrapper and 2,227B text Boss parent E8s, full 124/124 typed owner initialization and +124 authored bytes.

- [CORE/RECON-1048 — original 73B glyph canvas allocator preclear ABI frontier](evidence/GLYPH_CANVAS_ALLOCATOR73_NATIVE_FRONTIER.md) — real 2,227B glyph text Boss caller, native new(0x124)/31B preclear/124B constructor E8 graph; normal C++20 new/placement trials still NONEXACT, no new exact or authored credit.

- [CORE/RECON-1050 — original whole 681B GDI bitmap surface Boss source exact](evidence/GLYPH_CANVAS_CREATE681_STRICT_EXACT.md) — native 108B BITMAPV4HEADER, real committed-format switch and meaningful pixel-writer lifetime, all four E8/four HIGHLOW, pinned 681/681 and +681 game-authored bytes. Historical 684B nonexact hypothesis superseded.

- [CORE/RECON-1051 — 20B whole-exact GDI glyph canvas width getter](evidence/GLYPH_CANVAS_WIDTH20_STRICT_EXACT.md) — complete original native 2,245B glyph compositor four E8 calls, width at actual owner+0x104, full 20/20 and 8/8 affected unit replay, +20 authored-game bytes.

- [CORE/RECON-1052 — complete-source 2,245B glyph mask compositor plus four strict-exact PMR vector children](evidence/GLYPH_MASK_COMPOSITE2245_NATIVE_AND_VECTOR_EXACT.md) — original 612 x86/37 E8/5 HIGHLOW, two actual alpha formats and reflected outline stencils, 1,961B typed main NONEXACT; four original vector template heads 135B exact, 12/12 focused units and no authored-game credit.

- [CORE/RECON-1053 — native whole 22B ARGB4444 glyph color default constructor strict exact](evidence/GLYPH_PACKED_COLOR4444_CTOR22_STRICT_EXACT.md) — actual 2,245B compositor E8 +0x505, true 16-bit packed-color initialization, natural 22/22 with 5/5 source-scoped units, +22 authored-game bytes, no parent credit.

- [CORE/RECON-1054 — four PMR glyph vector lifecycle helpers 10/24/43/153B whole strict exact](evidence/GLYPH_MASK_PMR_LIFECYCLE_10_24_43_153_STRICT_EXACT.md) — real original E8 chain beneath 63B vector ctor/20B destructor, 230 distinct native STL bytes and 9/9 focused strict units in existing one object; no authored game credit.

- [CORE/RECON-1055 — native 35B glyph PMR vector insertion two-E8 ABI frontier](evidence/GLYPH_MASK_EMPLACE35_NATIVE_FRONTIER.md) — native 35B/15 vs maintained 34B/14 with both original E8 sites and all non-relocation bytes matching; only native `+0x1C` NOP absent; full 108B/140B/488B bodies also code-byte converged, no whole-parent exact credit.

- [CORE/RECON-1056 — 488B PMR glyph vector growth native Boss frontier and three 16B/165B/81B exact children](evidence/GLYPH_VECTOR_GROWTH_16_165_81_EXACT.md) — native and maintained C++ both 488B/170 with 14/14 E8 positions and every non-relocation code byte matching; two native HIGHLOW fields represented by DIR32; three original exact STL growth children, zero game-authored credit.

- [CORE/RECON-1057 — complete-source native 542B GDI Alpha-processing Boss](evidence/GLYPH_CANVAS_ALPHA542_TYPED_NATIVE_FRONTIER.md) — actual 2,227B text-core caller, three original alpha formats, 4 physical native E8/0 HIGHLOW, meaningful 540B/164-i386 source candidate NONEXACT.

- [CORE/RECON-1059 — whole original 132B glyph text queued job capture strict exact](evidence/GLYPH_TEXT_JOB_CAPTURE132_STRICT_EXACT.md) — real original 2,227B parent E8, borrowed const std::function input and one copy93 E8, 132/132B plus 7/7 scoped units, +132 game-authored bytes.

- [CORE/RECON-1058 — complete-source 2,227B GDI glyph text core Boss frontier](evidence/GLYPH_TEXT_CORE2227_TYPED_NATIVE_FRONTIER.md) — native entire 470 instructions, 25 E8/43 HIGHLOW, full font/CP932/GDI/outline/alpha/queued-job pipeline, 2,052B/481 typed source remains NONEXACT.
- [2,227B Glyph text GDI color, native horizontal mutation and full switch-table frontier](evidence/GLYPH_TEXT_CORE2227_COLOR_AND_CANVAS_ABI_FRONTIER.md) — current 2,316B full contribution, 15/25 original E8 positions and 41/43 body data locations aligned; source-present NONEXACT.
- [2,227B Glyph text queued-task ABI frontier](evidence/GLYPH_TEXT_CORE2227_QUEUE_TASK_ABI_FRONTIER.md) — original 8B identity helper, 132B capture, 102B function producer, 56B queue, native EH lifetimes and full-body rejected source variations.

- [CORE/RECON-1060 — exact 56B native glyph text queue bridge with borrowed std::function](evidence/GLYPH_TEXT_QUEUE_SUBMIT56_STRICT_EXACT.md) — real 2,227B caller, original `_Unfancy` and 151B append E8, whole 56/56, +56 game-authored bytes; 2,227B parent 2,072B source NONEXACT.

- [CORE/RECON-1061 — original 151B PMR glyph list insertion and five 59/125/34/19/48B exact methods](evidence/GLYPH_QUEUE_LIST_59_124_34_19_48_STRICT_EXACT.md) — original 56B queue caller and eight native E8/two HIGHLOW, C++20 `_Emplace` 130B/44 NONEXACT, five original standard helpers 284B whole exact and zero game-authored credit.

- [CORE/RECON-1062 — original 23B glyph render job destructor whole exact](evidence/GLYPH_TEXT_JOB_DTOR23_STRICT_EXACT.md) — actual 2,227B parent E8, 40B std::function at capture+0x30 and native exact 20B library destructor, 2/2 scoped glyph job units, +23 authored-game bytes.

- [CORE/RECON-1063 — original 294B text submit Boss now two NOPs from native exact](evidence/ASCII_TEXT_SUBMIT294_TWO_NOP_FRONTIER.md) — true packed EDX:EAX into 8B return, all 104 remaining native instructions align after the two real post-dtor NOPs, 292B/104 source vs 294B/106 original, NONEXACT.

- [CORE/RECON-1064 — three PMR glyph vector generic max-size and construct helpers 59B/13B/22B whole strict exact](evidence/GLYPH_PMR_EXTRA_59_13_22_STRICT_EXACT.md) — original 488B growth E8 and 59B allocator limit nested call, 94 additional unique STL machine bytes, one affected canonical provider, no game-authored credit.

- [CORE/RECON-1065 — complete original 542B GDI glyph Alpha Boss WHOLE STRICT EXACT](evidence/GLYPH_CANVAS_ALPHA542_STRICT_EXACT.md) — original 2,227B parent E8, actual BGRA32/RGB555A1/RGBA4444 bitfields, meaningful normal if/else and row-pointer lifetime; natural 542/542, four authentic E8, +542 game-authored bytes.

- [CORE/RECON-1066 — correct TH20 22-HFONT native font table and whole-exact 79B font cleanup](evidence/GLYPH_FONT_ARRAY22_RELEASE79_STRICT_EXACT.md) — native 0x58-byte font array, original 79B game DeleteObject lifecycle, 17B STL array end exact, 5/5 focused replay, +79 game-authored bytes.

- [CORE/RECON-1067 — original whole 274B GDI font text measurement Boss strict exact](evidence/GLYPH_TEXT_MEASURE274_STRICT_EXACT.md) — real 22-HFONT table, CP932/Win32 `GetDC` and text extent plus margins, direct HWND getter lifetime, all 5 E8/8 HIGHLOW, full 274/274 and +274 game-authored bytes.

- [CORE/RECON-1068 — complete 360B native D3D9/GDI glyph texture upload Boss strict exact](evidence/GLYPH_TEXTURE_UPLOAD360_STRICT_EXACT.md) — COM surface lock, native canvas pixel copy, exact cleanup and completion callback, original 9 E8/2 HIGHLOW, 360/360 game authored +360B and separate generic 59/59 callback.

- [CORE/RECON-1069 — unify original 0x58B glyph render job ctor/dtor/D3D9 upload onto one canonical class](evidence/GLYPH_RENDER_JOB_58_NATIVE_UNIFIED.md) — source field +4 is native D3D texture, +0x28 completion pointer, correct 132/23/360B original exact under two affected objects; no new native head or authored byte credit.

- [CORE/RECON-1070 — complete original GDI canvas allocator/destruction graph 97B/16B/49B/62B whole strict exact](evidence/GLYPH_CANVAS_ALLOCATOR_LIFETIME_97_16_49_62_STRICT_EXACT.md) — real 360B D3D9 upload E8 to game allocator, genuine std::destroy_at, scalar deleting dtor and 62B canvas cleanup plus five native INT3 alignment bytes, 10/10 affected exact; +208 authored-game bytes and 16 generic bytes.

- [CORE/RECON-1071 — complete original 73B GDI canvas allocation via real class/noexcept C++ ABI strict exact](evidence/GLYPH_CANVAS_ALLOCATE73_CLASS_NOEXCEPT_STRICT_EXACT.md) — original 2,227B parent E8+0x89, native scalar new/31B folded class init/124B exact ctor; corrected struct-to-class C++ owner and ctor exception contract gives natural 73/73, +73 game-authored bytes.

- [CORE/RECON-1072 — five complete original 47B/58B/59B/17B/16B PMR glyph queue descendants strict exact](evidence/GLYPH_QUEUE_PMR_DESCENDANTS_47_58_59_17_16_STRICT_EXACT.md) — independently attested real E8 chains beneath 158B node ctor and 118B guard dtor, 197 distinct native generic `.text` bytes, 10/10 source-scoped units, zero new game-authored credit.

- [CORE/RECON-1073 — whole exact original 118B PMR queue node guard destructor, complete 123B with five real INT3 bytes](evidence/GLYPH_QUEUE_NODE_GUARD118_STRICT_EXACT.md) — original 151B `_Emplace` E8, 3 native E8/2 HIGHLOW, 118/118 strict coverage and 123/123 full comparison; 11/11 scoped units, 118 generic original bytes and no game-authored credit.

- [CORE/RECON-1074 — original complete 158B glyph task-list node constructor, typed source NONEXACT frontier](evidence/GLYPH_QUEUE_NODE_CTOR158_NATIVE_FRONTIER.md) — original parent 151B `_Emplace` E8 and five native calls including two separate `_Unfancy`, actual 143B/46-i386 STL C++20 source vs 158B/51 native; independently whole exact 34B/47B/118B children, 11/11 scoped units, zero parent credit.

- [CORE/RECON-1075 — original 254B game glyph task queue dispatcher WHOLE STRICT EXACT](evidence/GLYPH_TEXT_QUEUE_PUMP254_STRICT_EXACT.md) — real 12B global PMR list and two game locks, copy front/erase begin/invoke callback, 254B/74 i386, 15 original E8/8 HIGHLOW, 162/162 nonreloc, +254 authored-game bytes.

- [CORE/RECON-1076 — nine nested PMR/std::function glyph task queue helpers, 434B whole exact native STL](evidence/GLYPH_QUEUE_PUMP_NINE_STL_HELPERS_STRICT_EXACT.md) — real original 254B pump E8 to 23B/22B/60B/63B/93B methods plus 33B/70B/44B/26B original descendants, 10/10 focused source units, zero new game-authored credit.

- [CORE/RECON-1077 — correct original 12B global PMR glyph task-list object, not an external pointer](evidence/GLYPH_QUEUE_GLOBAL12_NATIVE_OWNER.md) — four original 254B queue-pump HIGHLOW and original 2,227B producer HIGHLOW +0x820 all point directly to `0x005B66E0`; exact 56B queue submit receiver uses +4 node, 13/13 scoped strict units unchanged.


- [CORE/RECON-1079 — source-correct original 2,245B glyph-mask Boss DIB pixel and live stride lifetime](evidence/GLYPH_MASK_BOSS2245_LIVE_BITMAP_FRONTIER.md) — original nine stride E8/one pixel getter vs old candidate one stride/three pixels, meaningful source 1987B/538/27 E8 → 2041B/557/32 E8, 15/15 scoped helper exact; parent remains NONEXACT.

- [CORE/RECON-1080 — native glyph-mask offset is real two-int32 indexed array, four original folded 22B E8 restored](evidence/GLYPH_MASK_OFFSET_ARRAY2_NATIVE_TYPE.md) — true std::array<int32_t,2> code, 2,245B compositor source 2,061B/545 i386 with 36 E8, all 15 original PMR/color strict units recompiled under corrected template symbol ABI, parent NONEXACT.

- [CORE/RECON-1081 — nine complete original 84B/19B/58B/42B/36B/42B/28B/39B/13B PMR glyph-vector descendant functions](evidence/GLYPH_VECTOR_GROWTH_DEEP_NINE_STRICT_EXACT.md) — native 488B growth, 200B backout-move and 140B no-growth construction parents; complete original 361B generic code, 24/24 local exact units, zero new game-authored credit.

- [Whole 2,245B Glyph mask compositor strict exact](evidence/GLYPH_MASK_COMPOSITE2245_STRICT_EXACT.md) — complete 612-instruction game body, all 37 E8/five HIGHLOW fields, 63B EH code and full 52B state metadata replay; 39/39 affected units retain exactness. One new authored game function / 2,245B.
- [CORE/RECON-1082 — Glyph PMR insertion, growth and rollback chain](evidence/GLYPH_OFFSET_PMR_FIVE_PARENTS_NATIVE_FRONTIER.md) — complete 108B/140B/488B/200B backend, both EH protocols and the seven allocator/tuple/apply functions strictly replay. The game compositor is now separately exact; the public 35B wrapper remains NONEXACT.

- [CORE/RECON-1083 — whole original 368B CP932 file opener and 493B Win32 one-shot file writer game Bosses strict exact](evidence/GAME_FILE_CP932_BOSSES_368_493_STRICT_EXACT.md) — original complete 94/125 i386, lock slot2, UTF16 CP932 and Win32 file operations, natural 368/368 and 493/493 exact, original 18 E8/26 HIGHLOW, +861 authored-game executable bytes.

- [CORE/RECON-1084 — whole original 266B persistent CP932 input ReadFile Boss strict exact](evidence/GAME_FILE_INPUT_READ266_STRICT_EXACT.md) — native global HANDLE at 0x5AE060, original 88B allocation, lock slot2 and exact ReadFile/CloseHandle/error flow, 266/266, 8 E8/11 HIGHLOW, +266 game-authored bytes.

- [CORE/RECON-1114 — whole native 157/157B game filesystem exists STRICT EXACT](evidence/GAME_FILE_EXISTS157_NATIVE_FRONTIER.md) — original input is narrow `const char*` by value, not `std::filesystem::path&`; real 44B `std::filesystem::path<char const*>` ctor emits native `push auto_format=0` and `lea [ebp+8]`. Ordinary C++20 code reproduces all 47 original instructions, seven E8 and three PE HIGHLOW role destinations, **117/117 nonreloc, 157/157 fully relocated bytes**. Historical CORE/RECON-1085 155B path-copy hypothesis superseded; +one game-owned exact head /157 bytes, existing STL children never recredited.

- [CORE/RECON-1087 — complete native 439B D3D9 Renderer texture blit, natural 438B source one true NOP frontier](evidence/ANIMATION_SURFACE_BLIT439_NATIVE_FRONTIER.md) — original six E8/two HIGHLOW, real texture slot lookup, D3DX RECT blit and AddDirtyRect/Release; 438B/157 modern C++ vs 439B/158 original, diagnostic 437/438 normalized code bytes, no false exact credit.

- [CORE/RECON-1088 — original complete 581B D3D9 Renderer surface color-effect Boss, 580B natural C++ source](evidence/ANIMATION_SURFACE_EFFECT581_NATIVE_FRONTIER.md) — original 9 E8/4 HIGHLOW, real texture/RECT/LockRect pixel RGB randomized effect with native existing 92B pulse, signed division and pitch stride; one true original NOP prevents full exact, no invented padding.

- [CORE/RECON-1089 — whole exact 118B game Animation handle rebind Boss and distinct 29B native file getter](evidence/ANIMATION_HANDLE_REFRESH_118_29_STRICT_EXACT.md) — original six E8/one HIGHLOW rebind resolves/stops/re-spawns and assigns actual AnimationHandle struct, alternate game 29B file+0x18 source instead of old file+0x1C; +147 game-authored native bytes.

- [CORE/RECON-1090 — entire 40B real Renderer AnimationFile indexed lookup whole strict exact](evidence/ANIMATION_FILE_BY_INDEX40_STRICT_EXACT.md) — one 42-pointer table at Renderer+0x06000730, original exact folded 22B array-index E8, called by two distinct native 29B Animation file getters, +40 original game-authored bytes.

- [CORE/RECON-1091 — original entire 439B D3D9 Renderer sprite RECT surface blit Boss WHOLE STRICT EXACT](evidence/ANIMATION_SURFACE_BLIT439_STRICT_EXACT.md) — native 6 E8/2 HIGHLOW and complete 439B source, original post-flush NOP naturally emitted through genuine acquired-surface C++ scope, 407/407 ordinary bytes, +439 authored-game original code bytes.

- [CORE/RECON-1092 — original 581B D3D9 Renderer RGB surface effect Boss whole strict exact](evidence/ANIMATION_SURFACE_EFFECT581_STRICT_EXACT.md) — genuine surface/pixel lifetime scope after flush emits original NOP naturally, full 581B/201 i386 with 529/529 ordinary bytes and 9 E8/4 HIGHLOW, three real game random calls, +581 authored game `.text` bytes.

- [CORE/RECON-1093 — original 1,022B AnimationFile resource loader Boss whole strict exact](evidence/ANIMATION_FILE_LOAD1022_STRICT_EXACT.md) — complete 219 i386, 23 E8/12 PE HIGHLOW, narrow 260B `sprintf_s` path, actual allocator-aware PMR filename/stem, group counts and original Renderer 336B parse dependency, 1,022/1,022 full native and +1,022 authored-game bytes.

- [CORE/RECON-1094 — nine whole original 686B filesystem/PMR/CRT helpers from 1,022B AnimationFile loader](evidence/ANIMATION_FILE_PATH_PMR_NINE_STRICT_EXACT.md) — 141B `_Find_extension`, 118B PMR assign, 82B filename/stem, 75B allocator-aware string conversion and other authentic native path functions; 10/10 local exact units, zero authored-game credit.

- [336B Renderer ANM parser: separate native zero and reader-size slots](evidence/ANIMATION_FILE_GROUP336_NATIVE_FRONTIER.md) — corrected 326B/82 candidate preserves all six call/eight data roles and remaining instruction/branch protocol. The native 10B zero store and extra frame allocation remain unresolved; parent stays NONEXACT.

- [CORE/RECON-1096 — whole exact 81B/132B/104B/54B/44B nested AnimationFile filesystem/PMR helpers](evidence/ANIMATION_LOADER_NESTED_FIVE_STL_415_STRICT_EXACT.md) — 415 new distinct generic native bytes, original parent E8 and true 104B security HIGHLOW, 15/15 source-scoped exact receipts, no game-authored credit.

- [CORE/RECON-1097 — original complete 269B Renderer AnimationFile preload/register Boss strict exact](evidence/ANIMATION_FILE_PRELOAD269_STRICT_EXACT.md) — real original lock17/42-file table, exact 67B allocator and 97B release, whole exact 1,022B loader downstream, 269/269, 10E8/9HIGHLOW, +269 game-authored original `.text` bytes.

- [CORE/RECON-1098 — whole original 182B Renderer AnimationFile find/preload/wait game Boss strict exact](evidence/ANIMATION_FILE_FIND_OR_LOAD182_STRICT_EXACT.md) — native 40B lookup/269B preload, real atomic<uint32_t> Boolean poll, exact 182/182 with 7 E8/4 PE HIGHLOW, +182 authored game bytes.

- [CORE/RECON-1099 — original 28B/21B native atomic store/value conversion wrappers strict exact](evidence/ANIMATION_FILE_ATOMIC_28_21_STRICT_EXACT.md) — real 182B game polling parent E8 and two separate atomic-storage original callees; 49B distinct generic code, 3/3 focused units, zero new authored-game credit.

- [CORE/RECON-1100 — whole original 562B D3D9 TextureRecord file-memory upload Boss strict exact](evidence/ANIMATION_TEXTURE_UPLOAD562_STRICT_EXACT.md) — real clipping and scaling, D3DXCreateTexture+LoadSurfaceFromFileInMemory, original explicit NONE=1/0x30004 filter branch, 562/562 native with 486/486 ordinary bytes and six E8/thirteen PE HIGHLOW, +562 authored game bytes; 2,745B finalizer remains independent.

- [CORE/RECON-1101 — original 2,745B Renderer four-format texture alpha-fringe finalizer game Boss](evidence/ANIMATION_TEXTURE_FINALIZER2745_NATIVE_FRONTIER.md) — real 759 native x86, 17 E8/3 PE HIGHLOW and separate original switch tables; meaningful natural D3D9/texel C++ source 2,558B contribution, still NONEXACT and no authored-game credit; exact 562B caller preserved.

- [CORE/RECON-1102 — original four custom Renderer BGRA/ARGB alpha-fringe texel kernels, 692B whole exact and game-origin correction](evidence/ANIMATION_TEXEL_FOUR_GAME_ORIGIN_692_STRICT_EXACT.md) — existing REF-042 4/4 exact units, newly established exclusive original 2,745B Renderer parent four E8 per format, medium-confidence authored-game attribution (4 heads/692B recategorized; zero newly matched units), parent still NONEXACT.

- [CORE/RECON-1103 — original entire 2,745B/759-i386 Renderer D3D9 alpha-fringe texture finalizer WHOLE STRICT EXACT](evidence/ANIMATION_TEXTURE_FINALIZER2745_STRICT_EXACT.md) — natural original RGB pixel-array/chained resets/signed pitch/byte truncation, 17 E8 and 3 in-code PE HIGHLOW, all five original post-return jump-target HIGHLOW; 2,798/2,798 full actual PE and COFF comparison, +2,745 authored-game bytes (53B attached table not credited).

## Reading order for outstanding original Bosses

- **Historical 508B/511B primary and secondary Renderer list source-nonexact
  investigation — SUPERSEDED by [CORE/RECON-1110 whole exact](evidence/ANIMATION_RENDERER_LIST_508_511_STRICT_EXACT.md):**
  [whole original native and 10B compiler-tag frontier](evidence/ANIMATION_RENDERER_LIST_UPDATE_508_511_NATIVE_FRONTIER.md);
  complete two-pass C++ loops exist and both physical E8/HIGHLOW sets are verified,
  but no exact credit from normalized bytes;
  [original 40B/42B helper and already-exact 63B/61B leaf audit](evidence/ANIMATION_RENDERER_LIST_HELPERS_40_42_NATIVE_FRONTIER.md).
- **12,140B Bullet extended command — [ordinary COFF exact](evidence/BULLET_12140_STRICT_EXACT.md).**
  Earlier evidence: [natural-C++ dispatcher frontier: 34/34 primary entries represented](evidence/BULLET_12140_PARTIAL_CPP_DISPATCHER_FRONTIER.md),
  [command-13/18/24 metadata-fire, angle/speed, and Enemy creation branches](evidence/BULLET_12140_PRIMARY_OPCODE_34_OF_34_RESTORED.md),
  [command-9 BulletStyle/Animation/Enemy-file branch and 14 original E8 sites](evidence/BULLET_12140_COMMAND9_STYLE_ANIMATION_FRONTIER.md),
  [full native three-switch CFG](evidence/BULLET_12140_THREE_SWITCH_NATIVE_CFG_RECONSTRUCTION.md),
  and [210-call original PE verifier](../scripts/verify-bullet-command-call-coverage.py).
- **41,967B Enemy ECL — [strict exact body, tables, read-only data and EH](evidence/ENEMY_41967_DISPATCH_STRICT_EXACT.md).**
  [Dispatcher reconstruction checkpoints](evidence/ENEMY_41967_DISPATCH_TABLE_FRONTIER.md),
  [original opcode graph and 702/703/711/713 Laser paths](evidence/ENEMY_41967_NATIVE_LASER_OPCODE_CASE_GRAPH.md),
  [natural-C++ 702/703/711/713 Laser fragments](evidence/ENEMY_41967_LASER_702_703_711_713_SOURCE_FRONTIER.md),
  [natural-C++ 609/610/611/612 queued shot-command fragment](evidence/ENEMY_41967_609_612_SHOT_COMMAND_SOURCE_FRONTIER.md),
  [natural-C++ 700/701 queued-parameter fragment](evidence/ENEMY_41967_700_701_QUEUED_PARAMETERS_SOURCE_FRONTIER.md),
  [natural-C++ 602/603/604 ensure-only parameter fragment](evidence/ENEMY_41967_602_604_SHARED_PARAMETERS_SOURCE_FRONTIER.md),
  [natural-C++ 600/601 queued reset and Bullet fire fragments](evidence/ENEMY_41967_600_601_SHOT_FIRE_SOURCE_FRONTIER.md),
  [natural-C++ 614 whole queued-record copy fragment](evidence/ENEMY_41967_614_QUEUE_COPY_SOURCE_FRONTIER.md),
  [natural-C++ 632 borrowed ECL script pointer fragment](evidence/ENEMY_41967_632_SCRIPT_POINTER_SOURCE_FRONTIER.md),
  [natural-C++ 621 EnemyMeshOwner/RenderMesh lifecycle fragment](evidence/ENEMY_41967_621_MESH_OPCODE_SOURCE_FRONTIER.md),
  [natural-C++ 555 sound and AnimationFile spawn fragment](evidence/ENEMY_41967_555_ANIMATION_SPAWN_SOURCE_FRONTIER.md),
  [natural-C++ 553/554 Context/controller setter fragments](evidence/ENEMY_41967_553_554_CONTROLLER_SETTERS_SOURCE_FRONTIER.md),
  [natural-C++ EnemyPattern opcodes 506/507/508/509/510/556/567/568/572 and 621B/136-head native case map](evidence/ENEMY_41967_PATTERN_506_510_556_567_568_572_SOURCE_FRONTIER.md),
  [natural-C++ 20 bounds/health/controller/state cases 500–559/563/564/566; 1,759B/360-head/51-E8 native case map](evidence/ENEMY_41967_CONTROL_500_559_HEALTH_SELECTION_SOURCE_FRONTIER.md),
  [natural-C++ controller selection/clear cases 520/525/545/565/573; 289B/65-head/17-E8 native map and real list-clear callers](evidence/ENEMY_41967_CONTROLLER_520_525_545_565_573_SOURCE_FRONTIER.md),
  [natural-C++ timer/mode/runtime-time cases 538/540/541/542/574; 594B/123-head/14-E8 native map](evidence/ENEMY_41967_TIME_538_540_541_542_574_SOURCE_FRONTIER.md),
  [natural-C++ Card/health cases 523/536/537/561/562; 235B/52-head/11-E8 native map and real Card setters](evidence/ENEMY_41967_CARD_523_536_537_561_562_SOURCE_FRONTIER.md),
  [natural-C++ sound/dialogue cases 516/519; 122B/28-head/five-E8 native map and special return gate](evidence/ENEMY_41967_SOUND_DIALOGUE_516_519_SOURCE_FRONTIER.md),
  [natural-C++ 4-way/8-way integer/float parameter copies 529/530/570/571; 1,262B/268-head/48-E8 native case map](evidence/ENEMY_41967_DYNAMIC_PARAMETER_529_530_570_571_SOURCE_FRONTIER.md).
  The original **39,470B Animation VM update** is also source-absent;
  see [source ownership](SOURCE_MAP.md).
- **Renderer text formatting ABI:**
  [narrow CRT path, 0x500-byte buffers, four complete canonical units and unchanged Renderer EH sections](evidence/RENDERER_TEXT_NARROW_CRT_ABI.md).
- **5,993B Animation Draw — SOURCE-PRESENT, NONEXACT:**
  [current native width preparation, shared return and complete 24B case accounting](evidence/ANIMATION_DRAW_BOSS_5993_MODE45_MODE46_RETURN_FRONTIER.md#2026-11-26-native-width-preparation-and-one-zero-result-return),
  [target compiler/volatile-access metadata, 19.10/19.44 and actual LTCG/real-getter controls](evidence/ANIMATION_DRAW_BOSS_5993_COMPILER_CONTEXT.md),
  [mode35/36 original Ghidra expression order, write-only x87 spill and register-operand evidence](evidence/ANIMATION_DRAW_BOSS_5993_MODE35_MODE36_GHIDRA_DECOMP.md),
  [mode35/36 width-order, first-return local and compiler-profile experiments](evidence/ANIMATION_DRAW_BOSS_5993_MODE35_MODE36_WIDTH_ORDER_EXPERIMENTS.md),
  [live source and compiled half-height order](evidence/ANIMATION_DRAW_BOSS_5993_MODE45_MODE46_RETURN_FRONTIER.md#2026-11-26-reconcile-live-source-and-enforce-compiled-half-height-order),
  [shifted arithmetic windows, division phases and discarded-result controls](evidence/ANIMATION_DRAW_BOSS_5993_MODE45_MODE46_RETURN_FRONTIER.md#2026-11-26-distinguish-shifted-arithmetic-from-native-division-order),
  [inline temporary ownership, value/reference discards and float caller controls](evidence/ANIMATION_DRAW_BOSS_5993_MODE45_MODE46_RETURN_FRONTIER.md#2026-11-26-inline-parameter-temporaries-and-caller-ownership-controls),
  [half/getter stack ownership, scheduling and inline half-return controls](evidence/ANIMATION_DRAW_BOSS_5993_MODE45_MODE46_RETURN_FRONTIER.md#2026-11-26-half-value-ownership-versus-instruction-scheduling),
  [return narrowing, language/expression order and discarded-value controls](evidence/ANIMATION_DRAW_BOSS_5993_MODE45_MODE46_RETURN_FRONTIER.md#2026-11-26-scalar-language-and-expression-order-controls),
  [complete first-result slot footprints, SSE and floating-environment controls](evidence/ANIMATION_DRAW_BOSS_5993_MODE45_MODE46_RETURN_FRONTIER.md#2026-11-26-complete-slot-footprints-and-floating-environment-controls),
  [mode45/46 temporary lifetimes and common-return frontier](evidence/ANIMATION_DRAW_BOSS_5993_MODE45_MODE46_RETURN_FRONTIER.md),
  [mode35/36 x87 return-spill, SSE operand and full-body compiler probes](evidence/ANIMATION_DRAW_BOSS_5993_MODE35_X87_PROBES.md);
  [earlier native x87/stack frontier](evidence/ANIMATION_DRAW_BOSS_5993_NATIVE_LENGTH_AND_STACK_FRONTIER.md)
  and [independent target-role verifier](../scripts/verify-animation-draw-boss-source-roles.py).
  The [3,159B quad-submit parent](evidence/ANIMATION_QUAD_SUBMIT_3159_STRICT_EXACT.md)
  and other render children are **already exact**, not the dispatcher.
- **827B polygon dynamics — WHOLE STRICT EXACT:**
  [entire 827B original Boss 31 E8/10 HIGHLOW full strict exact](evidence/ANIMATION_POLYGON_DYNAMICS_827_STRICT_EXACT.md);
  [earlier 62/61 `std::array` dropped-range reconstruction and four strict 16B/93B helpers](evidence/ANIMATION_POLYGON_DROP_VIEW_62_61_NATIVE_EXACT.md);
  [original 31-E8 /10-HIGHLOW graph and seven earlier strict range leaves](evidence/ANIMATION_POLYGON_DYNAMICS_827_TICK140_ITERATORS_STRICT_FRONTIER.md).
  Its [140B native parent tick](evidence/ANIMATION_POLYGON_DYNAMICS_827_TICK140_ITERATORS_STRICT_FRONTIER.md)
  **is** independently whole exact.
- **104B Motion polygon wrapper — NONEXACT; 1,486B rotated corner — now STRICT EXACT:**
  [ESI lifetime frontier](evidence/ANIMATION_POLYGON_MOTION_CALLERS_76_104_FRONTIER.md),
  [rotated whole strict exact](evidence/ANIMATION_CORNER_ROTATED_1486_STRICT_EXACT.md); [historical original NOP and 96B exact corner table](evidence/ANIMATION_CORNER_AXIS_96_ROTATED_1486_FRONTIER.md);
  [bounded Angle ABI/constructor probes and original 44B two-word helper](evidence/CORNER_1486_ANGLE_ABI_AND_CXX_PAIR44_FRONTIER.md).
- **Player frame / movement:** the [3,111B main](evidence/PLAYER_MAIN3111_STRICT_EXACT.md)
  and [555B movement](evidence/PLAYER_MOVEMENT555_STRICT_EXACT.md) are both whole strict exact.

## Unresolved polygon group ordinary destructor and C++ constructor helper

- [20B native polygon group destructor: real vtable ABI vs `novtable` compiler frontier](evidence/POLYGON_GROUP_DTOR20_NOVTABLE_COMPILER_FRONTIER.md). The historical polygon-derived destructor source was NONEXACT; the **same original physical 20B folded destructor** has since become **whole strict exact** through the single-ODR ribbon-group constructor/destructor chain. A unique polygon-derived C++ ownership identity remains unproven; do not double-credit compiler bytes. The polygon 113B constructor and 49B deleting wrapper remain strict exact.
- [44B original dual-word C++ constructor: five physical callers and 8B folded helper, independently PE-verified](evidence/CORNER_1486_ANGLE_ABI_AND_CXX_PAIR44_FRONTIER.md) via [original-only validator](../scripts/verify-cxx-pair44-native.py). Complete native body/field roles are verified, but source candidate is NONEXACT and origin unproven.

## Original complete 202B/58-i386 3D vector normalize strict exact

- [CORE/RECON-951 — entire native 202B/58-x86 Vector3 epsilon normalization](evidence/ANIMATION_PARTICLE_NORMALIZE202_STRICT_EXACT.md). Original immutable PE 2 E8 and one genuine HIGHLOW to native 0.01f, SSE3 lanes and real `comiss/jbe`, copy near zero versus three divisions. One natural C++20 source **202/202 strict exact**, **+202 authored game code bytes**; source-specific local replay only.

## Three original 39B/26B/23B Renderer generation-counter operations strict exact

- [CORE/RECON-962 — original 39B/26B/23B native 4-byte counter operator chain](evidence/ANIMATION_RENDERER_GENERATION_COUNTER_39_26_23_STRICT_EXACT.md). Independent original PE proves postfix old-value increment, `&=0xFFFF` and `<<16` operations and four genuine 187B parent E8 sites. All three natural shared C++20 implementations **39/39+26/26+23/23 strict exact**, parent 187/187 locally replayed; utility/compiler attribution review, **zero authored game byte credit**.

## Original full 187B RendererPool generation/AnimationHandle registration strict exact

- [CORE/RECON-961 — entire original 187B/56-i386 RendererPool Handle generation](evidence/ANIMATION_RENDERER_HANDLE_REGISTER_187_STRICT_EXACT.md). Six native E8/zero HIGHLOW and four real 72B/75B parent references, original `+0x07D40E88` counter post-increment/AND0xFFFF/zero guard, composed `(generation << 16)|(index&0xFFFF)` into `Animation+0x4C0`. Natural typed C++20 **187/187 strict exact**; four original renderer modes recompiled unchanged 5/5, **+187 authored game code bytes**. Giant pool owner remains non-allocating view.

## Three original generation counter operators whole strict exact

- [CORE/RECON-962 — original 39B/26B/23B counter operations](evidence/ANIMATION_RENDERER_GENERATION_COUNTER_39_26_23_STRICT_EXACT.md). Genuine postfix increment, mask, and highbits shift; four parent E8, no PE relocations, natural C++20 **39/39,26/26,23/23** and 187B parent **187/187**. Proven source code, original authorship under review and no additional authored-game byte credit.

## Original three RendererPool 20B/20B/38B selector/stride members whole strict exact

- [CORE/RECON-960 — original mode20, renderer select38 and native index20](evidence/ANIMATION_SPAWN_POOL_SELECTION_20_38_STRICT_EXACT.md). Real `AnimationPoolOwner` source view: preference +0x6C4, slots +0x6C8 and index stride0x48; whole **20/20+20/20+38/38 native exact** and original 922B parent still 922/922 after shared header reconciliation, **+58 authored game bytes** from game-specific preference/selector only (20B array indexing origin unknown/uncredited). 4/4 source-affected units locally replayed.

## Four original Renderer 72B/75B list+handle spawn modes whole strict exact

- [CORE/RECON-959 — original 72B+72B+75B+75B four Renderer spawn modes](evidence/ANIMATION_SPAWN_RENDERER_FOUR_MODES_STRICT_EXACT.md). One ODR-consistent two-list Renderer source owner across these four methods and previously exact 922B `AnimationFile::spawn`, native append/prepend into 24B primary/secondary lists, actual pool HIGHLOW and hidden `AnimationHandle` result. **Four individual 72/72,72/72,75/75,75/75 strict units, 922B parent still 922/922**, **+4 game-authored heads/+294 native bytes**, 5/5 local replay.

## Original 73B length-aware string equality plus 34B `memcmp` wrapper — whole strict exact

- [CORE/RECON-964 — 73B/29-i386 length-aware comparison and 34B/16-i386 `memcmp` forwarding](evidence/ANIMATION_SPAWN_STEM_BYTE_EQUAL_73_34_STRICT_EXACT.md). Full native 2 E8 pairs and zero HIGHLOW with true 77B parent; 21 original `INT3` alignment bytes separated, natural C++20 **73/73+34/34 strict** and scoped 922B parent chain 5/5 exact. +2 source units/107 native bytes; generic STL/CRT original authorship unknown and zero new game-authored credit.

## Full original 77B PMR stem compare plus 17B free forward exact

- [CORE/RECON-963 — complete 77B/29-i386 stem string comparison and 17B/8-i386 forwarding](evidence/ANIMATION_SPAWN_STEM_77_17_STRICT_EXACT.md). True original 922B E8 to 17B forward, 17B to 77B and original 77B E8 to length/Myptr/equality helpers, no PE HIGHLOW; natural **77/77+17/17 strict**, 922B parent unchanged in 3/3 affected replay; generic original PMR/library provenance unknown and no new game-authored credit.

## Original full 108B/127B AnimationHandle child-query path whole strict exact

- [CORE/RECON-968 — whole 108B/37 and 127B/45 original AnimationHandle child-query chain](evidence/ANIMATION_CHILD_HANDLE_LOOKUP108127_STRICT_EXACT.md). Native 9 E8/2 cookie HIGHLOW with genuine existing `Animation::find_child` 241B, Handle resolve, zero fallback and actual compiler-hidden `AnimationHandle` return. Source-owned zero-extra-storage classes; MSVC original **108/108+127/127 exact**, **+235 game-authored bytes**, scoped 2/2 replay.

## Two original 25B/19B particle Animation member getters whole strict exact

- [CORE/RECON-967 — original 25B Timer+0x4D8 and 19B color+0x490 accessors](evidence/ANIMATION_PARTICLE_ANIMATION_ACCESS_25_19_STRICT_EXACT.md). Independently verified native exact Timer integer call to folded `0x0040FF90`, color-word reference, actual two E8 parent sites in 2,884B Update, no HIGHLOW. Natural C++20 **25/25+19/19 strict exact**, +2 game-authored heads/+44 bytes, still no 2,884B parent exact credit.

## Original 236B recursive Animation raw world position Boss whole strict exact

- [CORE/RECON-965 — entire 236B/77-i386 raw world position with recursive parent composition](evidence/ANIMATION_RAW_WORLD_POSITION236_STRICT_EXACT.md). Two actual Vector3 sum E8, conditional parent rotation and self recursion, parent `Vector3::operator+=`, true native 8 E8/one cookie HIGHLOW, and four true INT3. Natural typed C++20 **236/236 strict**, **+236 distinct game-authored bytes**; no shared Animation header edit.

## Whole exact original 16B STL `std::array<AnimationFile*,42>::size()`

- [CORE/RECON-974 — full original native 16B/8-i386 file-slot capacity specialization](evidence/ANIMATION_FILE_SLOT_SIZE16_STRICT_EXACT.md). Actual `mov eax,42` compiler template, physical 209B original parent E8, no PE relocation; natural STL **16/16 strict** and original 209B parent still 209/209. Library/excluded origin, **no additional game-authored credit**.

## Complete original 103B file-pointer retirement, existing 16B STL `destroy_at` reuse

- [CORE/RECON-973 — 103B/36-i386 original file retirement and physical `std::destroy_at` duplicate resolution](evidence/ANIMATION_FILE_ENTRY_RELEASE103_STRICT_EXACT.md). 6 real E8 and 2 PE HIGHLOW, 209B original parent E8, 103/103 exact with true previously accepted 16B STL callee `0x00447850`. An initial duplicate 16B hypothesis was withdrawn after checking the ledger; **only 103B is a newly mapped strict head**, generic template owner unverified and zero additional authored game bytes. Lifecycle 5/5 scoped replay.

## Native complete 30B wchar format forwarding helper strict exact

- [CORE/RECON-975 — full original 30B/13-i386 narrow text `vsprintf_s` wrapper](evidence/ANIMATION_TEXT_FORMAT30_STRICT_EXACT.md). Genuine 417B Animation text Boss parent E8, one native E8 to 0x00439880, original constant 0x500 and `va_list`, zero HIGHLOW. Natural **30/30 strict** with one utility-origin source unit, no authored game credit; 417B parent is now independently exact. See the [character-width correction](evidence/RENDERER_TEXT_NARROW_CRT_ABI.md).

## Original full 92B Renderer PRNG locked byte publication strict exact

- [CORE/RECON-980 — full original 92B/30-i386 Renderer random next/publish method](evidence/ANIMATION_RENDERER_RANDOM_PULSE92_STRICT_EXACT.md). Native 5 E8 and two genuine PE HIGHLOW, actual original `RandomState::next` library E8 (not Timer), member state at+0x04 and last byte+0x14, process lock slot 10. Natural C++20 **92/92 original strict** when compiled `/GS` **without** original-absent EH frame, **+92 game-authored bytes** and no library double-credit.

## Original complete 30B Graphics viewport-mode forwarding whole strict exact

- [CORE/RECON-987 — entire native 30B/14-i386 Graphics viewport wrapper](evidence/ANIMATION_GRAPHICS_VIEWPORT_FORWARD30_STRICT_EXACT.md). Original E8 at two separate 806B category Boss sites, genuine native E8 to the accepted 280B viewport selector, original natural postcall `nop`, no PE HIGHLOW; one maintained C++ Graphics ABI **30/30 strict**, **+30 authored original bytes** and scoped 3/3 source replay.

## Original complete 280B Graphics viewport setter and real 806B category caller ABI

- [CORE/RECON-986 — full original 280B/66-i386 Graphics viewport selector](evidence/ANIMATION_GRAPHICS_VIEWPORT_SWITCH280_STRICT_EXACT.md). Native 0x16C ViewportState stride/Graphics+0xB00, actual D3D9 device SetViewport and 2 E8/4 PE HIGHLOW, *same* decorated C++ symbol as original 806B Graphics category Boss at four original E8 sites; **280/280 original strict, +280 authored bytes**. Shared type regression replays 806B/347B/382B/394B/230B 6/6 in 5 affected cold objects.

## Original entire 806B Renderer graphics mode classification Boss whole strict exact

- [CORE/RECON-985 — complete 806B/211-i386 Renderer classification Graphics action](evidence/ANIMATION_RENDERER_CLASSIFY_ACTION806_STRICT_EXACT.md). Full original 22 E8 and 28 HIGHLOW, true Graphics + Pool physical globals, genuine +0x6C0 state and six native float-zero stores. Natural C++20 **806/806 original-bound strict**, **+806 authored game bytes**; original 347B/382B/394B/230B related chain still exact 5/5 with 4 affected cold objects.

## Complete original 230B Renderer third-list staged-draw application strict exact

- [CORE/RECON-984 — full original 230B/69-i386 Renderer staging list draw/counter loop](evidence/ANIMATION_RENDERER_STAGING_APPLY230_STRICT_EXACT.md). Native list+0x30, three physical global pool HIGHLOW+0xD8 updates, original 10 E8/5 HIGHLOW total including **5,993B draw still NONEXACT** and genuine 347B parent two calls. Natural **230/230 strict exact**, **+230 authored game bytes**; 347B/382B/394B original parents remain exact in 4/4 scoped replay.

## Native entire 347B RendererPool layer classification dispatch Boss strict exact

- [CORE/RECON-983 — complete original 347B/105-i386 Renderer classification dispatcher](evidence/ANIMATION_RENDERER_CLASSIFY_DISPATCH347_STRICT_EXACT.md). True lock9, 14 native E8/3 PE HIGHLOW, four physical renderer-index helper calls and already exact 382B/394B classification methods; 806B application and 230B staging remain NONEXACT. **347/347 strict**, +347 authored original bytes, all three classifying units 3/3 in 2-object affected replay.

## Both native 382B/394B Renderer classification/third-list staging Bosses whole strict exact

- [CORE/RECON-982 — complete original 382B/114-i386 and 394B/117-i386 classification Bosses](evidence/ANIMATION_RENDERER_CLASSIFY382394_STRICT_EXACT.md). Genuine live list heads at Renderer offsets 0/+0x18, staging at +0x30, original `Animation+0x500` link, physical native **16 E8/2 HIGHLOW per function** and real 347B parent E8 twice. Original nested node-access ordering restored by natural C++20; **382/382+394/394 strict**, **+776 game-authored bytes**, 2/2 original-bound single-source replay.

## Original complete 188B Direct3D9 texture surface clearing whole strict exact

- [CORE/RECON-981 — entire 188B/75-i386 D3D9 texture GetSurfaceLevel/GetDesc/LockRect/UnlockRect/Release and memset](evidence/ANIMATION_TEXTURE_SURFACE_CLEAR188_STRICT_EXACT.md). True COM vtable offsets and locked pitch×height memset, original 2 E8/1 PE HIGHLOW. The empty original null branch and pointer reset naturally produce **188/188 strict exact, +188 authored game bytes**, one scoped object replay.

## Original 164B locked secondary Renderer update bridge whole strict exact

- [CORE/RECON-979 — native 164B/46-i386 Renderer second-list update wrapper](evidence/ANIMATION_RENDERER_UPDATE_SECONDARY164_STRICT_EXACT.md). Real original six E8/three PE HIGHLOW, lock9 and pool+0xD8 reset, exact typed pool+0x6C8 72B slot, original E8 to separately NONEXACT 511B secondary update. Natural **164/164 strict**, **+164 authored native bytes**, 3/3 local replay of shared declarations.

## Original 59B GameController-gated Renderer update entry whole strict exact

- [CORE/RECON-978 — complete native 59B/18-i386 GameController update gate](evidence/ANIMATION_RENDERER_UPDATE_GATE59_STRICT_EXACT.md). Original global at `0x005BA828` three PE HIGHLOW and three real E8 to existing exact GameController predicates/150B Renderer wrapper. Whole natural **59/59 original strict**, +59 authored game bytes, 2/2 local regression replay; 508B list-update remains NONEXACT.

## Complete original 411B recursive Animation retired-queue Boss whole strict exact

- [CORE/RECON-977 — full 411B/116-i386 recursive Animation queued retirement](evidence/ANIMATION_QUEUE_RETIREMENT411_STRICT_EXACT.md). Original child-link recursion, native 18 E8/2 PE EH/cookie HIGHLOW, actual 57B `IntrusiveList::append` original distinct from 76B `insert_after`. Natural typed C++20 **411/411 original strict, +411 distinct game-authored bytes**; the 508B parent remains NONEXACT and 57B folded leaf uncredited.

## Complete original 150B Renderer locked Animation-list update wrapper strict exact

- [CORE/RECON-976 — original 150B/44-i386 renderer lock9 and typed list-update forwarding](evidence/ANIMATION_RENDERER_UPDATE150_STRICT_EXACT.md). Original 6 physical E8/3 HIGHLOW (EH/stack cookie/process locks), real `std::lock_guard` and `0x48` Renderer slot lookup at +0x6C8, direct ECX call to separately NONEXACT 508B list update. Natural **150/150 whole strict**, **+150 authored game bytes**, only 1 affected cold object replayed.

## Original 35B child-event Handle bridge and corrected 29B Dialogue offset+7 calling symbol

- [CORE/RECON-990 — full original 35B/15-i386 Handle event descendant forward and older 29B E8 ABI repair](evidence/ANIMATION_HANDLE_EVENT_DESCENDANTS_BRIDGE35_STRICT_EXACT.md). The distinct `0x0044F0D0` calls now exact 261B child-event/VM; the previous 35B `0x0044EF90` calls separate 246B ordinary interrupt. Native 29B Dialogue offset+7 E8 is truly `0x0044F0D0`, so the source symbol and manifest were corrected while keeping all native bodies **8/8 strict**. **+35 game-authored bytes**, no duplicate heads.

## Original 261B Animation descendant interrupt/VM event pass whole strict exact

- [CORE/RECON-989 — full native 261B/81-i386 Animation child-event traversal](evidence/ANIMATION_POOL_EVENT_DESCENDANTS261_STRICT_EXACT.md). Real 456B exact handle resolver parent, actual child-links[1] iterator, 14 original E8/2 PE HIGHLOW and honest 39,470B VM call NONEXACT. **261/261 strict and +261 authored original bytes**, 5/5 affected original-bound replay with resolver source.

## Original whole 56B/39B Handle expired-to-resident fallback and callback bridging exact

- [CORE/RECON-992 — entire native 56B/19-i386 Handle resolve-or-resident and 39B/15-i386 callback forward](evidence/ANIMATION_HANDLE_RESOLVE_RESIDENT56_CALLBACK39_STRICT_EXACT.md). Real already-exact 51B resolve E8, native global pool HIGHLOW, exact resident Animation pool+0xDC as independently proven by 138B destructor, and genuine 25B callback setter E8; **56/56+39/39 strict, +2 authored heads/+95 original bytes**, 10/10 source-scoped regression.

## Whole original 138B RendererPool owner destructor + five genuine INT3, fully typed 96MiB lifetime

- [CORE/RECON-991 — complete native 138B/41-i386 AnimationPool owner destructor](evidence/ANIMATION_POOL_DESTRUCTOR138_STRICT_EXACT.md). Original 5 trailing INT3 compared as **143/143 whole COFF**, real `Worker+4`, resident `Animation+0xDC`, 72B Renderer+0x6C8, true 65,536 × 0x600 AnimationPool+0x710, final Animation+0x6000818. All 6 actual E8 to exact Worker/Animation/Array/339B Renderer functions and 2 PE HIGHLOW; **+138 authored native bytes**, Worker/339B/308B 12/12 affected replay with 4 objects.

## Original complete 339B Renderer primary/secondary Animation all-retirement Boss whole strict exact

- [CORE/RECON-988 — original whole 339B/106-i386 Renderer two-list Animation retirement](evidence/ANIMATION_RENDERER_ALL_RETIRE339_STRICT_EXACT.md). Native 19 E8/4 physical PE HIGHLOW, true two-list+0x18 receiver and duplicate real 308B pool-retirement E8; **339/339 original whole strict, +339 game-authored bytes**, 308B/82B/90B/23B dependencies all exact in scoped 5/5 replay.

## Original 308B AnimationPool release Boss and 82B/90B helpers plus 23B STL index exact

- [CORE/RECON-976 — full original 308B/80-i386 AnimationPool owner release, 82B/90B custom geometry and record checks, 23B STL PooledAnimation array indexing](evidence/ANIMATION_POOL_RELEASE_308_AND_HELPERS_STRICT_EXACT.md). Actual original 308B 11 E8/2 HIGHLOW, 4 original game caller references, 65,536 x 0x600 pool, original free-list insert-after, all four independently whole native **308/308+82/82+90/90+23/23 strict**. **+3 game-authored heads/+480 native bytes**, 23B STL index original compiler/library source uncredited; local 4/4 replay.

## Original 691B RendererPool file-detachment Boss whole strict exact

- [CORE/RECON-972 — entire original 691B/205-i386 Renderer file detachment across two Animation lists](evidence/ANIMATION_RENDERER_FILE_DETACH691_STRICT_EXACT.md). Native original **29 E8 and 2 PE HIGHLOW** (real MSVC EH and cookie), true 72B Renderer selection and 24B linked primary/secondary lists, source unsigned-byte bit1 at +0x4B0, retirement field +0x570; natural typed C++20 **691/691 strict**, **+691 authored native bytes**. Original 284B file clear, 94B texture and 209B slot release all still exact in 4/4 affected replay.

## Original 209B RendererPool file-slot release strict exact

- [CORE/RECON-971 — entire native 209B/61-i386 42-slot AnimationFile retirement](evidence/ANIMATION_FILE_SLOT_RELEASE209_STRICT_EXACT.md). Actual pool +0x06000730 array, 8 original E8 and one PE HIGHLOW, native `jl/jb/jmp` reproduced from C++ negative-range invalid branch, genuine child 284B file clear and folded array helpers. **209/209 strict exact, +209 authored native bytes**, three-source local lifecycle 3/3 replay.

## Original 94B TextureRecord COM/resource release strict exact

- [CORE/RECON-970 — real original 94B/33-i386 Direct3D9 texture and external buffer cleanup](evidence/ANIMATION_TEXTURE_RELEASE94_STRICT_EXACT.md). Typed original COM Release virtual vtbl+8 and actual PE allocator release bytes, one real HIGHLOW/one E8, physical 284B file-clear parent. **94/94 whole strict exact**, +94 authored game code bytes, original file-clear still **284/284** in 2/2 local replay.

## Original complete 284B AnimationFile resource-retirement Boss whole strict exact

- [CORE/RECON-969 — whole 284B/81-i386 `AnimationFile::clear()`](evidence/ANIMATION_FILE_CLEAR284_STRICT_EXACT.md). Original physical eight E8/eight HIGHLOW targets, 24B TextureRecord cleanup, three byte-array and file/template retirement; two independently verified original game callers. Natural typed C++20 **284/284 strict exact, +284 authored game bytes**. Supersedes historical source-absent status in lifetime audit, without assuming 691B renderer-detach callee is exact.

## Complete original 922B AnimationFile::spawn game Boss whole strict exact

- [CORE/RECON-958 — original complete 922B/269-i386 resource/Animation spawning Boss](evidence/ANIMATION_FILE_SPAWN_922_STRICT_EXACT.md). Entire original native 20 E8 and 14 physical PE HIGHLOW verified; true lock9, pool allocation, script binding, renderer selection, flag/position branches and hidden `AnimationHandle` result ABI. Ordinary natural MSVC x86 C++20 **922/922 strict exact**, **+922 game-authored bytes**; 83B parent wrapper retyped to actual `AnimationFile::spawn` member and locally replayed alongside it **2/2**. Complete renderer/39,470B VM remains separate.

## Original 83B particle spawn wrapper around 922B AnimationFile core whole strict exact

- [CORE/RECON-957 — complete original 83B/30-i386 Animation file spawn wrapper](evidence/ANIMATION_PARTICLE_SPAWN_WRAPPER_83_STRICT_EXACT.md). Native six-argument mode flag 16/0, one authentic E8 to original 922B spawn and four actual 2,884B parent E8 locations; ordinary C++20 **83/83 strict exact, +83 authored game bytes**. Both 922B callee and 2,884B parent remain distinct nonexact tasks.

## Original 57B Animation+0x8C Vector3 interpolation forwarder whole strict exact

- [CORE/RECON-956 — complete original 57B/24-i386 interpolation forwarder](evidence/ANIMATION_PARTICLE_INTERPOLATION_FORWARD_57_STRICT_EXACT.md). Original two E8 caller sites inside 2,884B Update, one native E8 to independently exact 124B config, authentic typed Animation+0x8C and fixed mode8; **57/57 exact**, **+57 authored game bytes**, both affected source objects 2/2 locally strict replayed.

## Original 124B Vector3 interpolation configuration method whole strict exact

- [CORE/RECON-955 — entire original 124B/45-i386 six-parameter `VectorInterpolation` setup](evidence/ANIMATION_PARTICLE_INTERPOLATION_124_STRICT_EXACT.md). Seven native E8, zero HIGHLOW; natural typed duration/mode/start/end/tangent setters, current vector and Timer zero. **124/124 canonical strict exact**, one new authored original function/+124 game bytes. Its direct 57B parent and 2,884B Update remain distinct.

## Original native 20B Vector3×200 index helper whole strict exact

- [CORE/RECON-954 — complete original 20B/9-i386 `std::array<Vector3,200>::operator[]`](evidence/ANIMATION_PARTICLE_GRID_VECTOR_INDEX_20_STRICT_EXACT.md). Four physically original E8 in the 2,884B particle Update Boss, 12B array stride, no relocation fields; ordinary natural MSVC C++20 **20/20 strict exact**. Original STL/template origin unverified, **zero authored game bytes**; parent remains SOURCE ABSENT.

## Original 2,884B particle Update Boss temporary Ghidra and compiled whole C++ frontier — NONEXACT

- [CORE/RECON-996 — independently whole-exact 80B float positive-zero byte predicate](evidence/ANIMATION_FLOAT_ZERO_BITS_80_STRICT_EXACT.md). Real 202B `std::fill_n<float>` parent E8, natural 80B MSVC `std::memcmp`, 2 E8 and 1 HIGHLOW exact; probable compiler/library code, zero authored-game credit.
- [CORE/RECON-966 — full 2,884B Update recoverable read-only Ghidra and 2,953B typed native C++ probe](evidence/ANIMATION_PARTICLE_GRID_UPDATE_2884_TEMP_GHIDRA_AND_TYPED_FRONTIER.md). Immutable original PE vtable/99 E8/25 HIGHLOW and 12 INT3, Ghidra missed native function corrected in rolled-back transaction, 13KB full provisional decompilation. Real compiler probe reconstructs four spawns, four color/variable branches, 200-child two-stage update and fourth-channel inversion; **2,953B/764 instructions, 99 REL32/25 DIR32**, but **NONEXACT** against 2,884B/768 original and absolutely no canonical game credit.

## Historical native boundary of the particle-grid update

- [CORE/RECON-953 — original 2,884-byte update, 99 E8 and 25 HIGHLOW fields](evidence/ANIMATION_PARTICLE_GRID_UPDATE_2884_ORIGINAL_NATIVE_FRONTIER.md): the original-only review located `ret` at `0x0045CEA3`, 12 following INT3 bytes and the six-entry vtable at `0x0056EC14`. The [later source checkpoint](evidence/ANIMATION_PARTICLE_GRID_UPDATE_2884_TYPED_OWNER_SOURCE_FRONTIER.md) is exact.

## Historical 51B particle event nonexact investigation — superseded by whole strict exact

- [CORE/RECON-1108 — resolved whole strict exact 51B event and aggregate Timer ABI](evidence/ANIMATION_PARTICLE_GRID_EVENT51_AGGREGATE_TIMER_STRICT_EXACT.md). Genuine folded 26B forwarding E8 + 172B ctor Timer E8 preserved, +51B new original game-authored code; 8/8 affected strict units passed focused replays.
- [CORE/RECON-952 — complete original 51B event and 26B folded forwarding E8, historical nonexact ABI constraint](evidence/ANIMATION_PARTICLE_GRID_EVENT51_FOLDED_TIMER_ABI_FRONTIER.md). Original 51B/18-i386 native E8+0x25 -> 0x45C300 folded wrapper, original 172B ctor E8+0x9D -> 0x422D90 **Timer::Timer**, but direct Timer call targets wrong original 0x4297A0. A derived member yields a structural 51B event but a different synthetic 23B ctor symbol; rejected and archived. **NONEXACT/uncredited**, 8/8 affected previous strict units locally replay unchanged.

## Original complete 92B particle grid virtual Animation stop method

- [CORE/RECON-950 — full original 92B/32-i386 particle group 200-handle stop loop](evidence/ANIMATION_PARTICLE_GRID_STOP92_STRICT_EXACT.md). Original three physical E8, zero HIGHLOW, true 0x56EC14 vtable slot; source direct resolved-handle expression avoids 96B rejected extra local. Original COFF class-pointer return symbol corrected rather than reassigning target. **92/92 strict exact, +92 authored game bytes**, 5/5 affected-only replay.

## Original 47B particle-grid creation wrapper and 31B Timer configuration

- [CORE/RECON-949 — complete 47B/18-i386 native particle grid entry and 31B/12-i386 group-specific Timer reset](evidence/ANIMATION_PARTICLE_GRID_CREATE47_CONFIG31_STRICT_EXACT.md). Two real wrapper E8/two HIGHLOW, original 156B factory/31B configuration, one native Timer assignment E8; **47/47 +31/31 strict exact, +2 authored game heads/+78 bytes**, 7/7 affected-only units.

## Real original 156B C++17 200-particle diagnostic allocation factory

- [CORE/RECON-948 — complete original 156B/46-i386 allocation factory for genuine 0x1940 group](evidence/ANIMATION_PARTICLE_GRID_FACTORY156_STRICT_EXACT.md). Four true PE E8/two HIGHLOW original fields and 47B physical caller, real `operator new`/class autozero/forward/172B ctor. Natural C++17 same class with float/pointer-compatible original four-byte `+0x192C` storage yields **156/156 relocated strict exact**; original pointer semantics provisional, generated template origin uncredited. Existing 172B/49B/78B/78B bodies retested **5/5** locally.

## Original entire 172B/46-i386 200-particle polymorphic constructor and deletion chain

- [CORE/RECON-947 — complete original 172B native multi-200-element constructor and 49B deleting wrapper](evidence/ANIMATION_PARTICLE_GRID_GROUP_CTOR172_STRICT_EXACT.md). Actual 0x1940 group and 0x56EC14 vtable, nine original E8 plus one HIGHLOW ctor and two native deleting wrapper E8. Ordinary C++20 **172/172 and 49/49**; **+172 unique authored game bytes**, generated deletion and original shared 20B folded destructor uncredited. Prior 200-cell helper arrays 83/83 each exact.

## Original 200-cell color and Vector3 78B arrays whole strict exact

- [CORE/RECON-946 — two complete original 78B/27-i386 200-element array constructors](evidence/ANIMATION_PARTICLE_GRID_ARRAYS200_78_STRICT_EXACT.md). Genuine 200×4 color and 200×12 Vector3, native 1 E8/3 HIGHLOW each, 5 original INT3 each; one ordinary C++20 provider yields **83/83 complete relocated bytes for both**. Physical 172B parent caller checks pass. Compiler/STL provenance unknown and zero authored-game credit.

## Original complete 1,486B rotated four-corner projection Boss strict exact

- [CORE/RECON-945 — whole 1,486B/372-i386 rotated corner projection](evidence/ANIMATION_CORNER_ROTATED_1486_STRICT_EXACT.md). Previously 1,485B/371 NONEXACT; ordinary lexical scope after Angle naturally emits native `+0x41` NOP. Full original 13 E8/9 HIGHLOW, 22 genuine COFF relocations, including `window_state.scale` physical 0x5B8818 from base 0x5B6758 +0x20C0 addend. **1,486/1,486 strict exact, +1 authored head/+1,486 bytes**, sibling 985B local replay unchanged. The 96B `.rdata` table stays separately exact/uncredited as code.

## Entire original 88B ribbon palette and two 31B wrappers

- [CORE/RECON-923 — 88B original ribbon palette and 31B+31B native tag forwarding helpers all exact](evidence/ANIMATION_RIBBON_PALETTE_88_31_STRICT_EXACT.md). Genuine 32.0f HIGHLOW, color ctor, two original real NOPs, five authentic E8 across three native bodies and three 252B parent E8 independently PE-attested. **88/88 +31/31 +31/31 strict exact**, one new local compiler object, **+88 authored game bytes**; both forwarding helpers original compiler/STL origin unknown and uncredited.

## Whole exact 252B original ribbon group configuration

- [CORE/RECON-922 — 252B/77-i386 ribbon-group configuration Boss](evidence/ANIMATION_RIBBON_GROUP_CONFIG_252_STRICT_EXACT.md). Full original 11 E8/zero HIGHLOW and C++20 strict **252/252 native bytes**, genuine token/palette/Animation state; **+252 authored game bytes**. Separate original [23B segment index](evidence/ANIMATION_RIBBON_SEGMENT_AT23_STRICT_EXACT.md) is independently 23/23 strict exact, origin unknown/uncredited; 88B palette subsequently strict exact in CORE/RECON-923. Local replay only the two changed sources and actual header-dependent closure.

## Original three 75B Vector2[60]/[64]/[61] array native ABI frontier — NONEXACT

- [CORE/RECON-944 — immutable original 75B/27-i386 Vector2 arrays, 60/64/61 counts and controlled `noexcept` compiler probe](evidence/ANIMATION_VECTOR2_ARRAY_60_64_61_NOEXCEPT_FRONTIER.md). All three native bodies and original parent E8, three HIGHLOW plus an E8, five `INT3` verified. Isolated unchanged-ODR diagnostic copy yields 80B structural matches with explicit `Vector2() noexcept`, whereas actual shared declaration generates only 33B. **Still NONEXACT/uncredited**; real header edit would touch 230 strict source providers/871 units. No global source/header change or cold replay occurred.

## Original 75B trail-ribbon 64-color array constructor and INT3 whole strict exact

- [CORE/RECON-943 — complete native 75B/27-i386 64-cell AnimationHandle array constructor](evidence/ANIMATION_RIBBON_TRAIL_COLOR_ARRAY75_STRICT_EXACT.md). Genuine three native EH/cookie/constructor HIGHLOW and E8 vector construction, real 103B ctor parent, five actual `INT3` alignment bytes. Whole C++20 **75/75 native plus 80/80 compared exact**, 3/3 local replay; generated origin unknown and **zero authored game bytes**.

## Two original gray/magenta 47B/49B trail creation wrappers whole strict exact

- [CORE/RECON-942 — original 47B/18-i386 gray and 49B/19-i386 magenta 64-point trail creation entries](evidence/ANIMATION_RIBBON_TRAIL_WRAPPERS_47_49_STRICT_EXACT.md). Each native 2 E8/2 HIGHLOW; true shared 156B factory, distinct 340B/382B whole-exact configuration; 49B explicitly returns 0, 47B forwards config result. **47/47+49/49 native strict, +2 authored game heads/96 bytes**; 5/5 local replay.

## Original 382B/113-i386 64-point magenta ribbon configuration Boss

- [CORE/RECON-941 — entire original 382B magenta ribbon configuration](evidence/ANIMATION_RIBBON_TRAIL_PINK382_STRICT_EXACT.md). 11 independently native E8 plus two HIGHLOW, real second token at +0x31C, 64 blue/alpha fades, layer15/flag1/style64, natural **382/382 strict C++20 original bytes**, **+382 authored game bytes**, 7/7 affected-only cold replay. Distinct from separately exact 340B gray route.

## Original whole 340B/101-i386 64-point ribbon gray configuration Boss

- [CORE/RECON-940 — complete original 340B/101-i386 gray-ribbon setup Boss](evidence/ANIMATION_RIBBON_TRAIL_GRAY340_STRICT_EXACT.md). Ten original E8 plus two physical HIGHLOW field/target pairs, 64-element gray color and alpha gradient, original animation layer/flag and genuine RET8 with unused second parameter. Natural **340/340 strict native exact**, +340 game-authored bytes, 6/6 local strict units; alternate 382B config independent.

## Original 64-point ribbon trail 156B C++17 diagnostic allocation factory

- [CORE/RECON-939 — complete original 156B/46-i386 trail-ribbon class allocation factory](evidence/ANIMATION_RIBBON_TRAIL_FACTORY156_STRICT_EXACT.md). Four actual native E8 and two physical HIGHLOW plus two real 47B/49B wrapper E8, genuine `0x320` allocation and `/sdl` autozero, already exact 103B ctor. **156/156 strict native canonical exact**, 5/5 affected local units; likely compiler template origin, **zero new game-authored bytes**.

## Entire original 165B 64-point ribbon LINESTRIP virtual Draw Boss strict exact

- [CORE/RECON-938 — full original 165B/53-i386 trail-ribbon virtual draw](evidence/ANIMATION_RIBBON_TRAIL_DRAW165_STRICT_EXACT.md). Original true 0x56ED1C vtable slot, 8 E8/3 HIGHLOW actual PE fields, 64 colors/points, Timer current point count, whole strict natural C++20 **165/165 native relocated exact**, **+165 authored game bytes**, 4/4 local strict replay. 340B/382B configuration remains separate.

## Entire 520B original 64-point trail ribbon update Boss whole strict exact

- [CORE/RECON-937 — original 520B/149-i386 64-point ribbon trail polymorphic update](evidence/ANIMATION_RIBBON_TRAIL_UPDATE520_STRICT_EXACT.md). Independent original PE all 15 E8 plus five HIGHLOW fields/targets, 64-frame Timer gate, alpha fade 16, signed/radial RNG and 5x+4 geometry, original Vector2 `+=` and angle/Timer paths. Full natural C++20 **520/520 relocated strict native exact**, 3/3 local units in two objects, **+520 authored game bytes**. 165B draw and two configuration Bosses remain independent.

## Original 64-point ribbon trail group ctor and deletion chain strict exact

- [CORE/RECON-936 — complete 103B/28-i386 64-point ribbon group constructor and 49B/18-i386 deleting wrapper](evidence/ANIMATION_RIBBON_TRAIL_GROUP_CTOR103_STRICT_EXACT.md). Independent genuine 0x56ED1C six-slot vtable, original 64 Vector2 and 64 packed-color array subobjects, Timer and true 0x320 class, all original E8/HIGHLOW. **103/103 +49/49 strict exact** from one C++20 provider. **+103 authored game bytes**; compiler deleting wrapper uncredited; 520B update/165B draw still separate.

## Complete 123B original solo-ribbon palette Boss whole strict exact

- [CORE/RECON-935 — complete original 123B/39-i386 solo palette with color override](evidence/ANIMATION_RIBBON_SOLO_PALETTE_123_STRICT_EXACT.md). Original five native E8 plus a true 32.0f HIGHLOW and three physical scope NOPs, genuine `0x80FFFF80` first-cell overwrite, typed color/radius at +0x1E0/+0x2D0; natural C++20 matches **123/123 complete canonical native bytes**; **+123 authored original game bytes**, one affected new source and 182B original caller locally replay 2/2.

## Complete 182B original solo-ribbon configuration Boss

- [CORE/RECON-934 — full original 182B/57-i386 single-segment ribbon configuration](evidence/ANIMATION_RIBBON_SOLO_CONFIG_182_STRICT_EXACT.md). 7 true E8 and zero HIGHLOW, native token/control/Timer offsets, one 0x3C0 segment palette and Animation state; **182/182 whole canonical strict exact, +182 authored game bytes**, 3/3 local replay; separate 123B palette child still open.

## Solo-ribbon 47B creation wrapper complete native exact

- [CORE/RECON-933 — full original 47B/18-i386 solo-ribbon creation wrapper](evidence/ANIMATION_RIBBON_SOLO_WRAPPER_47_STRICT_EXACT.md). Genuine native 2 E8/two HIGHLOW to real process allocator, original marker, strict 156B factory and separate 182B configuration; **47/47 native exact, +47 original authored bytes**, scoped 7/7 local replay.

## Original solo ribbon 156B C++17 allocation factory strict exact

- [CORE/RECON-932 — complete original 156B/46-i386 solo ribbon allocation factory](evidence/ANIMATION_RIBBON_SOLO_FACTORY_156_STRICT_EXACT.md). Real 0x3E0 polymorphic class new/autozero, 4 original E8/2 HIGHLOW, actual 89B ctor; natural `class` source triggers `/sdl` auto-initialization vs rejected 143B `struct` probe. **156/156 native strict**; 9/9 affected solo units local replay; origin unknown/template code **zero authored bytes**.

## Complete one-segment ribbon 89B constructor and 49B deleting wrapper

- [CORE/RECON-931 — full original 89B/25-i386 polymorphic solo group ctor and 49B/18-i386 scalar-deleting wrapper](evidence/ANIMATION_RIBBON_SOLO_GROUP_CTOR_89_DELETE_49_STRICT_EXACT.md). Original native vtable at 0x56ECA4, authentic 0x3E0 group, 78B array ctor and real 20B shared folded destructor; **89/89 +49/49 canonical strict exact** under one natural C++20 owner; **+89 game-authored bytes**, generated 49B and previously accepted 20B uncredited.

## One-segment ribbon 78B array constructor whole native exact

- [CORE/RECON-930 — original 78B/27-i386 single-element ribbon std::array constructor plus five authentic INT3](evidence/ANIMATION_RIBBON_SOLO_ARRAY_CTOR_78_STRICT_EXACT.md). Real 3 HIGHLOW/1 E8, native 0x3C0/1 array dimensions, physical 89B parent call; natural C++20 **83/83 whole relocated bytes** exact; generated source origin unknown, **no authored game credit**.

## Whole native exact original 697B solo ribbon dynamics Boss

- [CORE/RECON-929 — entire original 697B/190-i386 solo ribbon color/radius/polar dynamics](evidence/ANIMATION_RIBBON_SOLO_DYNAMICS_697_STRICT_EXACT.md). Independently original PE-attested 17 E8 and 13 HIGHLOW fields/targets; actual +2 byte color mutation, 16x+224 RNG, limit±limit/4, 2π/58 and vertex1→59 closure. One natural C++20 source yields **697/697 native canonical strict exact, +697 authored-game bytes**; 5/5 changed solo units locally cold replayed. Invalid 0x45DC40 19B interior-helper guess archived and excluded.

## Complete solo ribbon 76B TRIANGLEFAN renderer

- [CORE/RECON-928 — complete original 76B/27-i386 solo ribbon 60-point TRIANGLEFAN wrapper](evidence/ANIMATION_RIBBON_SOLO_FAN_76_STRICT_EXACT.md). Distinct from the original three-segment 76B line-strip and 61-vertex fan, genuine +0x1E0 colors, original 3 E8/1 HIGHLOW and exact 156B virtual draw caller; whole **76/76 strict exact**, +76 authored-game bytes, only four actual solo providers locally replayed.

## Complete 156B solo-ribbon polymorphic draw Boss strict exact

- [CORE/RECON-927 — full original 156B/53-i386 one-segment ribbon virtual draw](evidence/ANIMATION_RIBBON_SOLO_DRAW_156_STRICT_EXACT.md): true 0x56ECA4 vtable, seven original E8/two HIGHLOW fields, lexical scope NOP+0x42 and one real 0x3C0 segment; natural **156/156 canonical exact**, 3/3 local strict replay. **+156 authored game bytes**. 76B fan separately exact in CORE/RECON-928; 697B segment dynamics remains open.

## Original one-segment ribbon 140B update and two C++20 fill_n bodies

- [CORE/RECON-926 — whole original 140B/46-i386 solo ribbon group update and 19B array end](evidence/ANIMATION_RIBBON_SOLO_UPDATE_140_END19_STRICT_EXACT.md). Independent real 0x56ECA4 six-slot vtable, 6 native E8/zero HIGHLOW and Timer +0x3CC; true separate 697B callee remains source-absent. Canonical **140/140 +19/19 exact**, **+140 authored game bytes**, 19B unknown origin.
- [CORE/RECON-925 — whole original C++20 `std::fill_n<PackedColor*,uint32_t>` 123B and `std::fill_n<float*,uint32_t>` 202B](evidence/ANIMATION_RIBBON_FILL_N_123_202_STRICT_EXACT.md). Original 4+7 E8/two HIGHLOW, real unsigned `jbe` at two sites per body versus rejected signed `jle` candidates; **123/123 +202/202 strict exact** from one new provider, **zero authored game bytes**.

## Complete 75B ribbon color-cell std::array constructor exact

- [CORE/RECON-924 — complete original 75B/27-i386 60-cell `std::array<AnimationHandle,60>` construction](evidence/ANIMATION_RIBBON_COLOR_ARRAY_75_STRICT_EXACT.md). Three true native EH/cookie/callback HIGHLOW and E8 to 0x40BC20, original 60B segment parent E8 and five real `INT3` bytes. Full pinned MSVC C++20 **75/75 native, 80/80 complete COFF strict exact**; compiler/template provenance unknown, zero authored game bytes. The distinct 75B Vector2 array constructor remains NONEXACT.

## Whole exact 88B ribbon segment palette and two native 31B forwarders

- [CORE/RECON-923 — full original 88B/29-i386 ribbon palette and two 31B/14-i386 forwarding helpers](evidence/ANIMATION_RIBBON_PALETTE_88_31_STRICT_EXACT.md). Original 3 E8 and physical 32.0f HIGHLOW in 88B plus genuine tag60 E8 in each 31B child, real +0x2C and +0x51 NOP and three calls from accepted 252B configuration Boss. One C++20 object generates **88/88 +31/31 +31/31 whole strict exact**. **+88 game-authored bytes**; 31B origins unknown/uncredited.

## Complete 47B ribbon factory/config wrapper exact

- [CORE/RECON-920 — original 47B/18-i386 ribbon allocation/configuration wrapper](evidence/ANIMATION_RIBBON_CONFIG_WRAPPER_47_STRICT_EXACT.md). Four true PE relocation sites to native ribbon type marker, allocator, whole-exact C++17 factory and separately open 252B configuration. Fresh C++20 source whole **47/47 exact**, +47 authored-game bytes, 11/11 old affected ribbon strict units preserved.

## Full original ribbon 156B allocation factory exact

- [CORE/RECON-919 — 156B/46-i386 ribbon class allocation and automatic initialization](evidence/ANIMATION_RIBBON_GROUP_FACTORY_156_STRICT_EXACT.md). Four independently native E8/two HIGHLOW roles, original 0xB60 class new/autozero, actual whole-exact 89B constructor; pointer-bearing +0xB5C naturally restores 156/156 vs prior 143B raw-word hypothesis. Eight affected old ribbon objects/ten strict units all exact, no whole replay; template origin unknown and zero authored code credit.

## Original ribbon constructor and native generated destruction chain

- [CORE/RECON-918 — complete 89B ribbon group constructor, 49B scalar deletion, 20B folded ordinary destructor](evidence/ANIMATION_RIBBON_GROUP_CTOR_89_STRICT_EXACT.md). One natural ODR-consistent C++20 class with original 0xB60 size and real 0x56EDDC six-entry vtable. All three native bodies whole canonical strict exact (89/89, 49/49, 20/20); seven shared-header-affected old ribbon source providers remain 7/7 strict exact. **+89 authored-game bytes**, compiler deletion bodies origin unknown/uncredited. Earlier isolated `novtable` wrong for polygon 113B vtable remains rejected.

## Whole exact 78B native three-ribbon segment array constructor

- [CORE/RECON-917 — complete 78B/27-i386 original ribbon three-segment C++20 array ctor](evidence/ANIMATION_RIBBON_SEGMENT_ARRAY_CTOR_78_STRICT_EXACT.md). Entire original 3×0x3C0 EH-vector constructor, three HIGHLOW + one E8 physical fields, five genuine `INT3`; **83/83 complete canonical bytes exact**, six affected old ribbon providers 6/6 exact. Template origin unverified, zero authored game credit.

## Complete 60B original ribbon segment constructor whole strict exact

- [CORE/RECON-916 — entire native 60B/20-i386 ribbon segment ctor strict exact](evidence/ANIMATION_RIBBON_SEGMENT_CTOR_60_STRICT_EXACT.md). Original PE three E8/zero HIGHLOW, true 60 Vector2/60 four-byte color and 60-float radius zeroing, independently original 78B array callback. **60/60 whole C++20 strict exact**, +60 authored game bytes. Five affected old ribbon objects replay 5/5; no full graph replay.

## Complete 538B original ribbon dynamics Boss strictly exact

- [CORE/RECON-915 — entire 538B/149-i386 native ribbon radius/polar Boss strict exact](evidence/ANIMATION_RIBBON_SEGMENT_DYNAMICS_538_STRICT_EXACT.md). Complete original 13 E8 and ten HIGHLOW site/target pairs, authentic native `+0x115` scoped NOP, real 60-radius clamp and 60-vertex polar update, closure copy index59. Ordinary C++20 `/Od /EHsc` emits **538/538 complete canonical relocated bytes**, one new source/object local cold replay. **+538 authored-game bytes**. The previously exact 140B update/156B draw/76B LINESTRIP and 19B array-end children are independently accepted, not counted again.

## Two whole exact original 19B ribbon 60-element array ends

- [CORE/RECON-914 — original 0x45DCA0 19B radii end and 0x45DCC0 19B vertex end](evidence/ANIMATION_RIBBON_ARRAY_END_HELPERS_19_STRICT_EXACT.md). Both fully source reconstructed and 19/19 native canonical exact, original 538B parent E8 sites independently verified, no authored credit. Four old affected ribbon objects remain whole exact after shared header type reconciliation, no full cold replay.

## Whole exact original 76B ribbon LINESTRIP caller

- [CORE/RECON-913 — original 76B/27-i386 native ribbon segment LINESTRIP wrapper strictly exact](evidence/ANIMATION_RIBBON_SEGMENT_DRAW_76_STRICT_EXACT.md). Original +0x1E0 color stream/60 vertices, all 3 original E8 site/destinations plus true pool HIGHLOW, whole exact 455B original backend. **76/76 whole canonical replay, +76 authored game code bytes**, one new cold provider. Its 156B caller remains separately strict exact. The 538B segment updater became whole strict exact in CORE/RECON-915.

## Whole exact original 156B ribbon draw Boss

- [CORE/RECON-912 — complete original 156B/53-i386 ribbon-group polymorphic draw Boss strict native exact](evidence/ANIMATION_RIBBON_GROUP_DRAW_156_STRICT_EXACT.md). Seven real physical E8/targets, two HIGHLOW cookie/pool, original +0x42 NOP generated by genuine C++ block scope and 3x0x3C0 array. **156/156 complete canonical native bytes; +156 newly authored bytes**, one new source/object strict cold replay. Shared 140B update and 19B end remain strict exact; separate 76B renderer now whole exact; 538B updater became whole strict exact in CORE/RECON-915.

## Whole exact original 140B ribbon update Boss

- [CORE/RECON-911 — independent original 140B/46-i386 ribbon AnimationCallback update Boss whole strict exact](evidence/ANIMATION_RIBBON_GROUP_UPDATE_140_STRICT_EXACT.md). Six original physical E8/zero HIGHLOW, genuine vtable at 0x56EDDC and three 0x3C0-byte segments with Timer +0xB4C. **140/140 complete canonical code, newly +140 authored game bytes**, its real 19B array-end child remains 19/19 exact but uncredited; both the 538B updater and 76B renderer were subsequently independently accepted as exact in CORE/RECON-915/913. Only two changed providers/units cold recompiled and replayed.

## Complete native ribbon array-end accessor at original `0x0045ECA0`

- [CORE/RECON-910 — complete 19B/9-i386 three-segment ribbon array-end accessor strictly exact](evidence/POLYGON_SLOT_B40_ACCESSOR_19_STRICT_EXACT.md). The entire original body, zero E8/HIGHLOW, real 0x45E7A2/0x45EA7A physical callers and natural x86 C++17 19/19 byte match independently checked. One affected new source/object/unit cold-replayed; template authorship still unproven; typed array-end now confirmed; **zero authored-game credit**.

## Whole exact original C++ reference-forwarding constructor

- [CORE/RECON-909 — 42B /17-i386 original forwarded-reference slot constructor whole native strict exact](evidence/CXX_FORWARD_REF_SLOT_42_STRICT_EXACT.md): two real E8 to the original folded 8B helper, zero HIGHLOW, and independent original caller at 0x0045EE77. One new C++17 object/unit passes whole canonical 42/42 relocation-aware replay. Nominal C++ type and game-vs-STL provenance unproven, **zero authored-game code credit**.

## Completed native originals and recent source provenance

- [Complete 3,159B quad-submit Boss](evidence/ANIMATION_QUAD_SUBMIT_3159_STRICT_EXACT.md)
  and [20B standard C++ `round(float)` library leaf](evidence/ANIMATION_STD_ROUND_FLOAT_20_LIBRARY_EXACT.md)
  (**not** authored game credit).
- [1,204B polygon stroke](evidence/ANIMATION_POLYGON_OUTLINE_1204_STRICT_EXACT.md),
  [296B group configuration](evidence/ANIMATION_POLYGON_GROUP_CONFIG_296_STRICT_EXACT.md),
  [233B group draw +23B/19B array helpers](evidence/ANIMATION_POLYGON_MOTION_GROUP_233_23_19_STRICT_EXACT.md),
  [140B group tick](evidence/ANIMATION_POLYGON_DYNAMICS_827_TICK140_ITERATORS_STRICT_FRONTIER.md),
  [120B palette +31B/31B tag forwarders](evidence/ANIMATION_POLYGON_PALETTE_120_TAG_31_STRICT_EXACT.md),
  [76B fan wrapper](evidence/ANIMATION_POLYGON_MOTION_CALLERS_76_104_FRONTIER.md),
  [47B registry wrapper](evidence/ANIMATION_POLYGON_REGISTRY_WRAPPER_47_STRICT_EXACT.md).
  Some STL-like array/range and tag helpers are **origin-pending**, despite
  being fully strict exact.
- [Original 985B four-corner projection and two 455B colored shape methods](evidence/ANIMATION_CORNER_PROJECTION_985_VERTEX_DRAW_455_STRICT_EXACT.md),
  [660B ellipse LINESTRIP /863B ellipse TRIANGLEFAN](evidence/ANIMATION_SHAPE_ELLIPTIC_660_863_STRICT_EXACT.md),
  and [375B point /809B alternate fan /583B alternate line](evidence/ANIMATION_SHAPE_FINAL_THREE_375_809_583_STRICT_EXACT.md).
- [Original 4,347B Animation Mode8](evidence/ANIMATION_DRAW_MODE8_4347_STRICT_EXACT.md),
  [2,769B Mode6](evidence/ANIMATION_DRAW_MODE6_2769_STRICT_EXACT.md),
  [1,378B Mode6 setup](evidence/ANIMATION_DRAW_MODE6_SETUP_1378_STRICT_EXACT.md),
  [1,996B Mode7 setup](evidence/ANIMATION_DRAW_MODE7_SETUP_1996_STRICT_EXACT.md),
  [2,136B mesh24/25](evidence/ANIMATION_DRAW_MESH2425_2136_STRICT_EXACT.md),
  and [2,169B closed LINESTRIP](evidence/ANIMATION_SHAPE_LINESTRIP_2169_STRICT_EXACT.md).
- [The current handoff's protected storage / replay rules](RE_HANDOFF.md).

**Current verified checkpoint:** **1,443 source-present mappings, 1,443
strict units from 390 pinned object/receipt providers, and 712 distinct
original authored whole-exact game functions /249,793 `.text` bytes**.
This is a dated snapshot, not a whole-game completion fraction. Refresh
it with `scripts/repo-python scripts/report-reconstruction-status.py
--summary` when new source is admitted.

These documents retain unique native observations, source contracts, compiler
results, fixture domains and reference-review decisions. Every checkpoint and
host-scenario count is **dated historical evidence**, not a competing live
status. Later exact admissions supersede earlier descriptions of their
callers/parents as nonexact, without altering earlier receipts. For the live
native exact inventory use the [current handoff](RE_HANDOFF.md),
[generated progress](PROGRESS.md) and canonical source ledgers. Historical
private `build/` paths may have been retired for storage; native evidence and
cited private snapshots are retained, and disposable probe objects can be
regenerated from original sources. The immediately preceding **813-line**
long handoff is preserved at `git show 3e0f343:docs/RE_HANDOFF.md`;
earlier 1,253/1,689-line handoffs are also in Git history. The concise
[handoff](RE_HANDOFF.md) is **the sole current status/priority page**.
Compiler scores labelled "current" in historical entries below mean
**current at that checkpoint**, not the live source or accepted count.

## Original 2,169B closed five-vertex line-strip renderer whole-native strict exact

- [CORE/RECON-856 — whole 2,169B/533-i386 original five-vertex closed line-strip shape renderer strict native exact](evidence/ANIMATION_SHAPE_LINESTRIP_2169_STRICT_EXACT.md) — independently original PE all 12 true E8 call/destination roles and 17 HIGHLOW site/targets, natural two four-float anchor arrays, 5×20B typed output vertices and real 65,536×20B pool capacity. Corrected native `D3DPT_LINESTRIP=3` vs rejected triangle-fan guess, five geometry/color/XY updates, native 0x68 frame and ret0x24. **2,169/2,169 whole strict original relocated bytes, 533/533 x86, 2,053/2,053 nonreloc**. Single new provider/whole unit and scoped shared-header closure replays, original 5,993B main Draw stays NONEXACT. Live **610 authored whole exact /217,288 native code bytes**, **1,256 source mappings /1,257 strict units /275 objects**; no full replay.

## Polygon 60B segment and 75B/80B array constructor whole strict exact; 113B/78B still open

- [CORE/RECON-905 — 60B whole polygon segment constructor strict exact and 75B/80B original 4-byte cell array constructor strict exact](evidence/ANIMATION_POLYGON_SEGMENT_CONSTRUCTION_60_75_NATIVE_EXACT.md). Original PE independently authenticates three plus one E8 and all 3 HIGHLOW roles of the array helper; exact 60B C++20 source uses **61 Vector2, 61 four-byte cells, 62 radii**. 75B array constructor includes **five genuine original INT3 alignment bytes**, whole **80/80 comparison** with 75/75 actual function coverage. After changing shared segment header, only **4 actual affected providers /42 old strict units** cold rebuilt, **42/42 remain exact**, and a fifth new native provider replays 2/2. The game constructor adds **one authored original head /60 native bytes**; origin-unproven 75B helper does not add authored credit. Live 1,331 source /1,330 strict units /302 objects, game exact 639/234,689B.

- [CORE/RECON-904/905 — original 113B polymorphic group ctor and 78B three-segment/75B Vector2 array constructor frontier](evidence/ANIMATION_POLYGON_GROUP_CTOR_113_ARRAY_78_FRONTIER.md). An original-PE-informed 113B C++ polymorphic derived constructor yields **113/113 structural candidate when `/EHsc` omitted** (93/93 nonrelocation), but disagrees with the accepted 156B C++17 factory's direct-pointer `/sdl` auto-zero protocol. Preserved all failed dirty source hypotheses in ignored `.analysis`; **no incorrect second class or invented pointer field admitted**, no 113B exact credit.

## Original 113B polygon Motion group constructor and 49B scalar deleting wrapper whole strict exact

- [CORE/RECON-907 — **113B/30-i386 complete group construction Boss whole strict exact** plus **49B/18-i386 compiler scalar deleting wrapper exact**](evidence/ANIMATION_POLYGON_GROUP_CTOR_113_DELETE_49_STRICT_EXACT.md). Original-only PE verifies ctor four true E8 +one vtable HIGHLOW, deleting wrapper two E8, real polymorphic 8B AnimationCallback base, original three-segment array ctor and Timer/Vector3, and real native vtable 0x56EE50 update/draw destinations. Correct C++20 default- (not value-) initialization eliminates a spurious `memset(0xB7C)`. Also restores virtual `update`/`draw` source identities and C++17 factory forwarding `Animation*` without changing accepted whole native code. **11/11 strict units across four affected cold objects**. +113 game authored bytes; 49B wrapper compiler-excluded. Original 20B ordinary destructor still NONEXACT, sixth original vtable slot still a linkage frontier; no full replay. Live authored 640/234,802B, source 1,334, units 1,333, objects 304.

## Original 78B C++20 polygon segment array constructor whole strict exact

- [CORE/RECON-906 — whole original 78B/27-i386 segment triple std::array constructor plus five genuine INT3 bytes strict exact](evidence/ANIMATION_POLYGON_SEGMENT_ARRAY_78_STRICT_EXACT.md). Original 3*0x3D4 vector construction, three PE HIGHLOW (EH/cookie/whole-exact 60B child), one original E8 to 0x40BC20; **83/83 full canonical relocated contribution**. 60B ctor and 75B color-array instantiation survive distinct natural no-EH/EH C++20 profiles, all **45/45 units in six affected cold objects** pass. No new authored-game credit (origin=unknown/review). Live 1,332 source/1,331 strict/303 objects, authored 639/234,689B. 113B parent remains NONEXACT.

## Original polygon 156B C++17 allocation factory whole strict exact

- [CORE/RECON-903 — original complete 156B/46-i386 group diagnostic allocator template factory strict exact](evidence/ANIMATION_POLYGON_GROUP_FACTORY_156_NATIVE_EXACT.md). Original-only PE verifies **four E8 absolute call destinations** (`operator new`, class zero-init, `std::forward`, 113B group constructor) and **two HIGHLOW** EH/cookie fields. Natural typed original `class NativePolygonMotionGroup` at 0xBAC and C++17 `/sdl` compiler generate **156/156 complete canonical bytes**; corrected original 47B group wrapper now calls the genuine diagnostic allocator global at `0x5B8894` and stays **47/47 exact**. Affected-only **7/7 units, two cold objects**, no broad replay; the new template function remains `origin=unknown/review`, no authored-game code credit. Live 1,329 source/1,328 strict/301 objects, authored unchanged 638/234,629B.

## Polygon 27 native C++20 STL range closure helpers whole strict exact

- [CORE/RECON-902 — 27 separate 17B–48B original std-range helper functions, 811 native physical bytes strictly exact](evidence/ANIMATION_POLYGON_DROP_CLOSURE_27_STRICT_EXACT.md). The original-only PE verifies 27 entire true function boundaries and **24 E8 site/targets /zero HIGHLOW**, and the pinned source object provides **27/27 independent full canonical exact units**. Together with four earlier drop-view leaves and the authored original 827B parent, one bounded cold provider replay passes **32/32**. All new helpers remain **origin=unknown/review**, no game-authored native byte credit. Existing `std::views::drop` factory/pipe 29B/59B bodies do **not** match, so they are excluded. Live **1,328 source /1,327 strict /300 objects**, game exact **638/234,629B**.

## Entire original 827B polygon dynamics Boss whole strict exact

- [CORE/RECON-901 — **827B/237-i386 original game dynamics whole strict exact**](evidence/ANIMATION_POLYGON_DYNAMICS_827_STRICT_EXACT.md). All **31/31 original REL32 E8** plus **10/10 original DIR32 HIGHLOW** site and target roles independently attested, **663/663 nonrelocation and 827/827 complete original bytes** exact from natural MSVC C++20 after native array access and index-before-Angle lifetime reconstruction. This credits **one authored game Boss and 827 original `.text` bytes**; seven older iterator leaves and four 16B/93B helpers remain origin-unverified and excluded from authored code. Only the changed three-source include closure is cold-replayed; no full graph replay. Live **638 authored exact /234,629 native bytes**, 1,301 source-present /1,300 strict units /300 objects.

## Original polygon C++20 62/61 array bounds and four additional strict native helpers

- [CORE/RECON-900 — source-native C++20 `drop(1)` reconstruction plus four 16B/93B exact helper bodies](evidence/ANIMATION_POLYGON_DROP_VIEW_62_61_NATIVE_EXACT.md). The original 827B/237-instruction Boss has 31 real E8 and ten HIGHLOW; natural source now compiles 768B/225 x86/31 E8 versus previous 513B/137 x86/7 E8. **Parent NONEXACT.** Four whole helper bodies are fully strict exact, **218B of origin-unproven library code**, not new authored game credit; bounded one-source cold replay. Live 1,301 source, 1,299 strict units, 300 object providers, game exact still 637/233,802B.

## Polygon group native 140B tick Boss exact; 827B counted-range dynamic update source and seven exact iterator leaves

- [CORE/RECON-893/894 — original 140B/46-i386 polygon tick whole strict exact, 827B/237-i386 dynamics source PRESENT/NONEXACT and seven original 19B–32B counted-range helpers whole strict exact](evidence/ANIMATION_POLYGON_DYNAMICS_827_TICK140_ITERATORS_STRICT_FRONTIER.md) — source-independent original PE verifies **all six real tick E8 site/targets, zero HIGHLOW**, **all 31 native 827B E8 and ten original HIGHLOW site/targets**, and genuine 4/8-byte pointer stepping/float-pointer EAX results. The original 140B function ends at `ret +0x8B` followed by **four distinct INT3 alignment bytes** before the 827B next head; ordinary C++ correctly emits **140/140 strict bytes** and does not fake padding. Seven iterator helpers **19/19 +22/22 +22/22 +27/27 +27/27 +32/32 +32/32** original native bytes accepted (seven strict units/one object) but their likely C++ STL/template provenance remains unknown, so no game-authored code credit. 827B source uses the real existing polygon segment owner but currently compiles 513B/137 x86 and is explicitly **NONEXACT**. Live **637 authored whole-original game exact functions /233,802 native bytes**, **1,297 source-present mappings /1,295 strict native units /299 pinned objects**, scoped replay of only affected group, palette and iterator source providers, never graph-wide cold replay.

## Original 47B registry-to-polygon group cdecl wrapper now whole strict exact

- [CORE/RECON-892 — original 47B/18-i386 cdecl registry wrapper whole-native strict exact](evidence/ANIMATION_POLYGON_REGISTRY_WRAPPER_47_STRICT_EXACT.md) — locked PE independently validates its **two real E8 physical site/absolute targets and two true HIGHLOW data field/targets**, including registry marker/global and the still separate original 156B resolver, followed by the already whole-exact 296B configuration Boss. Initial `void` C++ source emitted an extra `/Od` NOP (48B/19 x86); returning the real 296B `int32_t` EAX value restores entire **47/47 original bytes**, original cdecl stack ABI and all physical relocation sites. Existing group source replays 5/5 strict units with one cold object; authored game exact becomes **636 physical functions /233,662 original native bytes**, **1,288 source mappings /1,287 units /298 objects**. 156B resolver and 104B outline wrapper remain NONEXACT, no full replay.

## Original 120B polygon segment palette Boss and 31B/31B typed forwarding leaf pair strictly exact

- [CORE/RECON-889/890/891 — whole original 120B/39-x86 palette, two 31B/14-x86 color/radius forwarding leaves and exact 8B adjacent scalar `.rdata`](evidence/ANIMATION_POLYGON_PALETTE_120_TAG_31_STRICT_EXACT.md) — original locked PE independently attests all **5 E8+1 HIGHLOW** palette fields and **1 E8/zero HIGHLOW** for each tag wrapper. Normal C++ on its original-compatible distinct `/GS` without `/sdl` TU, with natural typed reference assignment and one meaningful source local scope, emits **120/120 +31/31 +31/31 whole relocated exact native bytes**. Its real `16.0f,32.0f` adjacent PE `.rdata` is also **8/8B exact** in one COFF region. Refactored shared slot header retains original four **296B/233B/23B/19B strict exact units** (4/4 replay) while new palette source passes 3/3 units. Authored credit conservatively **+1 game head/+120 `.text` bytes**, both 31B wrapper origins pending. Live **635 game exact /233,615 bytes**, **1,287 mapped /1,286 strict units /298 objects**, no full replay.

## Whole original 296B polygon group configuration Boss native strict exact

- [CORE/RECON-887 — entire original 296B/90-i386 polygon three-slot configuration Boss](evidence/ANIMATION_POLYGON_GROUP_CONFIG_296_STRICT_EXACT.md) — locked PE independently confirms all eleven actual E8 site/targets, zero native HIGHLOW and authentic 47B game caller. Initial complete ordinary C++ 304B/98 x86 had **eight /Od NOPs from seven redundant nested source block scopes**. Retaining the meaningful local receiver variables in one scope restores native **296/296 whole bytes, 252/252 nonrelocation**, original `0x2C` frame and all E8 positions. The same cold source object still provides prior exact **233/233 +23/23 +19/19** game/array methods: **4/4 scoped canonical units, one object**. Live **634 hand-authored game exact /233,495 `.text` bytes**, **1,284 mapped /1,283 strict units /297 objects**. The 120B palette child remains separate and original 104B polygon caller NONEXACT; no full replay.

## Complete original 233B polygon Motion group Boss and 23B/19B array helpers native strict exact

- [CORE/RECON-884/885/886 — 233B/78-x86 original polygon group Boss, plus whole 23B and 19B native array helpers](evidence/ANIMATION_POLYGON_MOTION_GROUP_233_23_19_STRICT_EXACT.md) — immutable PE independently attests **all nine original E8 physical site/destinations, two PE HIGHLOW field/targets** and a real three-element `0x3D4`-stride array, `+0xB9C` cached Vector3 and `+0xBA8` live-position flag. Ordinary C++ with two real separate array-base pointer lifetimes and one used loop-item pointer compiles to exact **233/233 native bytes** and exact **23/23 +19/19** native helper bodies (three canonical units/one pinned object). Both helpers are provenance-uncertain and **excluded from hand-authored game bytes**; original 104B outline child remains NONEXACT. Live **633 authored whole-native exact game functions /233,199 bytes**, **1,283 source maps /1,282 strict units /297 objects**. Only new source replayed, no graph-wide cold replay.

## Native Motion polygon filled-fan 76B wrapper strict exact; 104B stroke sibling source-present NONEXACT

- [CORE/RECON-882/883 — native original 76B/27-x86 polygon fan caller exact and 104B/36-x86 outline sibling NONEXACT source](evidence/ANIMATION_POLYGON_MOTION_CALLERS_76_104_FRONTIER.md) — immutable PE authenticates three original E8 destinations for each and genuine PE HIGHLOW globals, plus the real 233B parent sites. The 76B wrapper calls earlier whole exact 455B vertex fan with count61 and is **76/76 native strict exact**. The adjacent 104B wrapper calls earlier exact 1,204B polygon stroke with count60 and native 16.0f thickness; it naturally compiles 102B/34 x86, missing original ESI register lifetime, therefore **no invented exact bytes**. Live **632 game whole-native exact methods /232,966B**, **1,280 source mappings /1,279 strict units /296 objects**. Only changed source compilers replayed, no full graph.

## Entire original 1,204B polygon stroke TRIANGLESTRIP Boss complete strict native exact

- [CORE/RECON-880 — whole original 1,204B/354-x86 polygon outline Boss, strict exact](evidence/ANIMATION_POLYGON_OUTLINE_1204_STRICT_EXACT.md) — original immutable PE independently attests **all 20 genuine E8 site/target pairs plus eight real HIGHLOW field/target roles**, actual first/last/interior polygon joins and four real direct E8 into the two newly exact by-value Vector2 compound methods. Natural C++ recovered original one used mutable vertex pointer; reducing an initial 1,213B/356 x86 to native **1,204B/354 x86, 0xA8 frame**, all **1,092/1,092 nonrelocation and 1,204/1,204 whole relocated bytes exact**. Original actually generates 2×count 20B vertices and submits a `2*count−2` triangle strip but advances the persistent cursor only count records; preserve it. One physical game head/+1,204 original `.text` bytes credited. Live **631 exact game heads /232,890 native bytes**, **1,278 source mappings /1,278 strict units /295 objects**, affected renderer-header source-scoped replay only, no full cold replay; 5,993B main Draw still NONEXACT.

## Original game Vector2 compound assignment value-return leaves complete strict exact

- [CORE/RECON-879 — whole original 72B Vector2::operator*= and 77B Vector2::operator+=, by-VALUE return, strict exact](evidence/ANIMATION_VECTOR2_COMPOUND_VALUE_72_77_STRICT_EXACT.md) — independently locked original PE proves both full body lengths, 24/26 x86 heads, hidden 8B by-value output, `ret 8`, zero real native E8/HIGHLOW, and four real original E8 callers inside **still source-absent 1,204B polygon outline Boss**. Ordinary C++ compiles **72/72 +77/77 entire original strict bytes**, two new game physical heads/+149 distinct native bytes. Live **630 game whole-native exact functions /231,686 `.text` bytes**, **1,277 source mappings /1,277 strict units /294 pinned objects**. Header-affected exact sources replayed individually; no full cold replay.

## Original 96B quad corner anchor `.rdata` now exact; whole 1,486B rotated corner Boss source (NONEXACT)

- [CORE/RECON-878 — real 96B/24-float 2-axis ×3-mode ×4-corner data source exactly matches original game `.rdata`, and entire 1,486B rotated projection Boss source frontier](evidence/ANIMATION_CORNER_AXIS_96_ROTATED_1486_FRONTIER.md) — original PE proves the full 96B at `0x56E140` SHA-256 `8621c0...`, **96/96 compiled COFF data bytes** under one authentic external C++ symbol, plus entire **1,486B/372-i386** rotated game method, original **13 E8 +9 HIGHLOW** physical roles and two real game callers. Natural C++ parent is still **1,485B/371-x86 NONEXACT**; MSVC does not naturally emit the original single `NOP` after Angle ctor at `+0x41` despite 12 source initialization and three compiler-profile probes. Only a private in-memory alignment diagnostic matches **1,398/1,398 other nonrelocation bytes**; no patch, fake strict unit or new code credit. Source-present count **1,275**, original whole code remains **628 heads /231,537 bytes, 1,275 strict units /293 objects**. Only affected old exact 985B source rebuilt; no global cold replay.

## Whole original 985B quad projection and two independent 455B colored vertex methods now strict exact

- [CORE/RECON-874/875/876 — entire original 985B/233-x86 corner projector plus native 455B/129-x86 TRIANGLEFAN and 455B/129-x86 LINESTRIP renderers](evidence/ANIMATION_CORNER_PROJECTION_985_VERTEX_DRAW_455_STRICT_EXACT.md) — independently locked PE verifies **all 14 genuine E8 site/target pairs and 19 real HIGHLOW field/targets**, original 96B **2-axis ×3-mode ×4-corner** table at `0x56E140`, and multiple actual game caller E8s. Original projection mode indexes are 16B strides; correcting the earlier float-scalar indexing restores two native SHL4 instructions. Three natural C++ sources now strictly match **985/985 +455/455 +455/455 original relocated bytes**, crediting three unique game originals/+1,895 disjoint `.text` bytes. Live **628 game exact /231,537 code bytes**, **1,274 mapped /1,275 strict units /293 objects**. 5,993B main Draw remains NONEXACT, header include-closure replay only and no full cold replay.
- [244B Animation corner projection dispatcher — strict exact](evidence/ANIMATION_CORNER_PROJECTION_DISPATCH244_SOURCE_FRONTIER.md) — original 244B/79-i386 body and 16B switch table, all 11 relocations, full 260B strict canonical replay.

## Whole 375B POINTLIST, 809B alternating TRIANGLEFAN and 583B alternating LINESTRIP renderers strict exact

- [CORE/RECON-869/870/871 — complete original 375B/100-i386 point, 809B/214-i386 alternating fan and 583B/160-i386 alternating line](evidence/ANIMATION_SHAPE_FINAL_THREE_375_809_583_STRICT_EXACT.md) — locked original PE independently confirms **19 real E8 site/targets and 17 genuine HIGHLOW fields/target values**, true fixed 65,536×20B typed vertex pool and two signed i%2 radius-selection branches. Normal pinned C++ produces **375/375 +809/809 +583/583 whole original native bytes exact** (not copied binary or NOP padding). Adds **three unique game-authored whole functions/+1,767 bytes**, live **625 game exact /229,642 native `.text` bytes**, **1,271 mappings /1,272 strict units /290 objects**. Changed header include-closure only replayed; 5,993B main Draw remains independently NONEXACT, no full cold replay.

## Complete original 660B ellipse LINESTRIP and 863B ellipse TRIANGLEFAN now strict native exact

- [CORE/RECON-867/868 — complete original 660B/178-i386 elliptic LINESTRIP and 863B/226-i386 elliptic TRIANGLEFAN, separate whole-function strict exact](evidence/ANIMATION_SHAPE_ELLIPTIC_660_863_STRICT_EXACT.md) — original immutable PE independently authenticates **24 native E8 physical call sites/target heads and 17 PE HIGHLOW field/target pairs**, true fixed 65,536×20B vertex pool and actual original D3D9 types 3/6. The fan genuinely emits an indexed center vertex and its original **Vector3 ctor E8 at +0x132 precedes pointer increment** at +0x137/+0x13A/+0x13D, correcting the earlier source reversal (13 nonrelocation bytes different) without padding. Pinned normal C++ strict replay **660/660 +863/863 full original relocated bytes**, no duplicate main-Draw code credit. Adds two original-authored game functions/+1,523 `.text` bytes, live **622 whole game exact /227,875 native bytes**, **1,268 source mappings /1,269 strict units /287 objects**. Shared header consumers replayed in scope only; 5,993B enclosing Draw stays NONEXACT.

## Whole 899B alternating-radius TRIANGLESTRIP renderer Boss now strict native exact

- [CORE/RECON-866 — full original 899B/236-x86 alternating-radius game renderer](evidence/ANIMATION_SHAPE_ALTERNATING_899_STRICT_EXACT.md) — original immutable PE independently attests seven native E8 site/targets, ten genuine PE HIGHLOW fields, and three real calls from still-NONEXACT 5,993B main Draw. Four precomputed **actual local radii** and two signed `i%2` tests per loop distinguish the source from an incorrect recalculation candidate of 887B/232 x86; restoring meaningful data lifetimes yields native `0x3C` frame and **831/831 nonrelocation +899/899 full relocated strict bytes**. D3D9 type5 dual 20B vertices, counted once as one game exact original. Live **620 whole authored exact /226,352 native code bytes**, **1,266 mapped /1,267 units /285 objects**. Only changed renderer-header providers scoped replayed, no complete cold replay.

## Whole 1,001B rotated-ring and 1,116B two-point renderer Bosses now strict native exact

- [CORE/RECON-864/865 — original 1,001B/258-x86 rotated dual-radius TRIANGLESTRIP and 1,116B/282-x86 two-endpoint LINESTRIP, both whole-native strict exact](evidence/ANIMATION_SHAPE_ROTATEDRING_1001_TWOPOINT_1116_STRICT_EXACT.md) — immutable PE independently validates **25 genuine E8 physical call/target roles and 26 true HIGHLOW field/target roles**. The 1,001B parent uses real Vector3 construction, four trig calls and two XY rotations; the 1,116B LINESTRIP original emits **five real reciprocal-W assignments** despite submitting only two vertices. Pinned MSVC whole original relocated strict replays **1,001/1,001 +1,116/1,116B exact**, unique game original code credit **+2 functions /+2,117 disjoint `.text` bytes**. Live **619 game exact heads /225,453 native bytes**, **1,265 mapped /1,266 strict units /284 objects**. Changed shared-header sources replayed in scope; parent 5,993B main Draw remains NONEXACT, no unfiltered cold replay.

## Whole original 541B simple LINESTRIP and 766B dual-radius TRIANGLESTRIP both strict exact

- [CORE/RECON-862/863 — original complete 541B/147-x86 circular LINESTRIP and 766B/201-x86 dual-radius TRIANGLESTRIP Bosses](evidence/ANIMATION_SHAPE_POLAR_LINES_541_766_STRICT_EXACT.md) — original locked PE independently attests each game function's real E8 site/destinations (6 and 7) and HIGHLOW fields (5 and 8), original 65,536×20B typed sprite pool and signed count gates, real angular parameter slot reuse, one-perimeter versus actual distinct inner/outer two-vertex output. Correct original D3D9 types **3 LINESTRIP** and **5 TRIANGLESTRIP**; full pinned source strict replay **541/541 and 766/766 bytes**, no invented extra Graphics depth state. Two game physical authored functions newly credited, **617 exact game functions /223,336 code bytes**, **1,263 source mappings /1,264 strict units /282 pinned objects**. Only changed header dependent sources scoped; 5,993B original Draw main NONEXACT; no unfiltered replay.

## Original 971B rounded LINESTRIP Boss and 755B simple TRIANGLEFAN Boss strictly exact

- [CORE/RECON-860 — entire original 971B/255-x86 rounded LINESTRIP renderer](evidence/ANIMATION_SHAPE_ROUNDEDLINE_971_STRICT_EXACT.md) — full original source and immutable PE original-body attestation, exact `0x28` frame/`ret 0x20`, unsigned typed 65,536×20B renderer pool, signed-quarter rotated perimeter without a center, original D3D9 type3 LINESTRIP, **9/9 E8 and 18/18 HIGHLOW original physical site/targets**, **863/863 nonrelocation plus 971/971 whole strict relocated bytes**. Distinct from already strict 1,174B rounded TRIANGLEFAN.
- [CORE/RECON-861 — entire original 755B/197-x86 simple TRIANGLEFAN renderer](evidence/ANIMATION_SHAPE_SIMPLEFAN_755_STRICT_EXACT.md) — real typed center vertex[0], original source input angle slot reused for `2*pi/count` step, one genuine center and perimeter geometry, original D3D9 type6 TRIANGLEFAN with **8/8 E8 and 8/8 HIGHLOW native field/target roles** and **691/691 nonrelocation /755/755 complete strict bytes**. Combined two real authored game functions add 1,726 unique native bytes. Live **615 game functions /222,029 `.text` bytes**, **1,261 mapped /1,262 strict units /280 canonical objects**. Only changed source/header consumers replayed; the 5,993B main Draw remains independently NONEXACT and no full graph cold replay was run.

## Original 1,174B rounded-triangle fan Boss and 240B outline wrapper leaf both strict exact

- [CORE/RECON-859 — whole original 1,174B/303-i386 rounded-fan Boss](evidence/ANIMATION_SHAPE_ROUNDEDFAN_1174_STRICT_EXACT.md) — native original 9 E8 and 19 PE HIGHLOW site/targets, authentic 65,536×20B buffer, center vertex[0] and signed-quarter rotating perimeter. Correcting the live center field accesses from direct pointer to original typed `[0]` explains the 81B missing native body; full source now **1,062/1,062 nonreloc and 1,174/1,174 strict bytes**, original D3D9 TRIANGLEFAN type6; one game-authored physical function newly credited.
- [CORE/RECON-858 — whole original 240B/76-i386 outline rectangle wrapper](evidence/ANIMATION_SHAPE_OUTLINE_240_STRICT_EXACT.md) — actual packed-alpha halving with native two shifts, native 1.0f rectangle width/height margin and **two original E8 to the independently exact 1,980B rectangle**. Two real PE HIGHLOW and true native game main-Draw caller provenance, complete **240/240 strict bytes**. One distinct authored original credited. Both functions require two new original source/COFF providers, scoped replays only, no full graph. Live **613 game whole-native exact /220,303 `.text` bytes**, **1,259 source mappings /1,260 units /278 providers**. Enclosing 5,993B Draw remains NONEXACT.

## Whole original 1,601B three-vertex triangle renderer strict exact

- [CORE/RECON-857 — entire original 1,601B/394-i386 game-authored triangle Boss whole-native exact](evidence/ANIMATION_SHAPE_TRIANGLE_1601_STRICT_EXACT.md) — immutable PE independently validates 11 E8 and 19 HIGHLOW physical site/targets, real `0x50` frame/RET0x24, native fixed 65,536×20B pool, true 3-slot X/Y anchor arrays and original negative/third/half scalar constants. Natural C++ uses three genuine 78B XY calls and native D3D9 TRIANGLESTRIP type5 primitive count1. Pinned MSVC whole source **1,481/1,481 nonrelocation and 1,601/1,601 strict relocated original bytes exact**, one full original authored game Boss newly credited; live **611 whole exact /218,889 bytes, 1,257 mapped /1,258 strict /276 providers**. Shared return ABI corrected and affected old sources replayed in scope; 5,993B main Draw Boss still NONEXACT and no all-graph replay.

## Whole 2,169B original closed LINESTRIP shape Boss strict exact

- [CORE/RECON-856 — complete 2,169B/533-x86 Animation closed line-strip shape renderer strictly exact](evidence/ANIMATION_SHAPE_LINESTRIP_2169_STRICT_EXACT.md) — original PE independently attests 12 native E8/17 HIGHLOW physical positions/true targets, 4 sign-mask/4 half/5 one globals, 0x68 original frame and 5×20B real ring vertices. The original D3D9 DrawPrimitiveUP type **3 LINESTRIP**, four primitives, is materially different from triangle fan type6; correcting this one real argument resolves the last nonrelocation byte at original +0x835, completing **2,053/2,053 nonrelocation bytes and 2,169/2,169 strict relocated bytes**. Original sibling rectangle 1,980B and helper XY 78B remain distinct; shared real int-return ABI corrected and affected already exact units scoped replayed. Live **610 whole authored exact game functions /217,288 game `.text` bytes**, **1,256 mapped /1,257 units /275 objects**. Enclosing 5,993B main Draw dispatcher remains NONEXACT; no full cold replay.

## Entire original 1,980B rectangle shape Boss now complete strict native exact

- [CORE/RECON-855 — whole native original 1,980B/486-i386 4-vertex rectangle renderer, strict exact](evidence/ANIMATION_SHAPE_RECT_1980_STRICT_EXACT.md) — independent original PE confirms 12 E8 game/native call site/targets, 16 original HIGHLOW fields (including 4 authentic 128-bit SSE sign-XOR mask owners), real `0x68` frame and two genuine four-float X/Y anchor arrays, original typed 65,536×20B pool and 4 typed vertices with full D3D9 submission. Natural C++ meaningful used anchor-local operands, three original modes per dimension and separate eight vertex XY updates yield **486/486 native instruction heads, 12/12 call sites, 16/16 data sites, 1,868/1,868 nonrelocation bytes, 1,980/1,980 whole relocated exact bytes**. Shared signature corrected to real int ABI; 11 affected previously exact units replayed individually; enclosing 5,993B Draw main remains NONEXACT. Live **609 authored game exact heads /215,119 native code bytes**, **1,255 source mappings /1,256 strict units /274 objects**; no full cold replay.

## Whole original 78B/20-i386 game shape XY transformation now strict exact

- [CORE/RECON-854 — native original 78B cdecl Vector2 rotate-translate function, complete strict exact](evidence/ANIMATION_SHAPE_XY78_STRICT_EXACT.md) — original PE independently attests native 20 i386 and zero E8/HIGHLOW, native real x*cos−y*sin+tx/x*sin+y*cos+ty float lane order, and **eleven original game caller E8 sites** across 1,980B/2,169B/1,601B shape parents. Natural one-source pinned C++ **78/78 entire native bytes** directly identical and cold strict replay exact. Distinct game physical head credited once; calling geometry parents remain NONEXACT. Live **608 authored game exact functions /213,139 `.text` bytes**, **1,254 source mappings /1,255 strict units /273 pinned objects**; one new object/provider only and no full cold replay.

## Whole 1,468B original polygon ring/strip renderer Boss now strict native exact

- [CORE/RECON-853 — full original 1,468B/387-i386 game-authored shape-ring generator, whole-native strict exact](evidence/ANIMATION_SHAPE_RING_1468_STRICT_EXACT.md) — immutable original PE independently attests eleven real E8 calls and 26 HIGHLOW fields, authentic `±π`, 18 `2.0f`, 2 `1.0f` and four Graphics globals. Original unsigned 65,536×20B capacity guard, one advancing inner/outer vertex cursor, signed quarter-angle ring dimensions and 20B native triangle-strip draw. Natural C++ compiler emits **1,468B/387 x86**, original `0x2C` frame and `ret 0x28`, **11/11 E8 and 26/26 HIGHLOW site/target pairs**, **1,320/1,320 nonreloc** and full **1,468/1,468 strict relocated bytes**. Shared header changed from provisional void to real int ABI; 10 affected strict units independently cold-replayed with zero differences and focused 5,993B Draw dispatcher probe preserves NONEXACT original roles. Live **607 game-authored exact functions /213,061 code bytes**, **1,253 source mappings /1,254 strict units /272 objects**; no unfiltered replay.

## Whole native 612B Animation strip9 rendering method now strict exact

- [CORE/RECON-852 — original full 612B/182-i386 Animation strip9 renderer and true 2-bit render-color mode, strict exact](evidence/ANIMATION_DRAW_STRIP_MODE9_612_STRICT_EXACT.md) — independent original 11 E8 positions/target heads, five true PE Graphics HIGHLOW sites, original `0x40` frame/ret0xC, 28B vertex stride, actual Animation+0x4A0 native byte SHR/AND/MOVZX/JE protocol and D3D9 FVF/state. Genuine observable texture prep is sequenced before original flag read, allowing the pinned compiler to emit **no extra NOP**, exactly the original **612B/182 x86 and 548/548 non-relocation bytes**. One new physical game-authored function with **612/612 canonical strict relocated bytes** via one cold source/provider; live **606 game exact /211,593 original bytes**, 1,252 mappings/1,253 units/271 providers. The larger enclosing 5,993B Draw Boss still NONEXACT; no full replay.

## Entire 534B Animation strip11 renderer whole-native strict exact

- [CORE/RECON-851 — full original 534B/159-i386 native Animation strip mode11 renderer, strict exact](evidence/ANIMATION_DRAW_STRIP_MODE11_534_STRICT_EXACT.md) — real 28B vertex stride, original flag bit21 guard, native renderer FVF/Texture/Stage cache and Graphics depth disable, real native `0x3C` frame/ret0xC. Independently original-only PE verifies all 10 E8 site/targets and six Graphics HIGHLOW field positions. Natural one-source pinned MSVC **534/534B whole native exact**, real 470/470 non-relocation bytes, scoped 1/1 new provider replay; source present 1,251, strict units 1,252/providers270, **605 game-authored exact functions /210,981 game `.text` bytes**. Entire 5,993B main draw dispatcher still NONEXACT; no full cold replay.

## Complete original 4,347B Animation Mode8 renderer, all six native rotation-order cases strict exact

- [CORE/RECON-850 — whole 4,347B/1,063-x86 Mode8 native Animation Draw renderer with six real six-pointer switch modes, 4,372/4,372B strict exact](evidence/ANIMATION_DRAW_MODE8_4347_STRICT_EXACT.md) — immutable original PE independently validates original `0x1BC` frame, 101 actual E8 site/target roles (including 41 folded getter/constructor calls, 18 multiplies and 18 imported X/Y/Z rotations), 39 code-body HIGHLOW and all six separate after-RET case pointers, one real compiler NOP. Natural C++ restores original `Animation+0x493` byte guard, `+0x4A2` real bitfield, every original XYZ rotation ordering, true matrix row pointer and original Graphics/texture/FVF/DrawPrimitive timeline. All **101 E8 physical offsets and 39+6 HIGHLOW field sites/targets** match; seven compiler generated local COFF case/table labels exactly coincide with independently physical PE original code heads; **3,788/3,788 non-relocation code/table bytes identical**. Fresh one-source/one-provider strict replay **4,372/4,372B zero differences**. One genuine original game Boss credited, live **604 whole-authored exact functions /210,447 `.text` bytes**, **1,250 source mappings /1,251 strict units /269 canonical objects**. Enclosing 5,993B Animation Draw main Boss remains distinct NONEXACT; no whole cold replay.

## Graphics D3D9 depth-write enable state, full 92B original exact

- [CORE/RECON-849 — complete original 92B/30-x86 Graphics Z-write enable state, strict exact](evidence/GRAPHICS_DEPTH_WRITE_ENABLE_92_STRICT_EXACT.md) — independent original PE at `0x004DDFE0` confirms true Graphics+0xDBC compare/store=1, one original E8 to already strict `0x004455C0` pool flush, one genuine HIGHLOW to `0x005C0028`, D3D9 state 14/value1 and a real original `0x004430B8` call from the now exact 2,136B Mesh Boss. Natural new single-source pinned MSVC **92/92 strict byte replay**, zero affected old exact units. One distinct authored exact physical head +92B; live **603 whole game functions /206,100 original `.text` bytes**, **1,249 source mappings /1,250 strict units /268 objects**. No full replay.

## Whole 2,136B Animation Mesh24/25 textured-strip renderer now strict native exact

- [CORE/RECON-848 — complete 2,136B/504-x86 Animation Mesh mode24/25 original renderer, strict exact](evidence/ANIMATION_DRAW_MESH2425_2136_STRICT_EXACT.md) — original-only whole PE verifier confirms `0x130` frame, `ret 0xC`, all 32 E8 physical call sites/destinations and all 20 PE HIGHLOW fields, three real 5,993B Draw parent calls. The natural C++ shares genuine folded matrix pointer-getter ABI (8 original ECX getter/constructor E8 total), native D3DX XYZ transformations, real SpriteData texture-state cache and Texture0 transform, and native D3D9 `SetTextureStageState(0,6/3,0)`. Restored original depth-write bit4 `JNE`, direct texture/cache field lifetimes and original vtable arguments. Pinned compiler emits **2,136B/504 i386** and native `0x130` frame, **1,928/1,928 nonrelocation bytes +52 exact original relocation roles, entire 2,136/2,136B strict replay**. One physical original game-authored code function newly credited, **602 whole game functions /206,008 `.text` bytes**, **1,248 source mappings /1,249 strict units /267 object providers**. One new unit/provider compiled; no previous exact inputs touched or full-graph cold replay. Enclosing 5,993B draw parent remains NONEXACT.

## Entire original 2,769B Mode6 color/fog renderer Boss now whole-native strict exact

- [CORE/RECON-844 — complete original 2,769B/683-i386 Animation Mode6 five-case renderer with full 2,792B native COFF switch extent, strict exact](evidence/ANIMATION_DRAW_MODE6_2769_STRICT_EXACT.md) — genuine original 28 E8 and 78 PE HIGHLOW in body plus 3B native NOP/five original after-RET case pointer HIGHLOW. Natural pinned MSVC C++ restores exact `0x64` stack, native-mode default/cases, real fog-first/NaN-aware COMISS, shared packed color/fade lifetime and original `SHR/AND` bit20; original x86 lower-bound `COMISS/JB` now exact. Source compiler self-reported local labels physically match the independent original table base and three case-head offsets. **2,348/2,348 nonrelocation bytes, 111/111 relocation roles, 2,792/2,792 zero-difference canonical strict bytes**. One whole original game-authored 2,769B function credited; live **601 exact game functions /203,872 `.text` bytes**, **1,247 source mappings /1,248 strict units /266 canonical objects**. Only the one changed source/one cold object replayed, no full graph. Enclosing 5,993B Animation Draw Boss still NONEXACT. Historical CORE/RECON-843 row below records the earlier nonexact compiler candidate, not current exactness.

## One maintained complete original 2,769B Mode6 renderer source (still NONEXACT)

- [CORE/RECON-843 — original whole 2,769B/683 i386 renderer Mode6 five-case source and 28-E8/78-HIGHLOW graph](evidence/ANIMATION_DRAW_MODE6_2769_FIVE_CASE_SOURCE_FRONTIER.md) — one maintainable complete C++ mode6 function now natural MSVC **2,769B executable +3B NOP +five source-generated 32-bit switch table pointers at original physical offsets** (2,792B COFF). All 28 original native E8 target identities/multiplicities in original order (first six physical sites exact), **78/78 original PE HIGHLOW body target-role multiplicities** (15/78 exact physical sites), same 2/2/1 case-target aliasing; original 0x64 frame/683 i386 vs candidate 0x70/682, substantial opcode and stack debt. Corrected fog processing to direct live quad channels, native color mode branches, owner tint/viewport access, entire exact 1,378B setup and exact 3,159B quad submission callees. **NONEXACT, zero newly credited game bytes or strict units; +1 source-present mapping to 1,247**. A single isolated pinned MSVC source probe and immutable original PE role verifier; no affected exact providers and no full cold replay.

## Whole 1,378B Mode6 screen-projection Boss now strict native exact

- [CORE/RECON-842 — full original 1,378B/335-x86 Mode6 screen projection and four projected XY renderer corners, strict exact](evidence/ANIMATION_DRAW_MODE6_SETUP_1378_STRICT_EXACT.md) — real original 17 E8/21 PE HIGHLOW physically attested, original `0xAC` frame, two original D3DXVec3Project imports, 73B Vector3 magnitude and four 86B XY calls now all complete, original 2-axis/3-mode/4-corner float array read from actual original image, native 4×4 identity matrix and authentic quad Z writes. Changed guessed adjusted viewport to actual +0xE0 viewport; removed extra Vector3 local; preserved real single float life reused for original X offset; array row decay and success calculation scope naturally regenerate original NOP. One pinned source/compiler object, **1,378/1,378 whole strict native canonical zero differences, 17 REL32+21 DIR32 independently mapped**. Existing three exact include-closure providers replayed separately, main 2,769B Mode6 caller remains nonexact. Live **600 authored game exact /201,103B**, **1,246 mappings /1,247 strict units /265 providers**; no unfiltered cold replay.

## Two complete native Mode6 projection/math leaves, 159 original bytes strict exact

- [CORE/RECON-841 — original 73B Vector3 length plus 86B projected XY rotation/translation, both whole strict exact](evidence/ANIMATION_PROJECTION_MATH_73_86_STRICT_EXACT.md) — genuine original Mode6 setup `0x00440340` calls first at +0x210 and second four times at +0x3AB/+0x436/+0x4BE/+0x548; both independently original PE disassembled. Native 73B/22 SSE→sqrt math with one real `REL32` to 0x00446B30; native 86B/23 i386 XY transform `x*cos-y*sin+tx`, `x*sin+y*cos+ty`, seven real arguments, `RET 0x1C`, no original/COFF data relocations. Typed `Vector2*` output fixes a wrong 103B array-index compilation, naturally yields complete 86/86B. Full **73/73+86/86 zero-difference canonical**, two new units/one provider; previously strict 753B and 1,996B include-closure children separately replayed and remain exact. Live **599 game-authored exact functions /199,725 native bytes**, **1,245 source mappings /1,246 strict units /264 objects**. Mode6 preparation/2,769B renderer parents remain NONEXACT; no unfiltered cold replay.

## Whole 1,996B Animation mode7 matrix/corner preparation Boss now strict native exact

- [CORE/RECON-840 — full original 1,996B /459-i386 mode7 setup matrix, recursive rotation and bounds, strict exact](evidence/ANIMATION_DRAW_MODE7_SETUP_1996_STRICT_EXACT.md) — independent original PE 11 true E8 roles and **26 actual PE HIGHLOW site/target pairs**, natural 64B temporary/matrix construction, original D3DX XYZ rotations/multiplies, Animation recursive rotation, parent and window coordinates, four Vector3 bound corners and actual renderer matrix publication; native `0xCC` frame and `EAX=0/ret 4`. The pinned C++ matched 1,996/1,996 native bytes with all 37 relocations. Original return type corrected from provisional void to `int`, and the previously accepted 753B caller was freshly replayed 753/753. One newly credited game function /1,996 native bytes. Live totals **597 authored exact /199,566B**, **1,243 source mappings /1,244 strict units /263 pinned objects**; no unfiltered cold replay.

## Whole 1,996B Animation mode7 renderer setup / matrix and corners Boss, strict native exact

- [CORE/RECON-840 — entire original 1,996B/459 x86 Animation matrix/setup Boss now native strict exact](evidence/ANIMATION_DRAW_MODE7_SETUP_1996_STRICT_EXACT.md) — full original 11 true E8 and 26 original PE HIGHLOW physical site/target pairs independently verified, native `0xCC` frame and **3 real 64B `REP MOVSD` matrix copies**, genuine D3DX XYZ rotations/multiplications, parent/window translation, 4 real 12B corner constructors and native renderer matrix publication. A single natural C++ body compiled to **1,996B/459 x86**, **1,848/1,848 non-relocation bytes identical**, full **1,996/1,996B strict canonical zero-difference**; no target fields solved from comparisons. Original return `xor eax,eax; ret 4` corrects a previously provisional `void` ABI; only the already exact 753B mode7 caller was separately rebuilt after the COFF symbol changed, and remains **753/753 exact**. One game-authored original physical function /+1,996 `.text` bytes, live **597 authored exact game functions /199,566 native bytes**, **1,243 source mappings/1,244 strict units/263 pinned objects**. Larger 5,993B renderer draw dispatcher remains independently SOURCE-PRESENT/NONEXACT; no full cold replay.

## Whole 753B Animation mode7 projection/fog renderer Boss now strict native exact

- [CORE/RECON-839 — original whole 753B/178-i386 mode7 D3DX transform, fog color and quad submit, full strict exact](evidence/ANIMATION_DRAW_MODE7_753_STRICT_EXACT.md) — complete original native entire 753B code, `sub esp,0x6C`, **7/7 actual E8 calls and 29/29 actual original HIGHLOW sites with exact physical positions**, independently original-PE-verifiable. Natural shared renderer ABI C++ with four real native 16B constructed transforms, genuine D3DXVec3Transform import, new exact 25B depth helper, native byte-channel interpolation and original 3,159B whole quad-submit callee. Actual C++ compiler emitted **753B/178 x86, 609/609 non-relocation bytes and all 36 native relocation-site roles exact**; fresh **753/753 full canonical replay, one newly affected source/unit/object**. Main 5,993B Draw Boss still SOURCE-PRESENT/NONEXACT; exact child receives one new authored game credit /753 `.text` bytes, not its parent. Live **596 authored exact functions /197,570 native bytes**, **1,242 source mappings /1,243 strict units /262 pinned objects**. No full cold replay.

## Two complete original Animation renderer depth helpers strictly native exact (+95B game-authored)

- [CORE/RECON-838 — original 25B depth wrapper and 70B Vector3 squared-depth helper, both strict native exact](evidence/ANIMATION_DEPTH_MATH_25_70_STRICT_EXACT.md) — independently original PE verifies 25B/10 i386, actual two E8 targets `0x00445720` and `0x00446B30`, and complete 70B/22 i386 `x*x+y*y+z*z` with x87 float return, no physical HIGHLOW data. Real original mode6 (2,769B) and mode7 (753B) caller E8 positions independently checked. Natural C++ one source provider, two original physical match units, **25/25 +70/70B** strict canonical replay (two REL32, no artificial byte credit). Live **595 authored exact game functions /196,817 `.text` bytes**, **1,241 source mappings /1,242 strict units /261 providers**. Only new single provider cold-compiled; no full replay. Larger mode6/mode7 parents remain NONEXACT.

## Three tiny native Animation value getters: 51B game-authored exact origin promotion

- [CORE/RECON-836 — all three 17B/9-x86 Animation rotation/scale accessors originally at 0x00437930/0x004379A0/0x004379C0](evidence/ANIMATION_VALUE_GETTERS_51_AUTHORED_ORIGIN.md) — independent locked PE proves three distinct **whole original 17B** custom Animation getters with native ECX thiscall and real float-field x87 FLD at +0x40/+0x54/+0x50; all three are called by **12 genuine E8 original game sites** across exact 5,388B geometry Boss, exact 660B transform and current source-present 5,993B Draw Boss. The old origin=unknown was cautious but not permanent. Fresh pinned existing-source **6/6 targeted canonical replay, one cold MSVC provider**, validates all three **17/17** and their existing exact parents, no source/manifest/header changes. Only **3 newly authored game credit rows /+51 original .text bytes** are admitted; existing 1,240 strict units/260 providers and 1,239 source mappings do **not** change. Live **593 game-authored exact functions /196,722 native original bytes**. Generic Vector3 ctor origins remain pending rather than assumed.

## 5,993B Animation Draw Boss: original executable length, i386 count and 0x204 stack recovered (still NONEXACT)

- **Historical baseline, SUPERSEDED by [CORE/RECON-1112 improved mode35/45 native-site proof](evidence/ANIMATION_DRAW_BOSS_5993_MODE35_MODE45_SITE_CONVERGENCE.md).** [CORE/RECON-835 — complete original 5,993B/1,501-x86 renderer draw parent and naturally equal-sized C++ source](evidence/ANIMATION_DRAW_BOSS_5993_NATIVE_LENGTH_AND_STACK_FRONTIER.md) — pinned source is now **5,993B/1,501 genuine x86, `sub esp,0x204`**, with **original 3B alignment and same 80 49+31 direct switch-pointer field positions** (full **6,316B** compiler contribution). All **123** original E8 targets in actual original physical order, first **81** contiguous sites and **86/123** total original E8 site/target pairs identical; **32/32** original body PE HIGHLOW target multiplicities, **23/32 exact field/target locations**. Natural per-case **used** color/count/height-half/auxiliary-value evaluation sequences for modes35/36, 29/30, 46 correct compiler hoisting; rejected a private trial with an otherwise unconsumed x87 return-spill local rather than add a fake compiler-shaping statement. **NONEXACT**: only **3,819/5,376 nonrelocation bytes** equal, nine data-field locations and real x87/branch code differ. Prior CORE/RECON-834 6,085B/1,514 candidate is historical; **zero new original game exact credit and zero affected canonical units**, only one focused noncanonical MSVC compile.

## Original 5,993B Animation Draw Boss: exact 80-mode pointer structure and native backend ABI recovered (parent NONEXACT)

- [CORE/RECON-834 — original physical 49+31 direct-table and native renderer ABI source frontier](evidence/ANIMATION_DRAW_BOSS_5993_NATIVE_80_TABLE_ABI_FRONTIER.md) — real original PE has 49+31 PE HIGHLOW case pointers and all 123 original E8/43 target roles; maintainable one-method C++ now emits **49+31 genuine direct table pointers** with the original 17/29 alias partitions, **all 123 original E8 roles in original physical order** and **first 81 E8 exact instruction sites**, **32/32 original in-body HIGHLOW target roles with first 14 matching sites**. Corrected previously wrong free-fastcall ABI for original 2,769B mode6 (`ECX` renderer plus stack Animation*, RET 4) and two wrong seven-argument backend declarations (mode26/33 both native RET 0x20, real flags/color payloads); independent original PE validates **18 backend RET cleanup widths**. Candidate **6,085B/1,514 x86** +3B alignment and 80 direct pointers (**6,408B COFF**) remains **NONEXACT** versus full original **5,993B/1,501 x86**, frame/late-case lifetimes differ. Only one noncanonical source probe, **zero affected exact units or cold replay**. Historical CORE/RECON-800 5,141B compressed candidate is below and is not live; no original game exact credit added.

## Complete 20B round(float) native C++ library wrapper, strict exact; original Boss stays exact

- [CORE/RECON-833 — complete original `0x00445B80` 20B global C++ `round(float)` overload](evidence/ANIMATION_STD_ROUND_FLOAT_20_LIBRARY_EXACT.md) — original PE nine instructions with one E8 at +0xA to actual 123B CRT `_roundf` at `0x00550060`, and no PE HIGHLOW; source ownership corrected from provisional `th20::animation_snap_round` to the real ordinary `<cmath>` standard overload. Pinned `/fp:strict` (not `/fp:precise`) naturally emits the native **20/20B** symbol `?round@@YAMM@Z` and keeps the **3,180/3,180B quad parent** exact in a *single original C++ translation unit*. Two strict units/one refreshed canonical object, only affected-source replay, not whole cold replay. The wrapper is **library, excluded** from authored credit: current 1,239 source mappings, 1,240 strict units/260 objects, **590 game exact functions /196,671B**. The original parent evidence below remains valid; its source now uses the genuine standard overload.

## Whole original 3,159B renderer quad-submit Boss strictly native exact

- [CORE/RECON-832 — complete original 3,159B /763 x86 renderer submission Boss exact, including NOP and original five-pointer switch](evidence/ANIMATION_QUAD_SUBMIT_3159_STRICT_EXACT.md) — independently native-verified original 41 E8 direct calls, 96 in-body HIGHLOW entries and five genuine after-RET PE case pointers; the natural pinned-MSVC C++ compiles to the **same 3,159B/763 x86 plus 1B native NOP and 20B five-way table**, with independently mapped 142 genuine COFF relocation targets and **3,180/3,180 zero-difference strict canonical bytes**. Original RGBA local lifetime and separate x87 spill fix the real 0x54 stack; U base indices 0/2, V base indices 0/1 and V output ordering 0/2/1/3 overturn an earlier wrong hypothesis. One new original authored whole game function /3,159 native .text bytes; live **590 exact game functions /196,671 native bytes**, 1,239 canonical units/260 providers. Only the one affected source/new canonical unit was compiled/replayed, not the full graph. Historical CORE/RECON-831/829 rows below remain dated experimental states, **not current**.

## 3,159B quad-submit Boss: all 41 original E8 instruction sites, still NONEXACT

- [CORE/RECON-831 — original-length 3,159B/763-x86 quad submit with full physical 41-E8 site convergence](evidence/ANIMATION_QUAD_SUBMIT_3159_NATIVE_CONVERGENCE_NONEXACT.md) — source/independent PE now agree on the **entire original code length and instruction count**, **41/41 actual E8 instruction offsets and target roles**, **96/96 in-body HIGHLOW target multiplicities and 89/96 identical original relocation sites**, all 16 viewport COMISS branch roles, and the original NOP/five pointer jump table at identical positions. The original `vectors_378[1]` UV source and unordered clipping behavior are corrected; native source remains **NONEXACT** due to true stack, UV and opcode bytes. Zero exact replay units affected; no changed canonical providers and no extra game credit. Previous CORE/RECON-829 3,212B/810-x86 candidate below is historical, not the live source.

## 3,159B renderer quad-submit Boss: complete 41 E8 /96 HIGHLOW source-role graph, still NONEXACT

- [CORE/RECON-829 — original 3,159B/763-x86 quad submit and complete 41/96 original PE source-role histogram](evidence/ANIMATION_QUAD_RENDER_3159_41_E8_96_HIGHLOW_TYPED_SOURCE_FRONTIER.md) — independent original PE and pinned modern C++ COFF now agree on **41 E8 physical targets including one real compiler cookie**, all **96 in-body HIGHLOW target-class occurrences** (23/22/16/6/6 native quad x/y/color/U/V, 16 viewport, four half constants, device/cookie/switch), and five after-body code-pointer roles. The revised complete candidate is **3,212B/810 i386 +20B generated table**, vs actual **3,159B/763 x86**; **NONEXACT**, no new game credit. It repairs old global-alias, channel-field, gradient-store and viewport-cache codegen hypotheses and touches zero canonical exact units.

## Whole 1,163B/343-x86 original D3D9 quad blend-state Boss strictly native exact

- [CORE/RECON-813 — complete 1,163B D3D9 four-mode texture-stage state machine, whole full-original code and switch table exact](evidence/ANIMATION_QUAD_BLEND_STAGE_1163_STRICT_EXACT.md) — original 25 direct E8 (24 native `Graphics::get_device()`, one exact 192B flush) and 24 genuine indirect device SetTextureStageState virtual calls; 29 genuine original PE HIGHLOW (24 process Graphics, one switch pointer, four real native case entries). Recovering actual mode-0 plus default shared C++ switch and direct first-byte renderer owner lvalue yields **1,163/1,163 executable code +1B alignment/16B four-way original table =1,180/1,180 strict bytes** under one new pinned MSVC source/object with 54 exact real relocation fields. **No old exact inputs touched; no full cold replay.** Live **588 original exact game functions /190,787B, 1,237 strict units/258 providers**. The separate 3,159B quad submission parent is still SOURCE-PRESENT/NONEXACT.

## Original game 60B texture lookup strict, plus genuine 34B checked array and 16B error STL strict (library-excluded)

- [CORE/RECON-809/810 — whole original 60B game texture lookup, 34B genuine `std::array<AnimationFile*,42>::at`, and 16B native `_Xran` range-error](evidence/ANIMATION_TEXTURE_LOOKUP_60_STL_ARRAY_34_16_EXACT.md) — independently original PE-verified full **21+14+7 i386** and original E8 chain `0x00445A1E→0x0043EB10→0x00428C80→0x00540EF5`, true packed texture ID index and 24B record, 42-file bounds, error original PE HIGHLOW diagnostic string. Initial Ghidra recorded only 13B for `_Xran`; actual physical `ret` at `0x00428C8F` establishes whole **16B**. Pinned **3/3 full strict** in **one new canonical source/object**; only **60B** is newly original authored game code, 34+16B STL excluded. Zero old exact compiler inputs, no full cold replay. Live **587 whole game functions/189,624B**, 1,236 source mappings and strict units/257 providers; 3,159B parent still NONEXACT.

## Whole 3,159B renderer quad Boss source revision: 40/40 game E8 roles verified, parent NONEXACT

- [CORE/RECON-808 — complete maintained 3,159B AnimationQuadSubmit C++ candidate and 40/40 original game E8 roles](evidence/ANIMATION_QUAD_RENDER_3159_40_GAME_E8_SOURCE_CLOSURE.md) — the *then-current* C++ experiment and original native roles attested each real original **24/24 saturation, 4/4 divide-255, 4/4 numeric snap, 2/2 flush, 1/1 352B append** and all ten distinct genuine game E8 targets. Historical compiler-probe executable was **3,796B/973 x86**, plus after-RET **20B of five generated jump pointers =3,816B COFF**; the [new maintained verifier](../scripts/verify-animation-quad-submit-source-roles.py) checks the subsequent CORE/RECON-829 **3,212B** candidate instead; immutable original **3,159B/763** and genuine 96 HIGHLOW differ; original 41st E8 is security cookie, not a game method or fabricated source call. The 352B and 26B children pass **2/2 native strict**, but the whole 3159B Boss remains SOURCE-PRESENT/NONEXACT. Changed-only, no full replay. Live **586 game exact/189,564B**, **1,233** native units/256 providers.

## Entire original 352-byte/98-x86 quad batch append and 26B texture-state wrapper strictly exact

- [CORE/RECON-806/807 — full original 352B six-vertex renderer batch append plus full 26B native texture-state wrapper](evidence/ANIMATION_QUAD_BATCH_APPEND_352_AND_TEXTURE_PREPARE_26_EXACT.md) — original 3,159B quad submit parent E8 links both. Genuine `SpriteTexturedVertex[0xFFFFB]` native array-index capacity expression is essential to recovering original `imul` x86 code (not an inline pointer arithmetic constant), and all **six 7-dword REP MOVSD** store two original triangles in 28B vertex records, advancing native stream 168B/queued-count+1. Full **352/352B/98 x86 no relocations** and **26/26B/12 x86 with original E8 `0x00445BAE→0x00445BC0`**; same shared native ABI owner, no duplicate mapping. Only two new strict source/objects replayed **2/2**, original 3,159B parent remains typed NONEXACT; live **586 physical exact game functions/189,564B**, **1,233 source-present /1,233 strict units /256 providers**. No all-graph cold replay.

## Entire original 3,159B Animation quad submit Boss typed C++ source-present, still NONEXACT

- [CORE/RECON-802 — complete native typed C++ submission/clip/texture/color/UV pipeline for original 3,159B renderer](evidence/ANIMATION_QUAD_RENDER_3159_TYPED_SOURCE_FRONTIER_AND_COLOR_80_EXACT.md) — now **source-present game Boss**, integrated with existing exact five caller quad modes and 80B whole strict exact custom color arithmetic. Original PE verifies **41 native E8 /11 destination types**, **96 real HIGHLOW /10 targets**, and the actual **five-pointer color-mode dispatch after a single NOP**; original graphics viewport at `0x005C5840` is existing `Graphics::current_viewport` at +0xB00 (typed view bounds +0x11C/+0x124). Pinned full C++ compiles in one private probe to **2,085 actual executable bytes/558 x86 +23B after-return table/alignment =2,108B COFF**, still **NONEXACT vs original 3,159B/763 i386**; neither source exact credit nor all-backend linkage is claimed. New source does not touch old strict inputs, no full cold replay. Live **1,231 source mappings**, 584 original game methods/189,186 exact bytes, 1,231 strict units/254 objects.

## Original 3,159B renderer quad submit Boss audit plus 80B native exact color arithmetic

- [CORE/RECON-801 — complete original 3,159B/763 i386 quad-renderer original call/data audit plus two exact color methods](evidence/ANIMATION_RENDER_3159_COLOR_MATH_80_EXACT.md) — independent locked-PE census **41/41 real E8** over 11 actual targets and **96/96 original PE HIGHLOW** over ten physical targets. Original byte-channel `>>7`/saturate (`0x0043F520`, 24 original parent calls) and `/255` (`0x0043F4F0`, four calls) are now **45/45B +35/35B whole native strict** from one new object. The parent 3,159B is still SOURCE-ABSENT/NONEXACT; no all-graph replay, old exact inputs untouched. Live 584 exact game functions /189,186B, 1,231 strict units from 254 providers.

## Entire 5,993B Animation draw Boss source-present typed C++ with exact 123-call role census (NONEXACT)

- [CORE/RECON-800 — complete 49-mode main/28-mode nested typed `AnimationPoolOwner::draw(Animation*)` parent source](evidence/ANIMATION_DRAW_BOSS_5993_TYPED_49_MODE_PARENT_FRONTIER.md) — original whole 5,993B/1,501 real x86, 123 original direct E8/43 physical targets, 49+31 original PE jump pointers and 32 native in-body relocations independently attested. New natural C++ uses real Animation/Graphics/WindowState and 49 mode cases, reaches all 29 original render callee heads, and **all 123/123 original E8 target identities *and multiplicities* match the actual 123 compiled COFF REL32 call refs**. **NONEXACT** compiler machine code: **5,141 executable bytes/1,358 actual i386** plus 247B generated switch/data tables, originally 5,993B/1,501, and compressed 17-pointer+49-byte index differs from original direct 49-pointer switch. Added one source-present original game method, **zero exact parent byte credit**. One existing 5/5 strict quad source object replayed after extracting only a local renderer ABI declaration header, no all-graph replay. Live **1,228 source-present, 582 exact game methods/189,106B, 1,229 strict units/253 providers**.

## Original whole 48B mode 4 +142B mode 5 Animation draw methods strict exact

- [CORE/RECON-796 — full native 48B/20 x86 mode-4 integer guard and 142B/34 x86 mode-5 quad-perspective-W postdraw reset](evidence/ANIMATION_DRAW_MODE4_48_MODE5_142_STRICT_EXACT.md) — original 5,993B draw Boss cases 4/5 and actual separate E8 to original guard/setup/render targets. Mode 5's **eight real PE HIGHLOW** include four true 1.0f literals and four actual vertex member fields at effective original `0x005AEF1C`, with **COFF addend +0xC** to physical symbol base `0x005AEF10`, independently reconciled after an initial replay failure. All **five** existing/new 97/97/97/48/142B whole native methods **5/5** strict after only **one** affected source/object cold rebuild, no full replay or public header changes. Live **582 game-authored /189,106B**, 1,229 units/253 providers; 5,993B parent remains NONEXACT.

## Three full native 97B renderer quad-mode wrappers exact from the 5,993B Draw Boss

- [CORE/RECON-793 — three full 97B/32-i386 original Animation quad modes](evidence/ANIMATION_DRAW_QUAD_THREE_97B_STRICT_EXACT.md) — complete game-owned mode 0 (`0x0043F550`), mode 1/3 (`0x0043F630`), mode 2 (`0x0043F5C0`) each compiled original **97/97B**, distinct true setup E8 (`0x0043EB40`/`0x0043EF20`), shared submit E8 (`0x0043F6A0`), **four PE HIGHLOW** each to the actual original 4x28B `SpriteTexturedVertex` global at `0x005AEF10`. All 18 original fields independently PE verified, three full native methods **3/3 strict** from **one new canonical object**, zero old sources/headers changed and no full replay. Live **580 whole physical game methods /188,916B**, 1,227 strict units/253 providers. 5,993B parent still NONEXACT.

## Complete 49-mode original Animation draw Boss path-specific x86/actual E8 routing

- [CORE/RECON-792 — all 49 original main/nested mode entry paths and their real E8 callsite/callee mapping](evidence/ANIMATION_DRAW_BOSS_49_MODE_ORIGINAL_E8_CFG.md) — machine-readable [49-row mode call matrix](../config/animation-draw-boss-mode-e8.csv), independently regenerated/tested through original 5,993-byte x86 CFG, original 49+31 real PE HIGHLOW tables, true branches and E8 displacement targets. **47 selected render/action routes through 43 distinct original physical E8 call instructions to 29 native callee heads**; modes 10/23 take no such E8; modes 9/12/13/14 and 24/25 intentionally share physical callsites. Second table is reached by **28** modes, not every index in its 31-element range. Original 5,993B parent is still SOURCE-ABSENT/NONEXACT; no new exact bytes. **Compiler input changed: zero; no cold replay**. Live strict game total remains 577/188,625B in 1,224 units/252 providers.

## Original 192B/55-instruction Animation draw queue flush whole strict exact

- [CORE/RECON-790 — entire original 192B AnimationPoolOwner::flush_draws native strict exact](evidence/ANIMATION_DRAW_QUEUE_FLUSH_192_STRICT_EXACT_RECONSTRUCTION.md) — actual D3D9 SetFVF(0x144), DrawPrimitiveUP triangle-list count*2/stream/stride28, real native owner+0x06000E70 and +0x07C00E74/78 queue reset. Four independent original PE HIGHLOW/E8 field targets proven; natural source writes two actual D3D9 arguments inside the method call to match original function pointer and argument evaluation order. Pinned MSVC x86 **192/192 whole code bytes, 55/55 x86, four relocations strict** from **one new source/object, zero old provider replay**, no whole cold replay. Supersedes CORE/RECON-789 23-byte NONEXACT gap. Live **577 game exact /188,625B**, 1,224 canonical units and 252 providers. The original 5,993B Animation Draw Boss remains NONEXACT.

## Whole original 192B Animation queued-draw flush semantic C++ source and native operand frontier (NONEXACT)

- [CORE/RECON-789 — complete original 192B/55 x86 `AnimationPoolOwner::flush_draws` batch submission code](evidence/ANIMATION_DRAW_QUEUE_FLUSH_192_NATIVE_SOURCE_FRONTIER.md) — independently immutable original native four relocations (2 true PE HIGHLOW to `Graphics 0x005C4D40`, 2 original E8 to device getter `0x00412730`); real device D3D9 SetFVF(0x144), DrawPrimitiveUP triangle-list double primitive count/stride28, genuine owner+0x6000E70 and +0x7C00E74/+0x7C00E78 queue reset/counter. New maintained natural typed C++ compiles to complete original **192B /55 instruction kinds**, but **23 nonrelocation byte differences** remain in native D3D9 function-pointer/parameter evaluation order; **NONEXACT, zero original strict byte credit**. Only new noncanonical source mapped; no old strict inputs, no cold replay. Original 5,993B draw parent also NONEXACT. Source-present **1,222**; exact remains **576/188,433B /1,223 units/251 providers**.

## Original three full 92B Graphics D3D9 state cache transitions strict exact (276B)

- [CORE/RECON-785 — entire original 92B+92B+92B Graphics render-state cache transitions from the 5,993B Animation draw Boss](evidence/GRAPHICS_DRAW_RENDERSTATES_276_STRICT_EXACT_RECONSTRUCTION.md) — true game Graphics cache +0xDB8/+0xDBC, original D3D9 SetRenderState vtbl+0xE4 for Fog 0x1C and depth-write 0x0E; each original exact function includes real E8 to 0x004455C0 draw-queue flush and actual PE HIGHLOW global 0x005C0028. Native C++ uses natural explicit `else { return 0; }` to recover original 2B short jump without NOPs or compiler shims; all **3/3 whole 92/92B** strict exact under one new pinned MSVC object; original PE validator independently confirms entire 5,993B/123 E8/49+31 switch parent (still NONEXACT). **ZERO old compiler inputs changed**, no all-graph replay. Live **576 game functions /188,433B**, **1,223 canonical units**, 251 source providers.

## Original 5,993B Animation Draw Boss, two real jump tables and four exact native game children

- [CORE/RECON-782 — entire original 5,993B/1,501 x86 AnimationPoolOwner::draw Boss, original 49+31 nested switch pointers and 159B exact accessor children](evidence/ANIMATION_DRAW_BOSS_5993_NATIVE_DISPATCH_AND_EXACT_ACCESSORS.md) — independent original entire 123 E8/43 unique destination census; **49+31 authentic PE HIGHLOW case pointers** (17+29 distinct internal code heads), 32 genuine in-body PE HIGHLOW, original 3B after-body alignment, exact callback/visibility/mode guards. Native source return types correct Ghidra's false float inference for the actual 20B packed-color getters. Four newly separate original game children — complete **20B +20B packed-color, 26B flag and 93B recursive parent scale** — are 4/4 whole strict exact with their true original two E8/HIGHLOW fields; exactly **one** new compiler object and **zero** old exact providers affected. The giant 5,993B parent remains SOURCE-ABSENT, NONEXACT. Live **573 exact physical game methods /188,157B**, **1,220** strict units from 250 providers, no all-graph cold replay.

## Original 43B SprtID lambda predicate exact and corrected by-value ID capture

- [CORE/RECON-777 — original full 43B SprtID live-link predicate and immutable by-value capture proof](evidence/ANIMATION_POOL_SPRT_LAMBDA_VALUE_CAPTURE_43_EXACT_RECONSTRUCTION.md) — native 26B lambda constructor copies four ID bytes, two different RTTI callable vtables contain genuine PE HIGHLOW to the SAME original `_Do_call`, forwarding to the single original 43B lambda predicate at 0x00449600. Two original E8 to actual link node and previously exact 47B SprtID reference equality; both modern lambda bodies compile 43/43 but credit ONE original physical game function only. Only the one source/object containing already whole exact 456B resolver/159B walker/154B wrapper was recompiled; **4/4 full strict zero-difference**. Live exact **569 methods /187,998B**, **1,216** strict units, 249 providers, no full cold replay.

## Original 159B +154B native Animation link predicate and list wrapper complete strict exact

- [CORE/RECON-774 — original full 159B intrusive-link predicate walker and 154B list entry with native EH and 40B std::function value ABI](evidence/ANIMATION_LINK_FIND_159_154_EXACT_RECONSTRUCTION.md) — original original-PE **nine E8 + four true HIGHLOW** independently anchored; 159/159B/47 x86 and 154/154B/46 x86 strict zero differences. One existing 456B Animation pool resolver source/object changed, fully replayed together with two new strict units **3/3**, no shared header, no full replay. Game authored **568 methods /187,955B**, source present **1,213**, canonical **1,215** units in unchanged 249 providers. The 12,140B Bullet parent remains NONEXACT.

## Original whole 47-byte SprtID reference equality closes the live pool-lookup predicate

- [CORE/RECON-773 — complete original 47B/16-instruction `SprtID::operator==(const SprtID&)` reference equality at 0x00449400](evidence/SPRTID_REFERENCE_EQUALITY_47_EXACT_RECONSTRUCTION.md) — independently original E8 at `0x00449620` from the linked original 43B `getSprt(SprtID)` predicate helper; distinct physical native method from already accepted `SprtID` inequality 47B and other handle immediate equality 45B. Natural C++ compiles 47/47 exact with no relocations, after only **two pre-edit `SprtID.hpp` include providers /two old units** and new member replayed **3/3** full strict in **two** serial cold objects. Live exact **566 functions /187,642 bytes**, **1,213** strict units; no full cold replay.

## Whole-native exact 456-byte Animation handle resolver after genuine SprtID ABI recovery

- [CORE/RECON-772 — entire original 456B/141 x86 AnimationPoolOwner::resolve_handle / SprtCtrlInf::getSprt source strict exact](evidence/ANIMATION_POOL_RESOLVER_456_STRICT_EXACT_RECONSTRUCTION.md) — real original 20/20 E8 relocation sites independently verified, typed 4-byte `SprtID` member operations at the original stack argument, true two `std::function` live-list searches and 0x600-stride pooled record paths. Natural maintained C++ under unchanged exact caller ABI emits complete **456/456B /141/141 i386**, all 20 original-target-anchored relocations, **zero differences**. One new canonical object/receipt and unit, **zero old compiler inputs changed**; the separate [47/47B SprtID reference inequality](evidence/SPRTID_47_NATIVE_EXACT_AND_RESOLVER_ABI_FRONTIER.md) remains independently strict. Live accepted status **565 /187,595B /1,212 units**, with the 12,140B Bullet command parent still NONEXACT.

## Original 47-byte SprtID comparison and full 456-byte compiler frontier

- [CORE/RECON-768 — strict-original 47/47-byte `SprtID::operator!=(const SprtID&)` and genuine typed source compiler frontier for the 456-byte `getSprt` boss](evidence/SPRTID_47_NATIVE_EXACT_AND_RESOLVER_ABI_FRONTIER.md) — independent original native 0x0044CE8B caller, locked RTTI and 47/47 MSVC function, zero relocations. A private source-only SprtID/owner hypothesis produces the **entire** original 456B/141-instruction parent with 20/20 original-PE independent E8/COFF positions and zero nonrelocated byte differences, but its provisional alias/ABI identities are **not accepted exact**. Public native `uint32_t` signature restored to preserve four previously exact callers after their +6B compiler regressions were captured, and the actually touched 3 providers /9 units replayed 9/9 original strict exact. Only one new canonical 47B unit cold compiled; no unfiltered cold replay. Live totals: **564 original game functions /187,139B**; complete original 456B parent and 12,140B Bullet parent remain NONEXACT.

## Entire 456-byte original Animation pool handle resolver semantic source, still NONEXACT

- [CORE/RECON-757 — original `SprtCtrlInf::getSprt(SprtID)` RTTI, 20/20 original native E8, normal/0xFFFF-special handle path and whole maintained 456-byte game function source frontier](evidence/ANIMATION_POOL_RESOLVER_456_TYPED_NATIVE_FRONTIER.md) — original 141 x86 instructions, real +0x710 0x600-stride pooled slots, +0x5F8 active, +0x4C0 ID and 0x48-stride two-list std::function lookup. New natural C++ compiles to 364B/111 x86, remains **NONEXACT**, no native byte credit. Original PE verifier independently checks all 20 E8 and original RTTI. Zero affected old strict native units, no cold replay. Historical CORE/RECON-757 was source-present 1,209 and authored exact 563 /187,092 bytes; the CORE/RECON-768 current totals are below.

## Complete 282B original Animation retirement subtree and five newly closed Bullet helpers

- [CORE/RECON-753 — 282B complete recursive Animation subtree retirement, 43B handle wrapper and 37B AnimationHandle retire](evidence/ANIMATION_RETIRE_SUBTREE_362_EXACT_RECONSTRUCTION.md) — real 16 original PE-attested recursive relocs plus four upstream E8/HIGHLOW; three new whole native methods, **362/362 original bytes**. Changed header's exactly 15 old provider/31 strict unit include-closure plus 1 new object/3 units cold-replayed **34/34**, with two independently PE-proven MSVC-private `$SG` label shifts; no full cold replay. Alongside [CORE/RECON-752 four complete Animation flag/interrupt children (85B)](evidence/BULLET_COMMAND_ANIMATION_HELPERS_EXACT_RECONSTRUCTION.md), entire 12,140B Bullet command original E8 mapping increases **203 to 208 /210** (the remaining two are compiler runtime only). The 12,140B parent is **NONEXACT**. Current game authored coverage **563 /187,092 bytes**, not a byte count for the parent.

## Original nine game-owned PBG, Fog, Geometry, Player-shot, Session and Graphics methods, 1,686 new exact bytes

- [CORE/ORIGIN-726 — nine complete original native game methods 55B/38B/246B Player shot query, 248B CP932 PBG filename, 229B Vector3 normalization, two 226B Fog arithmetic, 214B Session and 204B Graphics flags](evidence/GAME_FOG_GEOMETRY_PLAYER_PBG_SESSION_1686_ORIGIN.md) — independently immutable original whole-code PE **31 E8 and ten PE HIGHLOW**, actual 1,074B whole exact Fog interpolator /313+324B geometry /346B PBG File open /941B Graphics /16B Session compiler static initializer as real caller witnesses. Eight affected-only cold source objects fully protected **121/121** previously exact canonical units, including two stale receipts properly rebuilt; original 16B compiler initialization wrapper is NOT credited as authored. Original game-authored coverage advances **546 complete functions /186,351 nonoverlapping original bytes**, no full cold replay.

## Original 555B Player movement actual shared 128.0f data owner restored

- [CORE/RECON-724 — complete original 555B Player movement native shared `native_128` denominator addresses at 0x0056CD98](evidence/PLAYER_MOVEMENT_555_SHARED_NATIVE_128_RELOCATION.md) — actual immutable native world X/Y DIVSS at `+0x1DA/+0x205` and nine independently already exact Player original COFF units corroborate **one real shared game float 128.0f**. Two old private `__real@43000000` source literals replaced in maintained full `src/PlayerMovement.cpp` with genuine `native_128`. Fresh complete MSVC 561B/136 x86 still NONEXACT due to the single extra SSE `movss` spill, but **561/561 compiled code bytes and 27/27 original COFF field locations unchanged**, only two symbol identities corrected. Affected old strict units ZERO; no global cold replay or exact byte credit.

## Recovered original Player signed 9×2 data table and all main-frame absolute data roles

- [CORE/RECON-729 — genuine original 72B signed Player direction table and complete whole Player 37/37 PE HIGHLOW source identities](evidence/PLAYER_DIRECTION_TABLE_72_EXACT_RDATA_AND_37_ROLES.md) — previously only an extern declaration was present; now src/PlayerDirectionTable.cpp actually defines the original external 9×2 signed array at original PE .rdata 0x00572C48, with pinned MSVC **72/72 exact original game data bytes** and the same genuine C++ symbol as two complete Player main relocations. Remaining original 35 data roles independently backed by 34 separately strict-canonical global target identities and one exact 7-byte private effect string literal. Entire 3,111B Player main is still NONEXACT; no new game-authored code bytes or global cold replay.

## Original 3,111B Player main semantic operands and seven register-length differences

- [CORE/RECON-721 — whole original Player main 3,111B vs maintained 3,114B, all 164 ordinary literal values and 67 game field displacements independently verified](evidence/PLAYER_MAIN_3111_SEMANTIC_OPERANDS_AND_REGISTER_FRONTIER.md) — genuine complete method native 783/783 mnemonic heads, independent original PE vs real COFF **164/164 nonrelocated nonbranch immediate values** and **67/67 positive nonstack member displacements** identical, all original E8/COFF REL32 67/67 and PE HIGHLOW/COFF DIR32 37/37 by count. Precisely seven original vs compiled ADD register encodings account for net +3B physical length difference, with many other register/stack/relocation differences still unresolved. Four full-parent MSVC /fp and /sdl profiles yielded identical nonexact result. Original entire Player parent and separate 555B movement remain **NONEXACT**; no C++ source, canonical unit or accepted byte credit changed.

## Seven complete original game Animation, ECL, Player and Item native methods, 1,283 new strict exact bytes

- [CORE/ORIGIN-719 — seven whole original game methods across Animation child traversal, recursive lookup, layer, ECL async spawn, Item spawn-many, PlayerFeedback and ScriptStack locals](evidence/GAME_PLAYER_ANIMATION_ECL_SEVEN_ORIGINAL_1283_EXACT_ORIGIN.md) — immutable native entire functions **243+241+217+182+147+133+120 = 1,283 disjoint original bytes** with independent original **30 E8 and 13 PE HIGHLOW** fields. Each has one or more authentic previously whole-byte-exact game-parent E8 callers (including five recursive Animation parents, 967B Enemy animation, 878B RenderMesh, 11,110B ECL Runtime, 419B Bullet cancellation, 794B Player constructor and ten ECL parameter leaves); a wrongly assumed Animation-layer caller in original ECL tick was physically **refuted and corrected**. Full affected-only **7 source MSVC cold rebuilds /66/66 previous canonical strict units**, no new source, giant parent credit or full cold replay. **537 game-authored whole-function exact /184,665 original bytes**.

## Entire native 41,967B Enemy opcode Boss: independently authenticated Laser command branches

- [CORE/RECON-716 — original 704-byte compressed opcode index and 174 PE HIGHLOW pointers, bounded native 702/703/711/713 Laser case CFG](evidence/ENEMY_41967_NATIVE_LASER_OPCODE_CASE_GRAPH.md) — original whole **41,967B/8,896 native x86** uses integer opcode-base 300, 704 actual index bytes and 174 independently attested original PE HIGHLOW case heads. Opcodes 702/703/711/713 select original indexes 154/155/163/165 and each real case reaches the corresponding **LaserType0/1/2/3 constructor and destructor E8**. Four full original case CFGs independently verified with zero unresolved jumps; older Laser opcode naming crosschecked rather than assumed. Entire giant parent remains **NONEXACT**, exact Laser children already separately credited and not added again.

## Large native Line and Curve Laser command interpreters

- [Native Laser slot-08 command dispatchers](evidence/LASER_SLOT08_NATIVE_DISPATCH_AUDIT.md) — complete target-attested Line/Curve ranges, both 34-opcode compressed dispatch tables, exact case-head maps, real PMR-vector offsets, command/mask fields and the important Line-versus-Curve gate/copy differences. See the Line exact reconstruction for the accepted Line parent; the Curve parent remains open.

## Four complete original Laser parameter-class lifetimes and controller accessors game-owned exact

- [CORE/ORIGIN-715 — ten complete LaserType0/1/2/3 parameter constructors/destructors and LaserController context/lookup bodies, 936 disjoint original strict bytes](evidence/LASER_PARAMETERS_936_ORIGINAL_GAME_EXACT_ORIGIN.md) — all twelve src/LaserParameters.cpp canonical original methods **12/12 strict with ONE affected-only cold MSVC object**, but 179B LaserController ctor and 263B reset were already game-credited. Genuine original PE **17 E8/3 HIGHLOW** within the ten newly reviewed whole methods, plus actual 12,140B Bullet command and 41,967B Enemy ECL opcode Boss E8 constructor/destructor references for all four Laser parameter classes and exact 1,738B Dialogue constructor lookup reference. Exactly **ten original physical game methods /936 newly credited bytes**, now **530 authored exact originals /183,382 disjoint bytes**; both giant parents remain NONEXACT, no full cold replay.

## Exact 469B PMR BulletCommand C++17 STL copy and capacity helpers, original 470B parent frontier

- [CORE/EXACT-738 — full original 200B vector geometric reserve, 196B SEH-aware uninitialized-copy and 73B pointer memmove, 469B total STL exact](evidence/BULLET_COMMAND_PMR_CXX17_469_LIBRARY_EXACT.md) — pinned C++17 natural std::pmr::vector<BulletCommand> source gives **200/200, 196/196 and 73/73 original whole native strict** under one coherent native source provider; original 196B includes **2 physical PE HIGHLOW EH/security-cookie fields and 8 real E8**. Previously accepted 33B/41B/121B/20B template methods retain **4/4 exact** under C++17; one source-scoped cold replay **7/7 exact**. Original **470B _Assign_counted_range remains NONEXACT** (C++17 458B/170 vs native470B/174); original additional 12B includes actual **std::is_constant_evaluated** 7B E8 at 0x0047A99F. Do not mix divergent C++17/C++20 same-symbol COMDAT bodies.

## Bullet command-vector copy and shared metadata cleanup

- [The historical 121/20-byte record](evidence/BULLET_COMMAND_PMR_VECTOR_121_20_LIBRARY_EXACT.md) retains the genuine 121-byte PMR vector copy and early source trials. The 20-byte cleanup wrapper is now correctly owned by shared_ptr destruction, with its full native decrement chain proved in [Bullet controller lifetime](evidence/BULLET_CONTROLLER_LIFETIME_EXACT.md). The former vector `_Tidy` role is retired without duplicate physical credit.

## Original Bullet shared_ptr<EtamaArgInf> move construction and pointer-base move, 100 native STL exact bytes

- [CORE/EXACT-749 — full native 46B shared_ptr<EtamaArgInf> move constructor and 54B pointer-base move helper](evidence/BULLET_SHARED_PTR_LEGACY_CTOR_100_LIBRARY_EXACT.md) — original physical 12,140B Bullet dispatcher at E8 0x0047F935 and already exact 63B move-assignment at 0x0047C549 independently call the true 46B native constructor; it calls the whole 54B helper at 0x0047B83F. Real pinned MSVC natural template instantiation emits **46/46B and 54/54B**, with three actual original constructor E8 to 33B/8B folded-compatible existing physical aliases and this genuine 54B helper. Only the existing ShotSharedPtrMoveLegacy.cpp native source owner changed; bounded cold replay **3/3 strict**, old 63B exact intact. Ghidra inventory guessed _EXCEPTION_RECORD_const_ type incorrectly; native EtamaArgInf C++ symbol is now proven. Both new original full bodies are **STL/library, exclude from authored game byte count**; strict unit total **1,203**, mapped **1,201**, game original **556/186,645**, no global cold replay.

## Entire 12,140B original Bullet direct-call closure: 203 canonical original roles, seven real native gaps

- [CORE/RECON-750 — original 12,140B/2,490 i386 Bullet Boss full 210-E8 source closure and 53 independently original PE switch pointers](evidence/BULLET_12140_E8_203_7_SOURCE_CLOSURE.md) — re-reads immutable original every physical direct E8: **203/210 sites bind current source-present strict canonical heads**, seven unsourced whole native heads remain. These are five true game Animation helpers (37B resource/link, three 21B Animation+0x499 writes for 0/1/2, 22B Animation::interrupt(2) wrapper), and two compiler runtime functions (14B security-check and31B __allshl). Verifies all native seven whole method sizes and original E8 destinations, and **34+8+11 real PE switch entries /53 HIGHLOW plus 38 body HIGHLOW**. Tracked independent native PE verifier does no compilation or full cold replay; neither original giant parent nor five candidate game methods are miscredited. Strict total **1,203**, game authored **556/186,645**, original Bullet parent NONEXACT.

## Seven original Bullet Vector3/Float interpolation tangent and timer functions, 199 whole exact game bytes

- [CORE/EXACT-746 — seven full original native Bullet interpolation members, 199B across 38/38/24/24/25/25/25 exact whole functions](evidence/BULLET_199_INTERPOLATION_TANGENT_TIMER_EXACT.md) — genuine original **12,140B Bullet command Boss** directly E8-calls all seven from its authentic +0x420 VectorInterpolation /+0x474 FloatInterpolation members. New natural generic set_tangent_start, set_tangent_end and reset_timer on the real class; original set_mode already genuine. Two 25B Timer resets use true native 0x00423520 E8; all other new setter bodies have zero relocation. Changing the actual shared Interpolation.hpp required **114/114 affected original MSVC object cold builds, 542/542 old whole strict functions preserved** (including previously exact 11,110B ECL interpreter, 3,735B Bullet emitter, Player constructors). **25 compiler-private MSVC string labels** renumbered across 15 objects, each validated at the immutable original PE HIGHLOW field/absolute target and exact CXX NUL-string bytes before updating the manifest. Interpolation.cpp final 50/50 strict, **seven new authored game functions /199 disjoint original bytes**. Enclosing original Bullet and Player giant parents remain NONEXACT, never any full/unfiltered cold replay.

## Three real original Bullet Vector3 interpolation methods, 95 disjoint strict game bytes and folded alias correction

- [CORE/EXACT-730 — original Bullet+0x420 Interpolation<Vector3> start/end/duration, 35B/38B/22B complete strictly exact physical methods](evidence/BULLET_VECTOR3_INTERPOLATION_95_EXACT_FOLDED_ALIAS.md) — native entire **12,140B Bullet command Boss** has real E8 at 0x00480386 / 0x004803C5 / 0x0048042F to genuine Vector3 interpolation start/end/duration. Existing C++ template naturally emits **35/35, 38/38, 22/22 original identical entire methods**. Original start head 0x004393F0 already bound as exact 35B Motion::set_position, and real C++ typed set_start yields the same 35B; **NO duplicate canonical source unit or native authored byte credit**. Only the two missing **38B+22B** new strict units added in existing Interpolation.cpp (43/43 original units, one cold object), with previous exact Motion 13/13 and Bullet Command 8 1/1 scoped callers preserved. **Three game-owned physical methods, 95 distinct original bytes**; original 12,140B giant parent still source-absent NONEXACT. Authored totals **549 /186,446**, unit total **1,189**, no full replay.

## Original 12,140B Bullet three-switch full native case CFG, correcting incomplete single-table inference

- [CORE/RECON-713 — all THREE original Bullet command switch tables 34+8+11, 53 PE HIGHLOW, bounded full native original case reachability](evidence/BULLET_12140_THREE_SWITCH_NATIVE_CFG_RECONSTRUCTION.md) — original 12,140B /2,490 x86 Boss has authentic primary 34-case opcode table and two **previously omitted 8-way command-4 and 11-way command-9 sub-tables**, all 53 original PE HIGHLOW fields verified from immutable relocation directory, all 53 native destinations real instruction heads. Actual PE CFG with both nested tables resolves **2,387 original native instructions and 204/210 direct E8 into real cases**, remaining six E8 in common command setup/SEH exit, no unresolved nested indirect jump. Locked Ghidra 12.1.3 whole decompiler incorrectly displayed integer case labels as float denormals; native original uses integer switch guards. Prior [CORE/RECON-710 primary-only 34-case report](evidence/BULLET_12140_ORIGINAL_34_CASE_DISPATCHER_FRONTIER.md) is historically correct for first table but incomplete overall. Whole Bullet parent still lacks maintained complete C++ body and remains **NONEXACT**, with zero new authored original bytes and no full cold replay.

## Opcode-dependent 44-byte Bullet command operand layout

- [Native 44-byte BulletCommand operand overlay](evidence/BULLET_COMMAND_OPCODE_OPERAND_OVERLAY.md) — all eight original 32-bit payload words now have float/signed-integer/raw-word views at the same offsets; opcode/flags/script remain +0x20/+0x24/+0x28. A fresh pinned-MSVC x86 probe of the complete 3,832-byte Bullet emitter COFF contribution is identical to the accepted canonical object, including all 129 relocations. This prepares the 12,140-byte Bullet interpreter without crediting any of its still-missing body.

## Complete original 12,140-byte Bullet command Boss native switch and game-owner evidence

- [CORE/RECON-710 — genuine original 12,140B Bullet::run_extended_commands 34-way switch table and 210 original E8 calls](evidence/BULLET_12140_ORIGINAL_34_CASE_DISPATCHER_FRONTIER.md) — complete original **2,490 i386 instruction heads**, 210 real original E8, **38 actual body PE HIGHLOW plus 34 genuine post-body table HIGHLOW**, 34 original case indices /32 distinct native entries (5, 14, 28 share the default tail). Exact **3,735B Bullet emitter and 1,846B Bullet physics** have two genuine original physical E8 calls to this method and identical typed C++ symbol; **188/210 original E8 occurrences** target already configured canonical whole-function heads. The real class/game owner is confirmed independently; **the full maintained C++ definition still does not exist**, so original 12,140B remains source-absent NONEXACT and receives **zero** exact byte credit. No global cold replay.

## Bullet emission large whole-boss strict original exact acceptance

- [CORE/EXACT-645 — original complete 3,735B BulletController::emit 100% strict exact plus 3,832B whole compiler contribution](evidence/BULLET_EMITTER_3735_3832_STRICT_EXACT_RECONSTRUCTION.md) — **935/935 native instructions; 60/60 independently attested original E8 physical callees; 69/69 independently anchored original HIGHLOW including all 24 switch-table targets and the true old EH handler; 3,316/3,316 nonrelocated bytes and final 3,832/3,832 whole native strict equality.** Discovered and corrected historic **4.0f vs wrongly assumed 2.0f velocity multiplier** from original 0x0056C8E0 data. Exactly one new whole game owner cold built/replayed **1/1**, no full cold replay; game-authored strict exact **499 functions / 179,444 bytes**, unrelated large parents still open.

## Workflow and storage

## Collision geometry — native provenance and exactness

- [CORE/EXACT-503 complete 19-function geometry origin admission, 13,360 native authored bytes](evidence/GEOMETRY_ORIGIN_13360_EXACT_RECONSTRUCTION.md) — two fresh pinned MSVC `/fp:strict` objects, **19/19 whole 3,530-instruction functions strict exact**; 160 independent native E8 and 181 original PE HIGHLOW fields, verified original constants and rectangle-edge table, real DamageRegion/Bullet/Player caller graph; prior origin-pending records superseded, no new compiler units or full cold replay.

## Native Animation pool allocation / real recycled-slot identity

- [CORE/EXACT-525 — full 298B original AnimationPoolOwner allocation and reuse boss strictly exact](evidence/ANIMATION_POOL_ALLOCATE_298_EXACT_RECONSTRUCTION.md) — original `0x0044C9B0`, full 78 native instruction heads, independent 14 E8 / 2 original PE HIGHLOW fields, actual 0x06000718 free-list, PooledAnimation +0x5FC index and Animation +0x4C4 (not +0x4C0 handle). Original folded 17B front/16B node_value/55B detach/61B initialize typed code verified without duplicate authored bytes. One new cold canonical unit, 14-source pre-edit header closure **30/30 strict preserved**, no full replay or Bullet emitter parent exactness claim.

## Direct Animation VM script-loader and Renderer forwarding exact ABI

- [CORE/EXACT-520 — entire original 338B AnimationFile script loader and 21B Renderer→Animation VM forward wrapper strict exact](evidence/ANIMATION_DIRECT_SCRIPT_359_EXACT_RECONSTRUCTION.md) — fixes Bullet emitter original script call target; 338/338 and 21/21 exact native, original five-plus-one E8 and three PE HIGHLOW fields independently verified. Actual high-two-bit `AnimationFlags` clear/low-two-bit mode transition, atomic implicit bool, real +0xB8 renderer counter and integer-return VM forwarding. 61-source public-header cold closure **266/266 old units strict replay**; 12 independently PE-attested MSVC-private string label shifts, no full cold replay or parent VM exactness.

## Animation gameplay — original PE and authored-origin audit

- [CORE/EXACT-507: 17 whole Animation gameplay methods, 5,527 native bytes](evidence/ANIMATION_FRAME_5527_EXACT_ORIGIN_AUDIT.md) — 1,106B reset, 931B motion, 944B interpolation and 835B float VM operand; independent original 93 E8 and 140 HIGHLOW fields, 50/50 strict units in three cold MSVC objects. The 39,470B VM parent is still nonexact.

## Four complete original Enemy/ECL game lifecycle methods newly accepted authored exact

- [CORE/ORIGIN-706 — whole 155B EnemyController create, 222B Enemy initialize, 168B EnemyState script progression and 217B EclManager tick original game-owned strict exact](evidence/ENEMY_ECL_LIFECYCLE_762_ORIGINAL_GAME_EXACT_ORIGIN.md) — independently read all four original PE whole instruction bodies, **29 real original E8 /4 physical original PE HIGHLOW** and 10 original parent/callee links, including the NONEXACT 12,140B dispatcher to Enemy creation, exact 1,371B Enemy defeat to Manager, and EclManager twice invoking the separately exact original **11,110B ECL Runtime interpreter**. All four original canonical strict receipts and independent 1,675B Enemy movement source were checked; 762 disjoint native game bytes now accepted as **four complete authored methods, 508 exact /180,373 original bytes**. Only two stale existing ECL receipts were refreshed by unit-specific builds, with no new source/manifest or global cold replay.

## Complete game-owned ECL argument and tagged ScriptStack originals, 2,073 additional strict bytes

- [CORE/ORIGIN-708 — twelve whole original native ECL argument/destination and game ScriptStack pop/peek methods, 2,073 disjoint game bytes](evidence/ECL_ARGUMENT_TAGGED_STACK_2073_ORIGINAL_GAME_EXACT_ORIGIN.md) — original whole 11,110B EclRuntime::tick contains **185 native physical E8 calls** into the typed ECL argument and stack protocol (including three previously credited siblings); 923B whole exact EclRuntime::call_into has **12 more**, plus two genuine Enemy supplied-value callers. Independently redecoded **31 original E8 and nine actual PE HIGHLOW** fields within the newly reviewed complete original methods. Source-scoped cold replay passed **12/12 EclArguments and 3/3 ScriptStack**, with unchanged prior 287B/261B/265B methods not counted again. **520 complete game-owned originals / 182,446 original native exact bytes**; neither 11,110B ECL tick nor 923B invocation is double credited and 41,967B Enemy dispatcher remains NONEXACT.

## ECL, Bullet, Animation and whole game-owner original exact provenance

- [CORE/ORIGIN-555 — 21 complete ECL/Bullet/Animation/Item/Player/Archive original game-owned roots, 6,836B strict native exact](evidence/ECL_BULLET_ANIMATION_6836_EXACT_ORIGIN_AUDIT.md) — full 1,829 original x86 instructions, **187 genuine E8 and 62 PE HIGHLOW fields**, 40 real attached native compiler-alignment bytes compared but not credited; 122/122 strict original units in fourteen freshly cold-built real source providers, 13 high/8 medium original caller confidence statuses. The real whole-exact 11,110B ECL runtime and original 41,967B nonexact Enemy dispatcher call into these children; the giant parent is not claimed exact.

## New full original Player x87 scalar getter with preserved canonical header closure

- [CORE/EXACT-684 — source-reconstructed original 20B Player clock-scale getter](evidence/PLAYER_CLOCK_SCALE_GETTER_20_EXACT_RECONSTRUCTION.md) — original whole 20B/9 x86 member returns `fld [this+0x223C]`, no E8/PE HIGHLOW, independently corroborated by existing exact 29B setter writing the same Player field and **two true original E8 callers** from separate 734B and 4,673B native game parent functions (still nonexact). Natural typed C++ method is **20/20 strict exact** under pinned MSVC, no compiler shaping; preedit Player.hpp include closure **26 previously exact objects/73 units**, low-priority changed-only cold rebuild and real **74/74 strict exact**, including full 3,832B Bullet emitter contribution; one proven 22-byte original PE private `$SG` symbol relabel without target change. New complete original function and 20B game-authored credit: **503 / 179,538**, 1,184 source mappings, 1,186 strict units, unchanged 244 canonical providers; no global cold replay.

## AnimationHandle original default constructor with 54 game-owned call sites

- [CORE/ORIGIN-679 — whole 23B AnimationHandle zero constructor confirmed game-authored native exact](evidence/ANIMATION_HANDLE_23_ORIGINAL_GAME_CONSTRUCTOR_EXACT_ORIGIN.md) — independently scanned all original whole canonical native bodies and found **54 genuine E8 calls** to 0x00425CC0 across 22 strictly exact original functions, including seven original game-owned Player, Animation, Bullet, EnemyState, Graphics, Front and Dialogue constructors; unique 23B/10-instruction source function has actual this-word-zero state and no native relocations, existing unit 23/23 strict exact. **One nonoverlapping original 23B game function admitted**, 502 complete / 179,518 exact authored bytes. Unchanged native source and receipts; rechecked only related original canonical game owners, zero cold compile and no global replay.

## Original full AnimationFile two-parameter binding wrapper, game-owned exact

- [CORE/ORIGIN-677 — complete 32B AnimationFile simple bind wrapper confirmed authored strict exact](evidence/ANIMATION_BIND_SCRIPT_32_ORIGINAL_GAME_EXACT_ORIGIN.md) — immutable original 32B/15-instruction wrapper at 0x00438380 directly invokes independently game-owned strict 194B parent binder at 0x004382B0. Entire original strict 1,576B Item::spawn calls it twice (original E8 at 0x004C4236/0x004C4278), and exact 381B Item::activate calls it four times (0x004C44FF/0x004C4522/0x004C4545/0x004C4568); strict 32/32 owner and all three existing game-owned caller/binder units independently checked. Previously source-present canonical native function now independently reviewed game-authored, **one disjoint original 32B function added**: 501 exact / 179,495 bytes. No source/compiler object changes, no full cold replay.

## Native Player 3,111B main-frame script indices and option lifetime correction

- [CORE/RECON-704 — original script indices 1..4, cached two-group option iterator owners and direct 8B history copy](evidence/PLAYER_MAIN_NATIVE_SCRIPT_INDICES_AND_OPTION_LOOPS_3111.md) — immutable original PE four direction script-offset loads +4/+8/+12/+16 from Player+0x22A0 disprove the prior wrong C++ [0..3] source (real gameplay bug); original 10/12 option groups each call begin and end once before iteration. Updated whole maintained C++ now emits **3,114B / 783 instructions, all 783/783 original mnemonic heads in exact order**, with 67/67 original E8 roles rechecked and 67 REL32/37 DIR32 by count only. Original whole 3,111B remains NONEXACT; zero strict parent credit or full cold replay.

## Original Player 3,111B main-frame X/Y motion accumulator sequencing

- [CORE/RECON-699 — whole original Player main X-then-Y signed accumulator source](evidence/PLAYER_MAIN_3111_NATIVE_XY_ACCUMULATION_ORDER.md) — actual immutable Player +0x849..+0x8B1 PE stores X integer addition **before** loading Y residual; both are updated before independently scaled floats. Maintained natural C++ uses native 32-bit wrapping and now emits **3,077B/777 x86 versus original 3,111B/783**, ordered mnemonic alignment **766/783** vs previous 764/783, all 67 original physical E8 roles retained and 37 absolute fields by count only. **NONEXACT**, no parent bytes or cold global replay.

## Complete native 73B Animation allocation factory strict exact with all prior Animation users preserved

- [CORE/EXACT-696 — full original 73B Animation diagnostic allocator game-owned factory, unique class-tag /sdl native ABI](evidence/ANIMATION_FACTORY_73_CLASS_TAG_STRICT_EXACT_RECONSTRUCTION.md) — actual maintained `src/AnimationFactory.cpp` and **seven coherent public `class Animation` declarations** generate 73B/22 original x86 and 3/3 independently anchored E8 (new, 31B auto-clear helper, exact 498B constructor). Natural `/sdl`/`class` C++ source and non-SDL 298B pool `extern template` guarantee a single 73B factory body; full original 298B parent and 3,735B Bullet emitter remain strict exact. **117/117 real rebuilt native providers, 492/492 existing exact whole original units preserved** in twelve affected-only replay batches (not full cold replay); 233 typed/private-symbol-only relocation updates verified without changing original native targets or fields. One additional whole game-owned original 73B function exact, **504 functions / 179,611 disjoint original bytes**; no compiler-helper double credit.

## Original 73B Animation allocation factory compiler class-tag frontier

- [CORE/RECON-685 — complete native 73B factory recovered in private MSVC class-tag + SDL variant](evidence/ANIMATION_FACTORY_73_CLASS_TAG_SDL_NATIVE_FRONTIER.md) — actual original 73B/22 x86 has three original E8 physical call targets (operator new, 31B auto-clear helper, 498B strict Animation constructor). Authentic pinned MSVC `/sdl` and `class Animation` tag emit **73B/22 x86**, **61/61 nonrelocated original bytes**, and all 3 original physical call field positions; the 31B auto-helper independently matches **27/27 nonrelocated original bytes**. Current `struct Animation` under identical flags emits 60B. The real class/struct source tag affects C++ mangling; 62 previously accepted providers/284 strict units are its potential scoped migration closure, so no shared header was modified and no 73B exact or linked-game credit is claimed.

## Original full PlayerFeedback member getter, independently game-owned strict exact

- [CORE/ORIGIN-676 — complete original 19-byte Player::feedback_value native leaf admitted as authored](evidence/PLAYER_FEEDBACK_ACCESS_19_ORIGINAL_GAME_EXACT_ORIGIN.md) — actual original 19B/9-instruction no-relocation body returns Player+0x2244. Original exact 1371B Enemy::defeat uses it via three genuine native E8 calls; independent exact 794B Player constructor constructs the same +0x2244 PlayerFeedback object. Unmodified pinned existing `player_feedback_access` strict 19/19, two actual original caller/producer strict units; adds **one nonoverlapping game-owned 19B whole function**, 500 / 179,463 authored exact bytes; source/header and previous canonical receipts unchanged, zero cold replay.

## Player main-frame original 32-bit focus and 33-slot history lifetime

- [CORE/RECON-673 — genuine Player main two mask-eight DWORD results and dy-first history shift](evidence/PLAYER_MAIN_FOCUS_AND_HISTORY_NATIVE_LIFETIMES.md) — immutable native `+0x52F/+0x5AE` focus comparisons use 32-bit `[ebp-0x48]/[ebp-0x50]` and second byte `[ebp-0x11]`, with **two actual** replay mask calls; original motion guard tests **dy then dx**, and its source-index `size()` return is used directly. Maintained full C++ **3,093B/779 instructions vs original 3,111B/783**, ordered mnemonic alignment **764/783**, all 67 real native E8 role identities preserved. Entire parent remains **NONEXACT**, no full cold replay, no new exact credit.

## Original 9×2 Player direction indexing inside the complete main-frame boss

- [CORE/RECON-669 — true original signed 9×2 Player direction table indexing](evidence/PLAYER_MAIN_FRAME_NATIVE_9X2_DIRECTION_TABLE.md) — independently verified original 72B table at 0x00572C48 and native explicit `4*0`/`4<<0` scalar second subscripts, rather than older inferred IntPoint member loads. Real complete Player frame now emits **3,126B/788 x86 with 763/783 original mnemonic heads aligned** (versus previous 3,110B/784 and 759/783), all 67 original callee roles checked in order. Native 3,111B parent remains **NONEXACT**, only one noncanonical source rebuilt, zero original byte credit and no global replay.

## Entire original Player main-frame 67 native E8 callee roles

- [CORE/RECON-665 — all 67 original 3,111B Player main-frame callee roles independently reconciled](evidence/PLAYER_MAIN_FRAME_67_ORIGINAL_CALLEE_ROLES_FRONTIER.md) — independently compared full original PE physical helper methods against current genuine pinned MSVC C++ for two 17B Context enemy-controller getters, one 21B AnimationHandle assignment, and two 14B PlayerValues begin methods. Their original physical bodies match whole code 17/17, 21/21, and 14/14B; historical linker ICF settings remain unproven. Final sixth previously unknown E8 is typed call to the genuine original 555B Player movement source (separately NONEXACT). All **67/67 original E8 call roles supported**, no newly credited folded/parent bytes, zero native compiler-input changes and no full replay.

## Typed Player AnimationHandle equality with full affected original exact protection

- [CORE/RECON-663 — native 45B typed AnimationHandle equality and Player whole-main-frame callee ABI](evidence/PLAYER_ANIMATION_HANDLE_TYPED_EQUALITY_NATIVE_FRONTIER.md) — original strict-exact Player constructor constructs real AnimationHandle members at +0x60C/+0x610; real frame E8 at 0x004FA273 uses their 45B equality physical head 0x00449430. Natural AnimationHandle::operator==(uint32_t) emits **45/45 identical original bytes**, compatible with existing EffectAnimationHandle equality and no duplicate game-authored credit. Full 3,111B Player parent still NONEXACT but has **759/783** ordered native mnemonic heads, 61 known correct E8 callees, zero known wrong and six roles pending. Shared-header pre-edit include closure **116 canonical providers/486 original strict units** freshly cold-built, **486/486 strict replay exact** in eight only-affected batches. All 34 private MSVC $SG label changes independently re-audited from Git HEAD, current COFF and original PE byte-for-byte with original relocation anchors unchanged; no global cold replay.

## Player main-frame original input lifetimes and signed speed branches

- [CORE/RECON-655 — whole original 3,111B Player main-frame native input, Timer and signed-speed source recovery](evidence/PLAYER_MAIN_FRAME_3111_INPUT_AND_SIGNED_SPEED_NATIVE_FRONTIER.md) — four genuine native signed JL speed selections and eight one-use input checks, original positive Timer completion branch. Complete pinned C++ improves **3,254B/808 to 3,110B/784**, original ordered mnemonic kinds **733/783 to 758/783**, with 67 E8 and 37 HIGHLOW by count; parent still NONEXACT, one known wrong handle-call ABI, zero accepted old units affected and no global cold replay.

## Player whole-main-frame Timer postfix native ABI correction

- [CORE/RECON-557 — native 3,111B Player main E8 uses the original 22B Timer postfix, not the distinct 20B prefix](evidence/PLAYER_MAIN_TIMER_POSTFIX_3111_NATIVE_ABI.md) — repaired real maintained `timer_2070++`, true original native `0x004F9CBC -> 0x00423540` full-code dependency. Pinned complete C++ 3,254B/808 instructions, 733/783 original mnemonics aligned, candidate 67 E8/37 DIR32 equal only original reference counts; original 45B handle-equality source mismatch and complete parent still NONEXACT. No shared-header edit or whole cold replay.

## Player main-frame complete 3,111B original behavioral/ABI correction

- [CORE/RECON-550 — correct original two Context getter E8s, separate float sprite-scale arguments and local security-cookie profile in complete 3,111B Player parent](evidence/PLAYER_FRAME_3111_GAMEPLAY_ABI_CORRECTION.md) — entire real maintained method now 3,239B/805 instructions, **730/783 ordered original mnemonic heads** aligned (up from 672); candidate 67 E8 and 37 DIR32 count agree with independent original 67 E8 and 37 HIGHLOW, but field sites/code still NONEXACT. No header or existing canonical unit modified, no full cold replay.

## Player main-frame leaf provenance and folded C++ template ABI

- [CORE/EXACT-510 — four 120B exact game-owned Player frame dependencies, original whole E8/caller audit, 14B option-begin linker-fold identity](evidence/PLAYER_FRAME_LEAF_120_EXACT_RECONSTRUCTION.md) — original 45B handle equality, 17B Context effect getter, 38B EffectInfo file getter, 20B EnemyController count; fresh 20/20 strict units in two original owners. Physical 14B PlayerValues primary/secondary begin instantiations exactly match the original folded `0x0040BDA0`, zero duplicate original credit; 3,111B parent remains NONEXACT.

## Full Archive LZSS compressor original strict native code

- [CORE/EXACT-540 — exact original 1,036-byte whole LZSS compression boss](evidence/ARCHIVE_LZSS_COMPRESS_1036_EXACT_RECONSTRUCTION.md) — locked original 315 x86 instructions, independently original six E8 + six PE HIGHLOW fields and **988/988** other bytes, seven real native output running-sum read/add/store chains and original mask-first match predicate. Natural C++ `/Od` source newly emits strict **1,036/1,036 full native exact**, one fresh canonical source/object/1 strict unit; former 964B nonexact historical assumption superseded, no global cold replay.

## Game owner/graphics/player/codec entire original native exactness

- [CORE/ORIGIN-535 — ten full Graphics, Player, Bullet, Item, Input, Progress, Archive and PBG game-owner functions, 6,057 original bytes](evidence/GAME_OWNER_CONSTRUCTION_6057_EXACT_ORIGIN_AUDIT.md) — includes **941B Graphics**, **794B Player**, **712B PlayerRecord**, **706B LZSS decompression**, **612B ProgressMetadata** and **596B Item pool** complete strict original bodies. Immutable PE **106 original E8 / 17 PE HIGHLOW** fields and 1,479 original instruction heads independently audited; 6,067B complete compiler comparisons with only 6,057B authored body credit. Nine fresh existing canonical objects **119/119 strict units**, 4 high and 6 medium original authored confidence. Native 73B Animation factory still NONEXACT after bounded construct_at/SDL probes.

## Enemy and Motion whole native game-boss exact origin

- [CORE/ORIGIN-529 — ten original complete Enemy/EnemyState/Motion game bosses, 7,204 native body bytes](evidence/ENEMY_MOTION_7204_EXACT_ORIGIN_AUDIT.md) — includes 967B original Enemy animation opcode dispatcher, 844B Motion combination, 818B float variable destination, 809B Motion position and 780B Enemy spawn; all 1,930 native instruction heads, **247 native E8 + 128 PE HIGHLOW** fields independently verified across full **7,826B** original code/table extents, no double credit for 622 compiler table/CC bytes. Six fresh compiled objects **24/24 strict units exact**; 8 original game-user/high and 2 currently caller-unidentified/medium authored confidence. Giant 41,967B Enemy ECL parent is still NONEXACT.

## Interpolation big whole-function exact owners

- [CORE/EXACT-511 — ten whole game interpolation bosses/evaluators, 8,571 native bytes](evidence/INTERPOLATION_BOSSES_8571_EXACT_ORIGIN_AUDIT.md) — 1,489B IntegerTriple, 1,129B Vector3, 1,074B Fog, 1,022B Vector2 and other whole samplers/evaluators; independent original PE **117 E8 / 90 HIGHLOW**, 2,421 complete x86 instructions, 41/41 native strict units in one fresh MSVC object; original game ECL/Animation/Enemy/Bullet and Wonder Stone callers. Earlier origin-pending descriptions superseded, no double counting or full cold replay.

## Bullet emitter original odd-first parity native branch ordering

- [CORE/RECON-587 — two independently original-PE proven odd-first shooting parity branches in complete 3,735B Bullet emitter](evidence/BULLET_EMITTER_3735_PARITY_BRANCH_875_NATIVE_FRONTIER.md) — immutable x86 `+0x1AD je even` on signed shot count and `+0x48A je even` on signed rows, each with the odd branch in original fallthrough order. Four whole locked MSVC variants improve ordered original mnemonic alignment **831 → 875/935** without changing current 3,609B/914 instructions, original **60/60 in-order E8 physical callee identities remain correct**. Whole parent still NONEXACT; only one noncanonical source rebuilt, no full cold replay.

## Whole original Bullet emitter 3,735B exact canonical Boss

- [CORE/EXACT-645 — complete BulletController::emit game-owned original 3,735B source](evidence/BULLET_EMITTER_3735_3832_STRICT_EXACT_RECONSTRUCTION.md) — native pinned MSVC whole method **3,735/3,735B strict exact**, full **3,832/3,832B code+NOP+13/11-entry tables** after **129 independently anchored** original physical relocations (60 E8 + 69 HIGHLOW), 3,316/3,316 nonrelocated bytes. Critical original gameplay correction uses **4.0f** at +0xD7F, not previously inferred 2.0f, with independent other native consumers; original EH handler independently disambiguated from three lookalikes. **1/1 new source-scoped cold strict replay**, 0 previously strict affected owners, no full replay. Adds **one game-authored whole original function, 3,735 disjoint bytes** (499 / 179,444). Whole game link and 12,140B Bullet dispatcher remain unresolved.

## Bullet emitter complete original 3,832-byte native contribution

- [CORE/RECON-641 — whole 3,735B Bullet emitter method and two switch tables](evidence/BULLET_EMITTER_3735_COMPLETE_CODE_RELOCATION_FRONTIER.md) — real C++17 if-init preserves both unconditional Timer setter side effects, removes the original-absent internal MSVC NOP. Fresh **3,735B/935-instruction method**, original post-body NOP and full 13+11 jump tables yield **3,832B** entire contribution. Independent original PE .reloc and new COFF comparison yields **3,316/3,316 identical non-relocated bytes, all 129/129 original physical relocation field positions/types and 60/60 E8 callees**. **NONEXACT** pending independent anchors for 69 absolute targets and new whole native strict replay, no global cold replay.

## Bullet emitter whole original mnemonic sequence and natural mode-12 scalar evaluation

- [CORE/RECON-632 — all 935 original Bullet emitter x86 mnemonic heads now align in natural C++](evidence/BULLET_EMITTER_3735_935_NATIVE_MNEMONICS_FRONTIER.md) — genuine original mode-12 fstp → movss → ShotParameters mov is reproduced by nested sine/absolute source without invented volatile; whole 3,735B native parent vs compiled 3,736B/936 x86 has **935/935 original mnemonic order**, **60/60 physical E8 callees**, 69 absolute fields by count, but still one compiler NOP and wrong byte/relocation offsets. Entire parent NONEXACT; zero canonical units affected and no global replay.

## Bullet emitter original mode-11 heading operand recovery

- [CORE/RECON-630 — entire 3,735B emitter mode-11 native trig operands](evidence/BULLET_EMITTER_MODE11_HEADING_OPERANDS_788_FRONTIER.md) — original source argument loads both read the stored heading, not the angle temporary. Natural maintained C++ now reproduces the original mode-11 operand stack life, improves whole-method aligned operand matches **747 → 788** at unchanged 3,736B/936 x86 and 934/935 original mnemonic heads; all **60/60 true E8 callee targets** remain correct, full parent NONEXACT and no global cold replay.

## Bullet emitter whole native 3,735B x87 RNG/trigonometric return-local source audit

- [CORE/RECON-624 — six original x87 return-local/ShotParameters/SSE chains in entire 3,735B Bullet emitter](evidence/BULLET_EMITTER_3735_X87_RETURNS_934_FRONTIER.md) — restored native RNG sample locals in modes6/7/8, independent cosine/sine returns in mode11. Entire maintained pinned C++ **3,736B/936 instructions, 934/935 original mnemonic heads** aligned; immutable PE original has six genuine `fstp`→pointer→`movss` groups and C++ seven because mode12 remains different, so unsupported volatile source was rejected. All **60 original E8 physical callee targets** remain correct in native order, 69 original/code absolute field count, original parent still NONEXACT and no full cold replay.

## Bullet emitter 3,735B original row-mask and Player reference passing ABI

- [CORE/RECON-615 — original Bullet emitter 6-byte 16-bit `&0xFFFE` native row masks and direct Player position reference](evidence/BULLET_EMITTER_3735_NATIVE_ROW_MASK_AND_PLAYER_DIRECT_ABI.md) — independently immutable native original has two **6-byte `and r32,0x0000FFFE`** operations, unlike old C++ 3-byte `&~1` which preserved wrong high bits. Original native `Player::position_ref` pointer passes directly to distance helper; removes two spurious local-stack moves. Entire C++ **3,736B/936 x86** versus original **3,735B/935**; real original 60/60 callee targets correct in order, original/candidate 3,832B total compiler spans and 69 absolute fields equal by **count**, 11 original E8 field sites equal and 49 shifted +1 from remaining compiler NOP. Whole parent **NONEXACT**, no new exact game bytes or full cold replay.

## Bullet emitter whole original cancel-script map and metadata state reconstruction

- [CORE/RECON-605 — complete 3,735B Bullet emitter eight-entry original PE `.data` cancel table and native metadata/float radius state](evidence/BULLET_EMITTER_3735_CANCEL_TABLE_AND_METADATA_928_FRONTIER.md) — original `0x005AEFF8` exactly 32 native bytes `{6,10,14,18,22,26,30,36}` recovered to C++ writable `.data` 32/32; original emitter HIGHLOW `+0xAFD` now has real table source, native original **45 code+24 switch HIGHLOW** fields and CXX **69 DIR32** fields agree by count. Recovered original 0x158 style re-indexes, two signed16 Bullet+0x4C case6 palette type reads, true ShotMetadata+0x40/+0x44 state and Bullet+0x3C clear, x87 radius Y then X. Entire C++ **3,742B/938 instructions, 928/935 native mnemonics**, real **60/60 original PE E8 target identity** by ordinal; whole boss **NONEXACT**. Modified source has no original strict units; no full cold replay or extra exact game body credit.

## Bullet emitter complete 3,735B native IEEE float evaluation/order frontier

- [CORE/RECON-594 — complete 3,735B Bullet emitter six native pi×2 SSE and three cumulative angle/stack source reconstructions](evidence/BULLET_EMITTER_3735_ORIGINAL_FLOAT_ORDER_911_FRONTIER.md) — builds on existing [CORE/RECON-587 odd-first source](evidence/BULLET_EMITTER_3735_PARITY_BRANCH_875_NATIVE_FRONTIER.md), restores IEEE evaluation order in modes2/4/7, six original pi-then-two before column multiplies, real two speed locals and separate uint16 metadata re-reads. At that checkpoint the full source was **3,685B/930 instructions and 911/935 native mnemonics aligned**, retains independent **60/60** original PE physical E8 callee destinations in order; still NONEXACT with no added authored bytes, only one noncanonical source compiled and no global cold replay.

## Bullet emitter entire original physical E8 call graph fully aligned

- [CORE/RECON-583 — all 60 original PE Bullet emitter physical E8 callee destinations match full maintained C++ in original ordinal order](evidence/BULLET_EMITTER_60_ORIGINAL_E8_CALL_IDENTITY.md) — original 3,735B/935 x86 PE direct E8 table independently decoded, current 3,609B/914 C++ with 831/935 original mnemonic kinds, **60/60 native targets correct, 0 wrong/unmapped**. Restored legacy 8B std::move and 63B shared_ptr assignment real calls and original unified out-of-range/non-opcode error `Animation::interrupt(2)` branch. Original call-site offsets and entire 13+11 tables remain NONEXACT, no parent byte credit or full cold replay.

## Legacy STL shared ownership whole-native exact compiler support

- [CORE/STL-577 — full original 63B `std::shared_ptr<EtamaArgInf>` move assignment and physically folded 8B `std::move`, strict native exact](evidence/SHOT_SHARED_PTR_LEGACY_MOVE_63_EXACT_COMPILER_SUPPORT.md) — native 63B/23 whole instructions, four independently original PE E8 calls, 47/47 original nonreloc bytes, true `shared_ptr(std::move(other)).swap(*this)` anonymous-temp lifetime vs historical named-local incorrect hypothesis. Source isolated, `/GS- /sdl-` MSVC canonical **1/1 whole native strict**; **library-origin exclude**, no authored game byte credit and no claim of whole 3,735B emitter linkage/parent exactness.

## Bullet emitter whole-boss native game math, Context ownership and signed ECL opcode1

- [CORE/RECON-571 — complete 3,735B Bullet emitter native cross-Context/maths/signed opcode-1 correction](evidence/BULLET_EMITTER_3735_COMMAND_AND_MATH_GAMEPLAY_CORRECTION.md) — original PE independently proves E8 targets `0x00481F45` norm, `0x00481F66` arctangent, `0x00481FFA` absolute, `0x00482310` Context controller getter (folded 16B, zero duplicate credit), `0x00482681` **Vector3 subtract**, and **three original vector `operator[]`** E8s with two signed16 MOVSX reads. Full C++ now 3,628B/919 instructions, **828/935** original mnemonic heads aligned, **60/60 E8 by count only**. Entire parent remains NONEXACT; only its noncanonical source compiled, no public headers or unrelated strict units touched, no global cold replay.

## Bullet emitter four original calls and strict 18B style script getter

- [CORE/EXACT-563 — original full 18B Bullet type-to-script mapping plus four recovered real emitter E8 game calls](evidence/BULLET_EMITTER_REAL_CALLS_18_EXACT_RECONSTRUCTION.md) — whole native 18/18 original strict, real PE HIGHLOW field `0x004856CC -> 0x005C06A8`, real 3,735B emitter caller; restored Animation reset E8, script lookup E8 and two 24B typed color assignments physically folded with already exact PackedColor. Whole emitter now 3,561B/904 instructions and **809/935** mnemonic heads aligned, **57/60** actual native E8 calls; still NONEXACT. Frozen 32 old source providers/71 old strict units; 72/72 final original native strict after six independent compiler-private string proof reconciliations, no full cold replay or duplicate physical color credit.

## Complete native Bullet emitter source frontier

- [CORE/RECON-514 — entire 3,735B Bullet emitter now in maintained C++20, whole native nonexact](evidence/BULLET_EMITTER_3735_MAINTAINED_SOURCE_FRONTIER.md) — original immutable whole 935 instructions, 60 actual E8/43 unique callees, 13/11 real jump-table entries; real free/active, shot metadata ownership, style/cancel and Animation update phases; 3,516B/890-instruction candidate improves to 792/935 opcode alignment. Frozen 38-source shared-header closure rebuilt and **91/91 existing native strict units exact**; one independently verified private original-string symbol renaming, no whole cold replay or new exact bytes.

## Bullet command-11 whole strict native boss

- [CORE/EXACT-512 — complete original 1,404-byte Bullet command-11 game boss and genuine typed polar2 folded alias](evidence/BULLET_COMMAND11_1404_EXACT_RECONSTRUCTION.md) — full 357 x86 instructions, original native 33 E8/35 PE HIGHLOW field destinations, independent 384/448 local stack initialization re-evaluation, 1,404/1,404 full strict native bytes; real Vector2/Vector3 shared 89B original polar without duplicate credit; 12/12 strict units in two source objects, no full cold replay. Earlier CORE/RECON-302 NONEXACT description is historical and superseded.

## Input system and Player

- [CORE/RECON-508 — complete 3,111B Player main-frame source frontier](evidence/PLAYER_MAIN_FRAME_3111_TYPED_SOURCE_FRONTIER.md) — full typed C++ for native input/special movement, nine signed directions, animation/focus, 33-slot history and 22 PlayerOptions; 3,235B/807 candidate against 3,111B/783 original, still NONEXACT; 89/89 affected exact units in 33 source objects replayed with no global cold run.

- [CORE/EXACT-508 — signed InputInf+0x2E30 process-view index, not two InputButtonState pointers](evidence/INPUT_INF_VIEW_INDEX_ABI_CORRECTION.md) — three independent original E8 callers prove genuine signed selector into `process_input_views` at `0x005B889C`; correcting the C++ type and decorated symbol preserves the **same physical 26/26 exact byte unit**; one separately original-attested compiler-private `$SG` name reconciled without changing its original PE destination.

- [CORE/EXACT-501 — entire 3,490B InputDevice keyboard/DirectInput/XInput polling boss strict exact](evidence/INPUT_DEVICE_POLL_3490_EXACT_RECONSTRUCTION.md) — 747 original x86 instructions and 39 separately original-attested E8/HIGHLOW fields; fresh locked MSVC i386 complete 3,490/3,490 strict canonical bytes, one new game-authored exact function, **no full replay**. Supersedes prior nonexact polling-frontier descriptions.

- [Historical CORE/RECON-497 full 3,490B InputDevice polling C++ source frontier, since superseded by CORE/EXACT-501](evidence/INPUT_DEVICE_FRAME_3490_SOURCE_FRONTIER.md) — native keyboard, XInput and DirectInput semantics now have a real compiled typed whole-function implementation; candidate 3,720B/759 instructions against original 3,490B/747, **NONEXACT**, zero new original exact credit.

- [Different whole-exact 215B append-only diagnostic and 221B error log originals](evidence/DIAGNOSTIC_LOG_MESSAGE_215_EXACT_RECONSTRUCTION.md) — the 215B original does not set the error flag, unlike the preexisting 221B; six native DirectInput caller E8 target fields resolve to the genuine append-only function. 6/6 bounded exact units in 4 cold objects.

- [Whole original 726B DirectInput discovery, 218B pad attachment and 17B COM slot — strict exact](evidence/INPUT_INF_DIRECTINPUT_DISCOVERY_726_EXACT_RECONSTRUCTION.md) — 277+9 original x86 instructions, 45 immutable E8/HIGHLOW fields, actual Windows DirectInput COM/GUID/HWND lifecycle; 961 distinct game-owned original bytes, four folded aliases credited zero extra, 85/85 real header-dependent strict units in 19 low-priority cold objects. 3,490B polling parent stays NONEXACT.

- [Complete original 170B InputInf XInput device discovery — strict exact](evidence/INPUT_INF_XINPUT_DISCOVERY_170_EXACT_RECONSTRUCTION.md) — true 16B Windows XINPUT_STATE, 4 physical slots, real DLL import thunk at 0x005406C6, original 4 E8 +1 HIGHLOW, separate retained HRESULT; source-only 2/2 strict units in one cold owner. The separate 726B DirectInput discovery was later closed whole strict exact in CORE/EXACT-495.

- [Whole original 465B InputInf device initialization boss — strict native exact](evidence/INPUT_INF_INITIALIZE_DEVICES_465_EXACT_RECONSTRUCTION.md) — authentic signed input device count, true two-element Graphics configuration route array, 9 original E8 and 6 independent PE HIGHLOW; entire 465/465 native bytes; **61/61 strict units in 18 actual prior-header-receipt source objects**. Both 726B DirectInput and 170B XInput discovery are now separately strict exact; only the 3,490B input polling parent remains NONEXACT.

- [Entire exact 265B InputInf startup/binding initialization boss](evidence/INPUT_INF_START_265_EXACT_RECONSTRUCTION.md) — original 75 instructions, 2 E8/6 original PE HIGHLOW, real Graphics configuration record submember copying and four process input pointers, 11/11 strict units in 4 source-scoped cold objects. The invoked 465B device initializer was independently closed strict exact in CORE/EXACT-487.

- [Historical original 3,490B polling-frame audit and four exact 128B InputInf routing/bindings/pad native methods](evidence/INPUT_DEVICE_FRAME_3490_NATIVE_FRONTIER.md) — whole 747 original instructions, 21 E8/18 HIGHLOW, authentic keyboard/DirectInput/XInput phases; 49/27/26/26 whole exact callees, original input frame now 11/21 exact direct-call destinations, 10/10 native strict units in 3 actual cold objects. The 3,490B parent is NONEXACT.

- [Entire 466B native InputInf DirectInput shutdown boss and 50B interface release — exact](evidence/INPUT_INF_SHUTDOWN_466_EXACT_RECONSTRUCTION.md) — original 127+20 instructions, 9 E8/6 PE HIGHLOW, real recursive lock slot 15, 12 devices and four typed COM pad handles, all 466/466 and 50/50 original bytes; 6/6 receipt-dependent strict units in three source-scoped cold objects. 3,490B input processing remains NONEXACT.

- [Whole original 120B InputInf virtual destructor and separate 49B compiler deleting wrapper](evidence/INPUT_INF_DESTRUCTOR_120_EXACT_RECONSTRUCTION.md) — 125/125 original aligned destructor, 49/49 original compiler support, 12 independent E8/HIGHLOW fields, real callback removal/global clear; 4/4 actual InputInf.hpp receipt-dependent strict units in two cold objects. The 466B shutdown was separately closed whole exact in CORE/EXACT-476.

- [Whole native 261B InputInf manager constructor — strict exact, plus five original CC bytes](evidence/INPUT_INF_CONSTRUCTOR_261_EXACT_RECONSTRUCTION.md) — RTTI-attested real game input manager; C-array 12 genuine 0x3D4 InputDevices and four 0x30 InputBindings; correct noexcept/EH/vector constructor ABI, all 11 original PE E8/HIGHLOW fields, **261/261 function + 266/266 full aligned bytes**, and 2/2 truly affected strict units across 2 cold objects.

- [Whole original 340B InputButtonState and 102B InputDevice constructors — strict exact](evidence/INPUT_DEVICE_BUTTON_CTORS_442_EXACT_RECONSTRUCTION.md) — 81+28 entire native instructions, six independently original CRT memset calls plus genuine child-constructor/raw-input calls, 442 nonoverlapping exact bytes; 15/15 actual InputState.hpp affected strict units in 2 cold source objects. Their separate 261B InputInf owner ctor was later fully closed in CORE/EXACT-467.

- [RTTI-proven InputInf ownership of the same whole-exact 26B Player view lookup](evidence/INPUT_INF_RTTI_OWNER_LAYOUT_CORRECTION.md) — corrected original RTTI name, 261B constructor, true TaskInfo + 12 native 0x3D4 InputDevices + two pointers at +0x2E30 + four bindings at +0x2E38; migrated the existing 26/26 strict unit to its real owner with **zero additional native credit**, 13/13 actually affected units in two cold objects.

- [Two complete native AnimationHandle forwarders — 45B validity and 26B position](evidence/ANIMATION_HANDLE_PLAYER_FRAME_71_EXACT_RECONSTRUCTION.md) — actual resolve()/set_position call targets independently attested from original PE (two E8 fields), 71/71 whole original bytes, 27 instructions; 473/473 strict native units in 106 source objects from prior AnimationHandle.hpp compiler receipts. Player 3,111B parent stays NONEXACT.

- [Exact complete 237B Player mode-3 option suspension boss](evidence/PLAYER_OPTION_MODE3_SUSPEND_237_EXACT_RECONSTRUCTION.md) — all ten plus twelve option handles, eight original native E8 fields to independently exact 23B index/22B mode-3 interrupt, distinct from the existing 237B mode-2 clearer. Actual 72/72 header-dependent strict units in 25 cold objects.

- [Complete 3,111B Player main-frame original PE call-graph audit + 47B exact history/replay-input methods](evidence/PLAYER_MAIN_FRAME_3111_NATIVE_FRONTIER.md) — 783 original instructions, 67 E8/37 HIGHLOW native fields, independently corrected identity distinct from the existing 25B frame_changed member; exact 22B 33-history index and 25B replay mask, 17/17 scoped strict units in two cold objects. 3,111B parent remains NONEXACT.

- [16B exact Player history-array size + complete 555B Player movement nonexact source](evidence/PLAYER_HISTORY_AND_MOVEMENT_555_FRONTIER.md) — full original 16/16 capacity unit with three independent calls from 3,111B Player frame; natural whole 555B movement/clamp C++ currently emits 561B / 136 instructions (135/135 original mnemonic kinds ordered, one extra 6B SSE spill), explicitly **NONEXACT**. 70/70 scoped original units in 25 cold providers.

- [Three exact whole Player mode/secondary-option functions, 188 original bytes](evidence/PLAYER_MOVEMENT_MODE_188_EXACT_RECONSTRUCTION.md) — complete 23B getter, 75B bit-field assignment/Timer mode setter, 90B twelve-entry secondary option delay update; three original E8 fields and 84/84 actual affected strict units in 28 cold source objects. The 3,111B Player frame caller remains open.

- [Exact whole 1,081B Player option-frame gameplay boss and 70B fixed-to-Vector3 conversion](evidence/PLAYER_OPTION_FRAME_1081_EXACT_RECONSTRUCTION.md) — full 325+20 original i386 instructions, 42 independently original PE E8/HIGHLOW fields, real PlayerOption member-function callback pointers, chain-return IntPoint interpolation; 107/107 true header-affected strict units in 32 cold objects. The separate 3,111B Player frame boss remains open.

- [Five complete exact native IntPoint option-coordinate methods, 252B](evidence/INT_POINT_OPTION_MATH_252_EXACT_RECONSTRUCTION.md) — whole 49/45/48/45/65B originals, typed two-lane signed/wrapping math, unique 8-byte by-value operator+= return ABI, three independent original E8 calls to IntPoint constructor; 105/105 actually affected Rectangle.hpp strict units across 31 cold sources. The full 1,081B Player option-frame caller was subsequently closed whole strict exact; the separate 3,111B main frame remains NONEXACT.

- [Complete original 67B DamageHandle lookup — strict exact](evidence/DAMAGE_HANDLE_LOOKUP_67_EXACT_RECONSTRUCTION.md) — defined bit-cast from native 4-byte storage to by-value Identifier32, both original E8 targets independently grounded by exact 26B getter/264B finder, 24/24 whole instructions; 80/80 real affected strict units in 27 cold objects.

- [Complete exact 166B PlayerShot retirement + 55B free-list recycle + 41B heap predicate](evidence/PLAYER_SHOT_RETIRE_166_EXACT_RECONSTRUCTION.md) — actual Animation/DamageRegion/link/owner cleanup and native ownership semantics; 10 independently PE E8/HIGHLOW fields, 79/79 PlayerStorage.hpp affected native strict units across 26 cold providers. Its separate original 67B DamageHandle resolver is now exact in CORE/EXACT-407.

- [Strict exact complete 269B PlayerShotController reset boss plus 32B Timer wrapper](evidence/PLAYER_SHOT_CONTROLLER_RESET_269_EXACT_RECONSTRUCTION.md) — full active-shot iterator/retirement, three native Timer resets and 30-entry array fill; 82+13 original instructions, 17 independent original PE references and 76/76 actual header-dependent strict units across 26 cold sources. Its previously open 166B shot-retire callee was independently closed in CORE/EXACT-402.

- [Complete original 1,518B Player option animation rebuild — strict exact](evidence/PLAYER_OPTION_REBUILD_1518_EXACT_RECONSTRUCTION.md) — entire original 418-instruction boss, 57 independent E8 calls and 3 PE HIGHLOW fields, 1,518/1,518 strict native bytes; focused 1/1 cold unit. Earlier nonexact experiments superseded.

- [Exact 202B alternate EffectInfo spawn and 55B flag-4 AnimationFile wrapper](evidence/EFFECT_SPAWN_FLAG4_VARIANT_EXACT_RECONSTRUCTION.md) — two entire native function bodies, 94 instructions and all eight independently attested E8/PE HIGHLOW refs; 239/239 affected-only strict units in 52 cold objects.

- [Exact entire 227B EffectInfo animation spawn and corrected optional Animation pointer ABI](evidence/EFFECT_SPAWN_227_EXACT_RECONSTRUCTION.md) — real native 32B script table, hidden handle return, optional existing Animation*, recursive flag setter and callback; eight independently attested original references and 32/32 scoped strict units.

- [Exact complete 271B EffectInfo deferred-effects frame](evidence/EFFECT_REQUEST_FRAME_271_EXACT_RECONSTRUCTION.md) — whole 1024-slot handle loop and 1024-slot request timer/spawn loop, 90/90 original instructions and eight independent E8/HIGHLOW anchors; 26/26 scoped strict units in eight cold objects.

- [Exact original 123B EnemyController graze reward predicate](evidence/ENEMY_GRAZE_REWARD_123_EXACT_RECONSTRUCTION.md) — entire 47-instruction original 16-slot EnemyHandle any_of and real bool branch, three independent native E8 refs; 1/1 scoped strict unit, separate 107B library callee still open.

- [Complete native 143B EffectInfo request queue](evidence/EFFECT_REQUEST_QUEUE_143_EXACT_RECONSTRUCTION.md) — real 1024-entry ×72-byte scheduler, original 56B payload memcpy and two independent E8 calls, corrected `void`/optional Animation pointer/delay ABI; 30/30 affected-only strict units in 9 objects.

- [Exact 87B PlayerRecord graze counter addition and clamp](evidence/PLAYER_GRAZE_COUNTER_ADD_EXACT_RECONSTRUCTION.md) — entire 26-instruction native counter, 32-bit wrap plus signed std::clamp, independent original +0x3F call; 59/59 PlayerRecord scoped strict units in one rebuilt object.

- [Exact complete 332B Player bullet graze feedback](evidence/PLAYER_BULLET_GRAZE_FEEDBACK_EXACT_RECONSTRUCTION.md) — full 105 original instructions and 17 independent E8 calls / three PE HIGHLOW references; natural effects, reward and sound handling; 307/307 affected-only strict units across 42 rebuilt objects.

- [Exact 20B AnimationHandle value clear and parent ABI correction](evidence/ANIMATION_HANDLE_VALUE_CLEAR_EXACT_RECONSTRUCTION.md) — original ECX-receiver store and 8/8 affected strict units in one object; restored the missing call in the historical nonexact 1,518B Player option rebuild; the complete parent is now strict exact in CORE/EXACT-369.

- [Historical full Player option rebuild nonexact frontier — superseded by strict CORE/EXACT-369](evidence/PLAYER_OPTION_REBUILD_FULL_SOURCE_FRONTIER.md) — historical nonexact 1,518B / 411-instruction C++20 candidate with 410/418 mnemonic kinds; superseded by the now strict-exact entire 1,518B native parent in CORE/EXACT-369.

- [Exact 57B AnimationFile flag-2 spawn and 17B Player file accessor](evidence/PLAYER_OPTION_RESOURCE_ABI_EXACT_RECONSTRUCTION.md) — original hidden-return ABI and sole 0x00450CB0 call at +0x2C, native Player+0x1C, with 232/232 affected strict units across 49 cold objects.

- [Exact WeaponStone option script and pair-initialization dispatchers (167B)](evidence/WEAPON_STONE_OPTION_DISPATCH_EXACT_RECONSTRUCTION.md) — entire 77B focused-branch virtual script selector and 90B two-weapon virtual option setup; 39/39 affected-only strict units across eight objects.

- [Exact PlayerRecord option count and WeaponStone virtual offsets (334B)](evidence/PLAYER_OPTION_COUNT_AND_WEAPON_EXACT_RECONSTRUCTION.md) — complete 38B signed option count, three 64B distinct original clamps including the existing starting-power root, two 52B virtual forwarders; 267/267 affected-only strict units across 33 cold objects.

- [Exact Player option management and fixed-coordinate chain (328B)](evidence/PLAYER_OPTION_MANAGEMENT_EXACT_RECONSTRUCTION.md) — entire 165B two-loop option broadcast, real shot-flag bitfield and float-to-fixed math, two independent native 19B end bodies; 87/87 affected-only strict units across 26 cold objects.

- [Entire 115B PlayerFeedback capped hit recorder exact](evidence/PLAYER_FEEDBACK_RECORD_HIT_EXACT_RECONSTRUCTION.md) — all 42 original instructions and three native call relocations, 9/9 strict PlayerStorage units cold replayed, no shared-header changes.

- [Entire 966B Player initialization/reset boss exact](evidence/PLAYER_INITIAL_RESET_966_EXACT_RECONSTRUCTION.md) — all 208 original instructions, 19 original calls plus 21 independent PE HIGHLOW relocations, native four-float shot header and 33-point history, and 61/61 affected-only strict units across 21 cold objects.

- [Exact PlayerTable mode clamp, Session flag0 and Player flag2 clear (119B)](evidence/PLAYER_RESET_MODE_EXACT_RECONSTRUCTION.md) — reidentifies original 0x00471170 as the `std::clamp<int>` dependency, reconstructs three complete original Player reset-chain accessors and passes all 195/195 affected-only exact units across 36 cold objects.

- [Exact complete Player option animation sweep (237B) and typed accessor chain](evidence/PLAYER_OPTION_RESET_EXACT_RECONSTRUCTION.md) — full 72-instruction gameplay boss, four true indexed interrupt pairs, 5 exact functions / 327B, 49/49 strictly replayed affected units over 18 cold objects, and independently verified folded 10/12-slot template body.

- [Exact 145B Player draw method and 13B forwarding callback](evidence/PLAYER_DRAW_EXACT_RECONSTRUCTION.md) — complete 43-instruction draw root with eight original relocations, 57/57 previous affected-only strict units; independently exact 13B callback with native return and single strict unit; Renderer flush remains external.

- [Entire 661B rotated rectangle/circle Player hit/graze boss exact](evidence/PLAYER_ROTATED_COLLISION_661_EXACT_RECONSTRUCTION.md) — two original full 669B geometry calls, 181 x86 instructions, 24 independently attested native relocations, 42/42 scoped strict native units.

- [Exact Player spatial reference and direction](evidence/PLAYER_DIRECTION_EXACT_RECONSTRUCTION.md) — complete 19B and 157B original native methods, 7 original relocation anchors, 32/32 affected-only strict units; the original 339B firing caller is now exact (emitter remains nonexact).

## Animation and rendering

- [Whole 246B AnimationPoolOwner child interruption boss and 35B handle wrapper — strict exact](evidence/ANIMATION_POOL_INTERRUPT_246_EXACT_RECONSTRUCTION.md) — original two-argument pool ABI, genuine exception-safe intrusive child iteration, 16 independent original E8/PE HIGHLOW fields, 281 unique original bytes; 27/27 actual AnimationRuntimeOwner.hpp affected strict units in 11 cold source providers. The distinct 456B resolver is still open.

- [Ten complete game-owned large and smaller roots, 28,350 original native bytes](evidence/LARGE_GAMEPLAY_BOSSES_28350_EXACT_RECONSTRUCTION.md) — independently native PE-audited 13,684B ProgressProfile constructor, 5,388B Animation geometry and tables, 4,154B easing dispatcher, 2,433B Enemy sampler, 1,675B Enemy movement boss, plus five smaller real member methods; 16/16 scoped strict units in five cold objects. Existing C++ source; newly independently corroborated game-owned provenance, no duplicate physical credit.

- [Exact six whole Angle/Animation draw ABI functions (372 original bytes)](evidence/ANGLE_ANIMATION_DRAW_ABI_EXACT_RECONSTRUCTION.md) — 187B full angle normalization, 29B add wrapper, 33/47/60B Animation setters, one nonduplicated 16B ClockScalar/Angle folded float accessor; 36/36 actual scoped strict units in three cold source objects. The 273B draw-group parent remains nonexact.

- [AsciiInf owner and shared text resources](evidence/ASCII_OWNER_RECONSTRUCTION.md) — complete native storage/construction, typed text queue, shared-file identity and full noexcept support.

- [Animation template preparation and scoped child lookup](evidence/ANIMATION_BINDING_RECONSTRUCTION.md)
- [Animation callback owners and calling conventions](evidence/ANIMATION_CALLBACK_RECONSTRUCTION.md)
- [Animation child traversal and recursive flags](evidence/ANIMATION_CHILDREN_RECONSTRUCTION.md)
- [Animation geometry and parent position](evidence/ANIMATION_GEOMETRY_RECONSTRUCTION.md)
- [Animation operands and recursive direction](evidence/ANIMATION_OPERAND_RECONSTRUCTION.md)
- [Animation motion, interpolation and parent binding](evidence/ANIMATION_UPDATE_RECONSTRUCTION.md)
- [EXACT-060: ANM construction, resource lifetime and reset](evidence/EXACT_ANIMATION_LIFETIME_RECONSTRUCTION.md)
- [Animation pool construction and complete array retirement](evidence/ANIMATION_POOL_LIFETIME_RECONSTRUCTION.md) — includes enclosing-owner alignment limits.
- [Mesh geometry and enemy deformation](evidence/RENDER_MESH_RECONSTRUCTION.md)
- [Enemy mesh ownership, retirement and origin audit](evidence/ENEMY_MESH_LIFETIME_RECONSTRUCTION.md)
- [RenderMesh scalar construction and compiler evidence](evidence/MESH_ALLOCATION_EXACT_RECONSTRUCTION.md) — complete parameterized factory, class-tag/C++17 observations, and independent EH/SDK support.
- [EnemyMeshOwner value construction and exact allocation](evidence/ENEMY_MESH_ALLOCATION_EXACT_RECONSTRUCTION.md) — natural empty-pack initialization and shared scalar factory closure.
- [Mesh resource access and ANM creation origins](evidence/MESH_RESOURCE_ORIGIN_AUDIT.md) — five existing exact helpers and the complete source-absent producer.
- [Mesh flag ownership, exact grid creation and origin review](evidence/MESH_FLAGS_EXACT_RECONSTRUCTION.md)

- [Maintained whole 273B Bullet draw and native three-bit Animation mode](evidence/BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md) — full original 82 instructions, maintained 283B/84-instruction candidate with 82/82 mnemonic kinds and two extra float SSE spills; 263/263 affected-only strict units across 56 cold objects, still nonexact.

## Bullet firing

- [Entire 863B Bullet active-list update and six-group rebuild boss exact](evidence/BULLET_ACTIVE_UPDATE_863_EXACT_RECONSTRUCTION.md) — all 237 native instructions/35 PE-attested relocations and real intrusive iterator RAII; 68/68 old/new scoped strict units across 30 cold objects.

- [Complete exact 434-byte Bullet aim direction-mode boss](evidence/BULLET_AIM_SELECTOR_EXACT_RECONSTRUCTION.md) — all 109 original instructions and 22 PE-derived relocation sites, true player/enemy/random aim modes and 1/1 scoped native strict units.

- [Entire 3,735B Bullet emitter C++20 root trials and original 13+11 switch tables](evidence/BULLET_EMITTER_FULL_CXX_FRONTIER.md) — full compiler-managed root drafts, 911/890 emitted instructions, 787–789 of 935 native kinds aligned, 24 genuine table relocations, original old-STL move-assignment mismatch identified; parent still nonexact.

- [Entire 2,018B Bullet hit/graze collision boss exact](evidence/BULLET_COLLISION_2018_EXACT_RECONSTRUCTION.md) — whole 532-instruction source with 81 independent native relocation sites, 1,694 non-relocation bytes and 299/299 scoped strict units across 53 rebuilt objects.

- [Complete exact native 23B/46B Timer collision operators](evidence/TIMER_BULLET_COLLISION_EXACT_RECONSTRUCTION.md) — authentic signed current-frame scaling and nonzero animation predicate, 631/631 actual affected-only strict units across 114 cold objects.

- [Complete original 51B AnimationHandle resolve and 44B Bullet handle-valid wrapper](evidence/BULLET_COLLISION_HANDLE_EXACT_RECONSTRUCTION.md) — three original native call/data relocations, corrected full-int ABI and 2/2 new strict units; the original whole 2,018B collision parent is now exact (see its newer proof).

- [Whole exact 466B Player circle collision and real 73B/23B record/flag methods](evidence/PLAYER_COLLISION_CIRCLE_EXACT_RECONSTRUCTION.md) — complete 121-instruction native circle graze/hit path, 18 original relocations and 562B newly exact, all 252/252 scoped old/new native units.

- [Whole exact 777B Player rectangle hit/graze boss](evidence/PLAYER_COLLISION_RECTANGLE_EXACT_RECONSTRUCTION.md) — full two-stage focused/unfocused Player AABB and 48px graze, all 212 native instructions/35 original relocations, 36/36 scoped strict units.

- [Seven original exact collision Animation/handle methods (233B)](evidence/BULLET_COLLISION_ANIMATION_PROTOCOL_EXACT_RECONSTRUCTION.md) — genuine 45B color mode, 38B Vector3 copy, 62B RGBA channels and four different 22B mode-specific Animation/AnimationHandle forwarding wrappers; 224/224 scoped strict units.

- [Whole original 1,846B Bullet physics boss exact with four-way switch table](evidence/BULLET_PHYSICS_1846_EXACT_RECONSTRUCTION.md) — 517 native instructions; complete 1,864B code/align/table contribution, 84 independently checked relocated sites; 66/66 scoped old/new strict units.

- [Historical 1,846B Bullet physics frontier (superseded)](evidence/BULLET_PHYSICS_1846_NATIVE_FRONTIER.md) — prior complete 517-instruction audit and rejected probes; the entire 1,846B body and original jump-table contribution are now exact (see the newer full proof above).

- [Maintained complete 1,404B Bullet command11 source frontier](evidence/BULLET_COMMAND11_FULL_SOURCE_FRONTIER.md) — whole 357-instruction native boss reconstructed as a natural 353-instruction / 1,378B source candidate; 66/66 aligned relocation sites and 35/35 independent PE base relocations, but four original unconsumed float-write instructions remain unexplained, so no parent exact credit.

- [Exact 255B command11 geometry dependency chain and 1,404B whole boss frontier](evidence/BULLET_COMMAND11_GEOMETRY_EXACT_RECONSTRUCTION.md) — three whole 50B/50B/155B native functions with three independently reviewed native relocations, plus a complete 357-instruction 1,404B parent candidate still nonexact.

- [Native shot vector STL origin and full 3,735B emitter branch-table audit](evidence/BULLET_EMITTER_VECTOR_STL_ORIGIN_AUDIT.md) — actual 33B/41B MSVC STL vector methods 2/2 strict but library-excluded from authored credit; full 3,840B emitter and 1,872B physics table-containing contributions plus 2,018B collision-root SHA independently attested.

- [Entire 211B Bullet physics/collision step and 45B/35B/66B AnimationHandle chain](evidence/BULLET_STEP_AND_ANIMATION_HANDLE_EXACT_RECONSTRUCTION.md) — original complete 73-instruction state boss, 9 real relocation anchors across four exact functions and all 403/403 scoped old/new strict units.

- [Exact entire 662-byte Bullet cancellation boss](evidence/BULLET_CANCEL_662_EXACT_RECONSTRUCTION.md) — all 199 native instructions and 34 relocation anchors, original hidden AnimationHandle result and different mode-1/mode-3 wrappers, 251/251 scoped strict units.

- [Full original 781B Bullet screen-wrap boss and typed Animation SpriteData chain](evidence/BULLET_WRAP_BOSS_EXACT_RECONSTRUCTION.md) — all 202 native instructions and 25 original relocations; separate exact 29B/23B/45B SpriteData getters; 319/319 affected-only strict units.

- [Complete exact 637-byte Bullet command8 VectorInterpolation boss](evidence/BULLET_COMMAND8_EXACT_RECONSTRUCTION.md) — original whole 189-instruction gameplay interpolation including genuine native Vector3 hidden returns, all 22 native relocations and 62/62 affected strict units.

- [Exact full 493-byte Bullet command7 player-homing velocity boss](evidence/BULLET_COMMAND7_EXACT_RECONSTRUCTION.md) — native Player direction plus genuine Vector3 subtraction/accumulation and Angle reset, all 21 original relocations, 61/61 affected-only strict units.

- [Exact 898B Bullet command3 boss and original seven-entry native switch table](evidence/BULLET_COMMAND3_EXACT_RECONSTRUCTION.md) — complete 898B native command function, 928B full compiler/table contribution, all 41 relocations and 60/60 shared-header closure units strict replayed.

- [Exact two Bullet screen-wrap boundaries and complete 781B caller audit](evidence/BULLET_WRAP_BOUNDARY_EXACT_RECONSTRUCTION.md) — whole 176B and 181B functions with 19 original relocation anchors; the full 781B four-way wrap boss is now exact; this note is historical.

- [Two exact full Bullet velocity/angle bosses and native XY magnitude](evidence/BULLET_COMMAND_VELOCITY_EXACT_RECONSTRUCTION.md) — whole original 471B/473B command paths and 25B actual ST0-return magnitude, 42 native relocations, 60/60 affected-only strict units.

- [Exact complete 424-byte Bullet command-2 angle/speed update](evidence/BULLET_COMMAND2_EXACT_RECONSTRUCTION.md) — original 117 instructions, two ClockScalar/Angle transformations and Timer advance, 16 real native relocations and 57/57 affected-only strict units.

- [Complete exact native Bullet command-0 motion curve](evidence/BULLET_COMMAND0_EXACT_RECONSTRUCTION.md) — whole 267B/73-instruction timed speed update, 11 original relocations and 56/56 affected-only strict units; separate major Bullet bosses remain open.

- [Exact native float Timer setter and assignment wrapper](evidence/TIMER_FLOAT_SET_EXACT_RECONSTRUCTION.md) — complete 103B plus 33B native functions with four original relocations, 597/597 genuinely affected Timer.hpp strict units across 96 source objects; the original 662B Bullet cancel is now exact (historical frontier snapshot).

- [Exact native 226-byte Bullet command9 motion/Timer update](evidence/BULLET_COMMAND9_EXACT_RECONSTRUCTION.md) — complete original state-bit/clock/Timer branch, 10 native relocations and 55/55 affected strict units; the 662B cancel is now exact; the 3,735B emitter remains nonexact.

- [Exact complete 707-byte Bullet rectangular cancellation boss](evidence/BULLET_RECTANGLE_CANCELLATION_EXACT_RECONSTRUCTION.md) — full native 209-instruction gameplay loop and two original 669B geometry tests, all 25 relocations, 54/54 affected-only strict units; the original 662B cancellation child is now exact.

- [Exact complete 419B Bullet cancellation item drops and 136B edge predicate](evidence/BULLET_DROPS_AND_SCREEN_EXACT_RECONSTRUCTION.md) — whole native original gameplay branching, signed counter/RNG, real ItemInf calls and native four-edge SSE; 25 original relocations and 54/54 scoped strict units.

- [Exact entire 388-byte Bullet std::function-filtered cancellation](evidence/BULLET_FILTERED_CANCELLATION_EXACT_RECONSTRUCTION.md) — authentic by-value 40B standard callable with full-EAX return and EH destructor, 17 original relocations, 52/52 affected-only strict units.

- [Historical original 662-byte Bullet cancellation frontier (superseded)](evidence/BULLET_CANCEL_662_NATIVE_FRONTIER.md) — independent 199-instruction/25-call analysis and rejected compiler probes; complete 662B cancel is now exact (see the newer admission above).

- [Exact complete 401-byte bounded Bullet radius cancellation](evidence/BULLET_LIMITED_CANCELLATION_EXACT_RECONSTRUCTION.md) — whole native list/limit/early-exit gameplay boss, newly recovered real bits 11..12 of Bullet flags, all 16 native relocations, 51/51 affected strict units.

- [Exact Bullet radial distance and original caller](evidence/BULLET_DISTANCE_EXACT_RECONSTRUCTION.md) — entire 122B native vector-difference/squared-distance predicate with full-EAX return and five independently verified relocations; existing 320B cancellation boss remains exact.

- [Full native 320-byte Bullet radial cancellation boss](evidence/BULLET_SPATIAL_CANCELLATION_EXACT_RECONSTRUCTION.md) — complete game-owned active-list iterator and original distance/cancellation calls, all 14 native relocations, 50/50 affected-only exact units; the underlying 662B single-Bullet cancel is now exact.

- [Complete 242-byte Bullet cancel-all boss and 19-byte active-list getter](evidence/BULLET_CANCELLATION_EXACT_RECONSTRUCTION.md) — whole native iterator/SEH and true gameplay cancel protocol, thirteen original relocated fields, 49/49 actual affected units; corrects prior closure omission of 832B boundary boss.

- [Exact native Bullet six-group draw orchestration](evidence/BULLET_DRAW_GROUPS_EXACT_RECONSTRUCTION.md) — complete 81B original game draw loop, three native ABI anchors, one shared narrow Renderer interface and 46/46 affected-only strict units; original single-group/Renderer draw remain nonexact.

- [Complete exact 832-byte Bullet boundary boss](evidence/BULLET_BOUNDARY_BOSS_EXACT_RECONSTRUCTION.md) — native entire four-way dispatcher plus exact 176B rectangle, all 31/7 original relocations, all 45 earlier shared-header units reverified (47/47 scoped strict units).

- [Exact entire 176-byte Bullet field rectangle test](evidence/BULLET_RECTANGLE_EXACT_RECONSTRUCTION.md) — all four ordered SSE edges, native center and real floats, seven original data relocations and 176/176 exact bytes; two original 832B boss call sites.

- [Exact upper Bullet reflection](evidence/BULLET_UPPER_REFLECTION_EXACT_RECONSTRUCTION.md) — complete 277B original upper Y mirror, thirteen original relocation anchors, 36/36 affected scoped units, closes the fourth independent bounce direction; the entire native 832B caller is now exact.

- [Exact complete left and right Bullet reflections](evidence/BULLET_HORIZONTAL_REFLECTION_EXACT_RECONSTRUCTION.md) — 329B and 319B native whole functions, all thirty native relocations, 37/37 affected-only strict replay, the entire native 832B boundary caller is now exact.

- [Complete original Bullet vertical reflection and command access](evidence/BULLET_REFLECTION_EXACT_RECONSTRUCTION.md) — full 281-byte bounce/reflection with all 13 native relocations, true 22/17-byte command/vector helpers, 38/38 affected-only strict units; the original 832B boundary handler is now exact; this is a historical frontier note.

- [Bullet emitter dependency audit and corrected head insertion](evidence/BULLET_EMIT_FRONTIER_AUDIT.md) — original 3,735B boss dependency map, correction of an exact caller’s append/prepend semantic error, 338B Animation script setup structural-only probe and the unresolved original Animation allocator path.

- [Exact Bullet lifecycle and emitter dependencies](evidence/BULLET_LIFECYCLE_EMISSION_EXACT_RECONSTRUCTION.md) — complete 291B retirement with native shared_ptr reset, 54B context bind and 19B free-list reference, all fifteen relocation anchors, 38/38 scoped strict units.

- [Exact entire Bullet firing boss](evidence/BULLET_FIRE_EXACT_RECONSTRUCTION.md) — native complete 339B/103-instruction shot traversal and owned metadata, all eleven original relocations, 36/36 affected strict units; genuine downstream 3,735B emitter and 41,967B Enemy root remain open.

## ECL and Enemy

- [Exact complete 630B EnemyPattern timed item emitter](evidence/ENEMY_PATTERN_ITEM_EMITTER_630_EXACT_RECONSTRUCTION.md) — full 178-instruction original fifteen-kind spawn/Timer count boss, native ESI-to-EDX multiplication and all 18 E8/12 HIGHLOW refs independently attested, 3/3 affected strict units in one cold object.

- [Core ECL and Enemy dispatch reconstruction](evidence/CORE_ECL_DISPATCH_RECONSTRUCTION.md)
- [Whole Enemy dispatcher control flow and compiler tables](evidence/CORE_ENEMY_DISPATCH_LAYOUT.md) — includes the current bounded dependency audit.
- [Enemy whole-root opcode 609–612 shared ShotMetadata command protocol](evidence/ENEMY_WHOLE_ROOT_609_612_SHOT_COMMAND_INTEGRATION.md) — original 1,457-byte head, 29 calls, real PMR command ownership, 888 new cases and 39,861 dual-sanitizer whole-root checks; selector/whole root still nonexact.
- [Exact EnemyController four-way animation resource selector](evidence/ENEMY_RESOURCE_SELECTOR_EXACT_RECONSTRUCTION.md) — complete 151B strict original MSVC with all seven native anchors; 68/68 affected-only unit replay, whole Enemy root still open.
- [Whole Enemy root with actual exact resource selector](evidence/ENEMY_WHOLE_ROOT_REAL_FILE_SELECTOR_INTEGRATION.md) — 146 new direct/whole opcode-555 cases; 40,638 GCC/ASan+UBSan host checks and preserved native exactness boundaries.
- [Enemy 702/703 full-root Laser parameter integration](evidence/ENEMY_WHOLE_ROOT_702_703_LASER_CREATION.md) — two original 682B/787B heads, 303 real typed/PMR/COW tests, 40,941 dual-sanitizer host scenarios; original creator and boss root remain nonexact.
- [Byte-exact LaserController registration](evidence/LASER_REGISTRATION_NATIVE_EXACT_RECONSTRUCTION.md) — full native 75B/2 relocations, four verified original factory callers, 22/22 affected-only strict units.
- [Complete 474-byte LaserController creation and switch table](evidence/LASER_CONTROLLER_CREATE_WHOLE_EXACT_RECONSTRUCTION.md) — entire 474B native boss method + 18B alignment/table, all 21 original relocations and 223/223 scoped exact units; derived Laser allocators and 41,967B Enemy root remain open.
- [Real exact Laser creator integrated into complete Enemy boss](evidence/ENEMY_WHOLE_ROOT_REAL_LASER_CREATOR_INTEGRATION.md) — 1,146 direct and native-opcode-702/703 cases executing full 474B source and real 75B registration; 42,087 dual-sanitizer host scenarios, whole 41,967B Enemy still nonexact.
- [Four concrete Laser allocation/constructor native frontier](evidence/LASER_CONCRETE_ALLOCATION_NATIVE_AUDIT.md) — four complete 92B native factory call chains, four real derived owner layouts and shared 522B Laser base constructor; private probe remains nonexact.
- [Whole Enemy 700/701 queued shot parameter branches](evidence/ENEMY_WHOLE_ROOT_700_701_QUEUED_PARAMETERS.md) — CORE198 independently re-attested 269B/289B native cases, 337 extra real PMR/COW/operand-order tests, 42,424 complete-root dual-sanitizer scenarios; full root still nonexact.
- [Whole Enemy 711/713 typed Laser creation branches](evidence/ENEMY_WHOLE_ROOT_711_713_LASER_TYPED_CREATION.md) — two complete 619B/611B native heads, 319 PMR/COW/late-context tests, 16 real exact factory integrations, 42,743 dual-sanitizer cases; Enemy root nonexact.
- [Native Enemy queued selector return ABI and COW owner](evidence/ENEMY_QUEUED_SELECTOR_PAIR_COW_RECONSTRUCTION.md) — independently verified two-pointer result for 396B/305B owner functions, 631 actual shared/PMR scenarios and 40,492 complete-host tests; machine code still open.
- [Exact 396B COW and 305B ensure-only Enemy queued selectors](evidence/ENEMY_QUEUED_SELECTORS_EXACT_RECONSTRUCTION.md) — full 701B native machine-code credit, all 38 original relocations, 112/112 strictly affected-only replays, with historical proof recovery disclosed.
- [Real exact queued selectors in the complete Enemy root host](evidence/ENEMY_WHOLE_ROOT_EXACT_QUEUED_SELECTOR_INTEGRATION.md) — production 396B/305B methods now execute inside all ten related opcodes; 230 new cases, 42,973/42,973 dual-sanitizer host checks; original 41,967B root still nonexact.
- [Whole Enemy opcode 600 queue reset and PMR move](evidence/ENEMY_WHOLE_ROOT_OPCODE_600_RESET.md) — original complete 403B branch, true ShotParameters/EtamaArgInf move, vector_34.z bit preservation, 152 new tests and 43,125 dual-sanitizer whole-root scenarios; x86 root nonexact.
- [Exact BulletController scalar from original Enemy 601](evidence/ENEMY_BULLET_SCALAR_601_DEPENDENCY.md) — genuine complete 26B native float setter, zero relocations and 35/35 affected strict replays over six source objects; whole 593B Enemy caller remains open.
- [Whole Enemy opcode 601 genuine shared-shot and Bullet firing caller](evidence/ENEMY_WHOLE_ROOT_OPCODE_601_BULLET_FIRE.md) — complete original 593B/136-instruction primary head, 314 actual queued selector/scalar/exception tests, 43,439 dual-sanitizer root cases; native 339B firing callee is now exact; the 41,967B Enemy root remains nonexact.
- [Whole Enemy 602/603/604 queued parameter heads](evidence/ENEMY_WHOLE_ROOT_602_604_QUEUED_PARAMETERS.md) — three complete original 181/189/213B native heads, 483 real ensure-only/shared-owner/partial-write tests, 43,922 full-root dual-sanitizer scenarios; original root remains nonexact.
- [Whole Enemy 614 real 119B record-copy assignment](evidence/ENEMY_WHOLE_ROOT_614_QUEUE_COPY.md) — full original 572B/129-instruction opcode head, 308 shared-pointer/queue growth/COW cross-op tests, 44,230 dual-sanitizer entire-root host scenarios; root machine code nonexact.
- [Whole Enemy opcode 632 borrowed ECL script pointer](evidence/ENEMY_WHOLE_ROOT_OPCODE_632_SCRIPT_POINTER.md) — complete 252B original head, real exact 396B COW/PMR storage and ECL+0x1C raw script field, 324 new cases, 44,554 dual-sanitizer whole-root passes; native root nonexact.
- [Enemy movement opcode source frontier and raw random words](evidence/ENEMY_DISPATCH_MOVEMENT_RECONSTRUCTION.md) — private whole-root source work, retained interpolation state and the complete word sampler.
- [Enemy state opcode source frontier](evidence/ENEMY_DISPATCH_STATE_RECONSTRUCTION.md) — phase replacement, repeated operand reads, live receivers, conditional counter updates and five complete dependencies.
- [Enemy opcode 517/518 whole-root ScreenInf and message cleanup](evidence/ENEMY_SCREEN_MESSAGE_517_518_RECONSTRUCTION.md) — full native 99/142-byte case intervals, true seven-argument ScreenInf factory, four live owner calls and 37,181 host tests; no root exact claim.
- [Enemy opcode 502/503 whole-root visibility propagation](evidence/ENEMY_VISIBILITY_OPCODE_502_503_RECONSTRUCTION.md) — two fully decoded 1,472-byte case paths, fourteen flag bits, real Animation recursion, unchanged failed handles and 36,802 whole-host scenarios; root remains nonexact.
- [Complete Enemy root host integration for opcodes 516/575](evidence/ENEMY_WHOLE_ROOT_516_575_INTEGRATION.md) — 112 effective values/83 heads in the private natural source draft; 36,310 real-owner host tests, including receiver capture and failure order; no root exact credit.
- [Enemy whole-root opcode 539 and true Laser reset](evidence/ENEMY_WHOLE_ROOT_539_LASER_RESET_INTEGRATION.md) — original 30-byte seven-instruction caller, real Context/LaserController/iterator and 263-byte exact callee, 192 new cases, 38,433 full-root O2/UBSan scenarios, no root exact credit or global cold replay.
- [Enemy whole-root opcode 548 integration](evidence/ENEMY_WHOLE_ROOT_548_STAGE_TITLE_INTEGRATION.md) — complete native 17-byte caller, exact 75-byte FrontInf chain and 38,241 whole-root host scenarios, including 256 new stage-title gates; root nonexact.
- [Enemy opcode 539 exact LaserController reset](evidence/ENEMY_OPCODE_539_LASER_RESET_EXACT_RECONSTRUCTION.md) — complete 263-byte caller dependency, actual 34-slot Laser virtual interface and typed 0x6F8 owner, 14 canonical relocations, two scoped cold providers and 601 dual-sanitizer scenarios.
- [Enemy opcode 548 and complete FrontInf stage-title owners](evidence/ENEMY_OPCODE_548_STAGE_TITLE_EXACT_RECONSTRUCTION.md) — original native Graphics/Session gates, full 75-byte FrontInf method, 20/23-byte getters, 199 protected exact units and real short-circuit semantics.
- [Enemy whole-root opcode 549 and corrected 551 integration](evidence/ENEMY_WHOLE_ROOT_549_AND_COLOR_CORRECTION.md) — 95-byte original 549 case, real 244-byte query and VM destination, corrected PackedColor, 37,985 all-root host checks with 336 new cases.
- [Corrected PackedColor ABI and complete Enemy opcode 549 membership query](evidence/ENEMY_COLOR_CONTAINS_NATIVE_RECONSTRUCTION.md) — separates native 21/24-byte setters, exact 24-byte color and 244-byte intrusive-list owner, 87 scoped full strict replays.
- [Enemy whole-root opcode 551 FogValue integration](evidence/ENEMY_WHOLE_ROOT_551_FOG_INTEGRATION.md) — full original 257-byte case and five operand reads, real FogValue constructor, 37,649 host scenarios; unresolved global explicitly captured.
- [Enemy opcode 551 natural-C++ source frontier](evidence/ENEMY_41967_551_FOG_SOURCE_FRONTIER.md) — real typed StageResource/Fog owner, original 257-byte caller and eight exact owner/interpolation leaf bodies.
- [Enemy opcodes 514/521 natural-C++ phase source frontier](evidence/ENEMY_41967_514_521_PHASE_SOURCE_FRONTIER.md) — 736B phase/death/timeout CFG, 88B borrowed timeout-name CFG, and exact Session/Enemy leaf boundaries.
- [Enemy opcode 549 natural-C++ membership source frontier](evidence/ENEMY_41967_549_MEMBERSHIP_SOURCE_FRONTIER.md) — 95B original case with cached Context owner, real intrusive membership query, and late integer destination.
- [Enemy argument forwarding boundary](evidence/ENEMY_ARGUMENT_FORWARDING_BOUNDARY.md) — twelve exact EnemyState/Enemy wrappers for integer/float reads, destinations and supplied values.
- [Enemy Card Spell Start opcode family 522/528/531/532/533](evidence/ENEMY_41967_522_528_531_532_533_CARD_START_SOURCE_FRONTIER.md) — complete 552B shared native branch with rolling-XOR packet-name decode and Card/EnemyHealth/Timer owner sequence.
- [Enemy whole-root opcode 554 BulletInf integration](evidence/ENEMY_WHOLE_ROOT_554_BULLET_INTEGRATION.md) — complete native 106-byte case path, real 2001-slot Bullet owner and 37,479 full-root host checks, without any root exact claim.
- [Enemy opcode 554 and actual BulletController vector owner](evidence/ENEMY_OPCODE_554_BULLET_VECTOR_RECONSTRUCTION.md) — whole 39-byte two-float native setter, genuine Context slot-zero receiver, 32 protected strict replays and full 2001-bullet owner image checks.
- [Enemy whole-root opcode 524/553 integration](evidence/ENEMY_WHOLE_ROOT_524_553_INTEGRATION.md) — 37,347 complete-host scenarios with 166 new live Game/Session/Controller receiver-order checks; no root exactness.
- [Enemy opcode 524 and true GameController/Session level owners](evidence/ENEMY_OPCODE_524_GAME_SESSION_RECONSTRUCTION.md) — two whole 78/36-byte native functions; original Game and Session globals, 149 protected strict units and complete owner-image tests.
- [Enemy opcode 553 and real EnemyController scalar owner](evidence/ENEMY_OPCODE_553_CONTROLLER_FIELD_RECONSTRUCTION.md) — full 25-byte actual +0x98 field setter, eleven protected provider replays and exact Context receiver identity.
- [Enemy opcode 575 and genuine Player flag owner](evidence/ENEMY_OPCODE_575_PLAYER_FLAG_RECONSTRUCTION.md) — complete native 42-byte bitfield setter with actual Player storage, Player(0) caller ordering and 37 scoped exact comparisons.
- [Enemy rank destinations and script-time control](evidence/ENEMY_RANK_CONTROL_RECONSTRUCTION.md) — actual instruction-destination forwarding, selected Runtime time, eleven further private paths and five whole strict dependencies.
- [FrontInf owner and Enemy HUD callers](evidence/FRONT_OWNER_RECONSTRUCTION.md) — complete typed HUD owner, construction/publication, boss markers, full EH and three further private root paths.
- [Dialogue ownership, retirement and follow-box](evidence/DIALOGUE_OWNER_RECONSTRUCTION.md) — real Dialogue/Laser owners, complete constructor/destructor, live callback, full-width ready state and independently verified 387-byte follow-box with native WindowState scale and handle child lookup.
- [Dialogue VM dispatch and deferred text](evidence/DIALOGUE_EXECUTE_FRAME_FRONTIER.md) — dispatcher exit frontier, exact task callbacks and owned EH, plus exact StageClear factory, update, draw and lifetime.
- [Dialogue stage conclusion](evidence/DIALOGUE_STAGE_CONCLUSION.md) — replay/practice and stage-end routing, progress counters and locked metadata updates.
- [Enemy ECL variable readers](evidence/ENEMY_ECL_VARIABLE_READ_FRONTIER.md) — receiver slots, complete float and integer jump tables, and the initial random cases.
- [Enemy drop protocol and dispatcher callers](evidence/ENEMY_DROP_PROTOCOL_RECONSTRUCTION.md) — complete Item-backed drop/scatter source, seven strict dependencies, nine private caller paths and the remaining scatter emission difference.
- [Enemy health, boss slots and state parameters](evidence/ENEMY_HEALTH_BOSS_STATE_RECONSTRUCTION.md) — actual checked identifier publication, exception write order, eighteen private state paths and three complete dependencies.
- [Enemy Card caller protocol and flag ownership](evidence/ENEMY_CARD_STATE_RECONSTRUCTION.md) — decoded names, live opcode/difficulty reads, cached actual Card receivers, ten private paths and the complete source-absent Card producers.
- [Enemy clear, selection and return protocol](evidence/ENEMY_CLEAR_PROTOCOL_RECONSTRUCTION.md) — four complete authored clear roots, observer mutation/exception order, shared native EH and six integrated caller paths.
- [Enemy defeat resources and corrected owner fields](evidence/ENEMY_DEFEAT_RESOURCE_RECONSTRUCTION.md) — actual normalized Angle, identified EffectInfo file/cursor storage, complete handle publication, and remaining whole defeat owners.
- [Whole Enemy defeat reconstruction](evidence/ENEMY_DEFEAT_RECONSTRUCTION.md) — complete strict caller and independent EH code/data, genuine StoneEnemyController, corrected +38 counter, bounded semantic checks and separate nonexact callee emission.
- [Stone enemy update](evidence/STONE_ENEMY_UPDATE.md) — charge and spawn state machine, record retirement, and the shared PlayerRecord clamps.
- [Defeat feedback, reward and indexed-script state](evidence/ENEMY_DEFEAT_STATE_RECONSTRUCTION.md) — actual Timer-backed Feedback, full reward dispatch/table and channel state, indexed ECL selection, real-owner integration and the remaining Feedback emission gap.
- [Enemy phase producer reconstruction](evidence/ENEMY_PHASE_PRODUCER_INVESTIGATION.md) — complete Enemy-owned configuration/timeout protocol, implicit record defaults and typed STL support; affected-only verification.
- [ECL buffer registration and instruction resolution](evidence/ECL_BUFFER_RECONSTRUCTION.md)
- [ECL wire-header extents and exact instruction resolution](evidence/ECL_BUFFER_EXACT_RECONSTRUCTION.md)
- [Exact ECL registration and record insertion](evidence/ECL_BUFFER_REGISTRATION_EXACT_RECONSTRUCTION.md)
- [Whole ECL argument and tagged stack protocol](evidence/EXACT_ECL_ARGUMENT_STACK_RECONSTRUCTION.md)
- [Whole ECL async creation, lookup, invalidation and call setup](evidence/EXACT_ECL_ASYNC_RECONSTRUCTION.md)
- [Exact asynchronous ECL node allocation](evidence/ECL_NODE_ALLOCATION_EXACT_RECONSTRUCTION.md)
- [ECL invocation and frame protocol](evidence/EXACT_ECL_CALL_RECONSTRUCTION.md)
- [Whole ECL file loading and derived lifetime](evidence/EXACT_ECL_FILE_LOADING_RECONSTRUCTION.md)
- [Whole ECL resource initialization and destruction](evidence/EXACT_ECL_RESOURCE_LIFETIME_RECONSTRUCTION.md)
- [Whole ECL Runtime/Manager lifetime and async disposal](evidence/EXACT_ECL_RUNTIME_LIFETIME_RECONSTRUCTION.md)
- [Complete ECL runtime dispatcher](evidence/EXACT_ECL_TICK_RECONSTRUCTION.md)
- [Whole Enemy animation dispatch and parameter protocol](evidence/EXACT_ENEMY_ANIMATION_RECONSTRUCTION.md)
- [Whole Enemy creation, initialization and script selection](evidence/EXACT_ENEMY_CREATION_RECONSTRUCTION.md)
- [EXACT-047: current-first Enemy position interpolation](evidence/EXACT_ENEMY_INTERPOLATION_RECONSTRUCTION.md)
- [Enemy movement composition and nonthrowing construction](evidence/EXACT_ENEMY_MOVEMENT_RECONSTRUCTION.md)
- [Enemy State and ECL Manager script pipeline](evidence/EXACT_ENEMY_SCRIPT_PIPELINE_RECONSTRUCTION.md)
- [Enemy spawn and time-scale orchestration](evidence/EXACT_ENEMY_SPAWN_TICK_RECONSTRUCTION.md)
- [Enemy state lifetime and ECL argument protocol](evidence/EXACT_ENEMY_STATE_RECONSTRUCTION.md)
- [EXACT-063: Enemy dispatcher temporary owners](evidence/EXACT_ENEMY_TEMPORARY_RECONSTRUCTION.md)
- [Whole Enemy movement update and its actual owners](evidence/EXACT_ENEMY_UPDATE_RECONSTRUCTION.md)
- [Whole Enemy variable destinations and Controller data](evidence/EXACT_ENEMY_VARIABLE_RECONSTRUCTION.md)
- [EXACT-064: actual shot allocation and shared-control protocol](evidence/EXACT_SHOT_ALLOCATION_RECONSTRUCTION.md)
- [Enemy damage frame](evidence/ENEMY_DAMAGE_FRAME_FRONTIER.md) — exact 4,673-byte damage frame and timed phase, and typed callbacks.
- [HitCtrl damage query](evidence/HIT_CTRL_DAMAGE_QUERY.md) — exact grouped damage query, PlayerShot bridges, callback table and iterator EH.
- [Enemy State tick and life phase](evidence/ENEMY_STATE_TICK.md) — exact outer tick, facing table, Pattern clock and life-phase threshold.
- [Ending message dispatcher](evidence/ENDING_MESSAGE_DISPATCH.md) — exact script, both dispatch tables, resource paths, text jobs and Worker handoff.
- [Ending scene lifetime](evidence/ENDING_SCENE_LIFETIME.md) — exact message and task lifetime, frame manager, factory, RTTI and unwind.
- [EffectPyramidInf](evidence/EFFECT_PYRAMID_DRAW.md) — draw, marker update, initialization, interrupt table and RTTI.
- [EffectScreenSwitchInf](evidence/EFFECT_SCREEN_SWITCH.md) — exact D3D9 draw, panel lifecycle, event table and private-base RTTI.
- [Title replay-save update](evidence/TITLE_REPLAY_SAVE.md) — exact slot menu and name editor, switch table and replay summary capture.
- [Replay record writer](evidence/REPLAY_RECORD_WRITE.md) — exact serializer, intrusive input queues, typed stream counters and allocation.
- [Replay reading and initialization](evidence/REPLAY_RECORD_READ.md) — playback-slot binding, snapshot layout, mode dispatch and allocator unwind.
- [Replay rate overlay and music seek](evidence/REPLAY_RATE_OVERLAY.md) — complete 278- and 49-byte ordinary COFF bodies, independently bound literals and stream forwarding.
- [Title replay browser](evidence/TITLE_REPLAY_LIST.md) — exact menu and directory scanner, six-entry table and worker callback.
- [Enemy damage, drops, defeat, cleanup and mesh review](evidence/REFERENCE_ENEMY_DAMAGE_REVIEW.md)
- [Enemy frame, movement, spawn and variable review](evidence/REFERENCE_ENEMY_MOVEMENT_REVIEW.md)
- [Gameplay and ECL implementation review](evidence/REFERENCE_GAMEPLAY_ECL_REVIEW.md)

## Ownership, gameplay and shared values

- [Two exact complete native Bomb and HitCtrlInf game factories, 215B](evidence/BOMB_HIT_FACTORY_COMPLETE_EXACT_RECONSTRUCTION.md) — 123B/41-instruction Bomb producer and 92B/32-instruction Hit controller producer, real cleanup/pointer invalidation, all 15 native E8/HIGHLOW reference fields, including Ghidra-omitted internal jumps; 8/8 affected strict units in two cold existing objects.

- [Exact complete 162B FunctionChainController owned-node removal](evidence/FUNCTION_CHAIN_REMOVE_162_EXACT_RECONSTRUCTION.md) — actual update/draw intrusive-chain search, current cursor fix, release, and original by-value node-slot zeroing; five E8 and one PE HIGHLOW native refs, 15/15 scoped strict units in one rebuilt owner object.

- [Actual Bomb ownership and dispatch](evidence/BOMB_OWNER_RECONSTRUCTION.md)
- [Whole core iteration and dispatch exact reconstruction](evidence/CORE_ITERATION_EXACT_RECONSTRUCTION.md)
- [Damage controller and whole query evidence](evidence/DAMAGE_CONTROLLER_RECONSTRUCTION.md)
- [Damage-region allocation and lifecycle ownership](evidence/DAMAGE_REGION_ALLOCATION_EXACT_RECONSTRUCTION.md)
- [AnimationFile destruction and template-array lifetime](evidence/ANIMATION_FILE_LIFETIME_RECONSTRUCTION.md)
- [File PMR string retirement and SDK/compiler origins](evidence/ANIMATION_PMR_RETIREMENT_RECONSTRUCTION.md)
- [ANM descriptors, pointer tables and sprite binding](evidence/ANIMATION_DESCRIPTOR_RECONSTRUCTION.md)
- [ANM texture formats, Graphics accessors and creator origins](evidence/ANIMATION_TEXTURE_FORMAT_RECONSTRUCTION.md)
- [Actual damage-query consumer protocol](evidence/DAMAGE_QUERY_PROTOCOL_RECONSTRUCTION.md)
- [Bullet ownership, construction and resource release](evidence/EXACT_BULLET_STORAGE_RECONSTRUCTION.md)
- [Actual Card construction and time state](evidence/EXACT_CARD_RECONSTRUCTION.md)
- [EXACT-048: native collision shapes and vector dependencies](evidence/EXACT_COLLISION_SHAPES_RECONSTRUCTION.md)
- [Actual Enemy Controller and Task construction](evidence/EXACT_CONTROLLER_CONSTRUCTION_RECONSTRUCTION.md)
- [Damage Region routing and configuration](evidence/EXACT_DAMAGE_REGION_RECONSTRUCTION.md)
- [Actual Game construction, state and owner release](evidence/EXACT_GAME_CONTROLLER_RECONSTRUCTION.md)
- [EXACT-046: shared easing and interpolation evaluation](evidence/EXACT_INTERPOLATION_RECONSTRUCTION.md)
- [Intrusive observation and nonthrowing Region construction](evidence/EXACT_INTRUSIVE_LIFETIME_RECONSTRUCTION.md)
- [Shared locks, callback nodes and random stream state](evidence/EXACT_LOCK_RANDOM_RECONSTRUCTION.md)
- [EXACT-045: complete Motion update protocol](evidence/EXACT_MOTION_RECONSTRUCTION.md)
- [Player storage construction](evidence/EXACT_PLAYER_STORAGE_RECONSTRUCTION.md)
- [EXACT-049: rectangle/segment neighborhood and planar dependencies](evidence/EXACT_RECTANGLE_COLLISIONS_RECONSTRUCTION.md)
- [Actual process Session and player-table reconstruction](evidence/EXACT_SESSION_RECONSTRUCTION.md)
- [Worker launch, replacement and shutdown lifetime](evidence/EXACT_WORKER_RECONSTRUCTION.md)
- [Complete function-chain controller protocol](evidence/FUNCTION_CHAIN_CONTROLLER_RECONSTRUCTION.md)
- [Function-chain allocation, release and source ownership](evidence/FUNCTION_CHAIN_ALLOCATION_EXACT_RECONSTRUCTION.md)
- [Hit controller lifecycle reconstruction](evidence/HIT_CONTROLLER_LIFECYCLE_RECONSTRUCTION.md)
- [Item main-function evidence](evidence/ITEM_MAIN_RECONSTRUCTION.md)
- [Exact Item frame update](evidence/ITEM_INF_UPDATE_MAIN_RECONSTRUCTION.md) — complete state chain, reward jump table and iterator EH.
- [Actual Item pool, lifetime and reward protocol](evidence/ITEM_OWNER_RECONSTRUCTION.md)
- [Complete Item update investigation](evidence/ITEM_UPDATE_RECONSTRUCTION.md)
- [Player construction and SHT consumer reconstruction](evidence/PLAYER_SHT_RECONSTRUCTION.md)
- [Bullet, Laser and Damage Regions review (REF-029)](evidence/REFERENCE_BULLET_LASER_DAMAGE_REVIEW.md)
- [Player, Bomb and Item review](evidence/REFERENCE_PLAYER_BOMB_ITEM_REVIEW.md)

## Archive, Progress and sound

- [Exact whole 320B SoundInf effect request boss](evidence/SOUND_EFFECT_REQUEST_QUEUE_320_EXACT_RECONSTRUCTION.md) — real 12×0x208 request queue, signed ID/pan and 60-sample cap, 90-channel cooldown, seven immutable PE E8 targets and one HIGHLOW signed-volume field with genuine +8 COFF addend; 25/25 scoped strict units across 12 cold source objects. Two original calls from the still-open 3,111B Player frame.

- [Exact full ProgressSaveManager constructor/commit and copy/merge (451B)](evidence/PROGRESS_SAVE_MANAGER_LIFECYCLE_EXACT_RECONSTRUCTION.md) — new complete 199B native ctor and 70B Worker save submission from natural C++ scopes, plus existing strict 75B copy/107B merge game-origin confirmation; destructor already exact. 5/5 scoped strict units in one cold object.

- [Complete byte-exact ProgressMetadata checksum](evidence/PROGRESS_INTEGRITY_BYTE_EXACT.md) — corrected native uint8 return, signed x86 address comparison, full 134-byte strict replay and eight-provider dependency validation.

- [Whole archive-owner and resource-reader candidates](evidence/ARCHIVE_OWNER_RECONSTRUCTION.md)
- [Whole archive and resource production protocol](evidence/ARCHIVE_RESOURCE_EXACT_RECONSTRUCTION.md)
- [Whole compression and encryption protocol](evidence/ARCHIVE_WRITE_RECONSTRUCTION.md)
- [Archive codec, shared dictionary and allocation](evidence/EXACT_ARCHIVE_CODEC_RECONSTRUCTION.md)
- [Whole Profile construction](evidence/EXACT_PROGRESS_PROFILE_RECONSTRUCTION.md)
- [SaveManager ownership, member tasks and record merge](evidence/EXACT_PROGRESS_SAVE_MANAGER_RECONSTRUCTION.md)
- [Complete Snapshot and Metadata construction](evidence/EXACT_PROGRESS_STORAGE_RECONSTRUCTION.md)
- [Native Pbg file protocol](evidence/PBG_FILE_RECONSTRUCTION.md)
- [Pbg File allocation profile and complete factory admission](evidence/PBG_FILE_ALLOCATION_PROFILE.md)
- [Complete progress-file serialization and parsing](evidence/PROGRESS_FILE_EXACT_RECONSTRUCTION.md)
- [Complete progress loading and SaveManager destruction](evidence/PROGRESS_LOAD_LIFETIME_EXACT_RECONSTRUCTION.md)
- [Whole progress-file loading, saving and native file I/O](evidence/PROGRESS_FILE_IO_RECONSTRUCTION.md)
- [Complete progress-file parser and checksum](evidence/PROGRESS_FILE_PARSE_RECONSTRUCTION.md)
- [Whole progress-file serialization protocol](evidence/PROGRESS_WRITE_PROTOCOL_RECONSTRUCTION.md)
- [SoundInf owner and whole command dispatcher](evidence/SOUND_PROTOCOL_RECONSTRUCTION.md)

- [SoundInf positional effect request and Enemy opcode 516](evidence/SOUND_EFFECT_PAN_RECONSTRUCTION.md) — full 52-byte native pan adapter, genuine SoundInf/global and Enemy caller order, complete affected-only strict replay.

## Reference review

- [Effect and Special State reference review (REF-027)](evidence/REFERENCE_EFFECT_SPECIAL_REVIEW.md)
- [Entity opcode, adapter and fixture review](evidence/REFERENCE_ENTITY_OPCODE_REVIEW.md)
- [Exhaustive reference implementation review](REFERENCE_FUNCTION_REVIEW.md)
- [Game loading, player state and frame review](evidence/REFERENCE_GAME_LOADING_REVIEW.md)
- [Overlay, HUD, SmallScore and StageCompletion review](evidence/REFERENCE_OVERLAY_HUD_SCORE_COMPLETION_REVIEW.md)
- [REF-001: reference review and verified absorption](REFERENCE_REVIEW.md)
- [Sprite, ANM, rendering and texture review](evidence/REFERENCE_SPRITE_REVIEW.md)
- [Stage background, fog, camera and STD review](evidence/REFERENCE_STAGE_BACKGROUND_REVIEW.md)
- [REF-044: tooling, historical bridges and exhaustive review closure](REFERENCE_SUPPORT_REVIEW.md)
- [REF-026: Title batch review](evidence/REFERENCE_TITLE_REVIEW.md)

- [Enemy opcode 555 resource path and exact Bullet file getter](evidence/ENEMY_OPCODE_555_EFFECT_RECONSTRUCTION.md) — complete 20B native getter, 33 affected-only strict replays; whole root still open.

- [Glyph Text 2,227B named task/completion pointer ABI](evidence/GLYPH_TEXT_CORE2227_QUEUE_TASK_ABI_FRONTIER.md) — current 2,296B whole compiler contribution, 17/25 aligned E8 sites, 41/43 original data sites; real helper/132B capture/56B queue graph and correct destructor lifetime, original parent NONEXACT.

- [Glyph Mask 2,245B RGBA4444 live source-stride and 37-role Boss frontier](evidence/GLYPH_MASK_BOSS2245_RGBA4444_SOURCE_STRIDE_37_CALLS.md) — 37/37 original E8 target roles, all nine per-pixel/row stride getter calls, four real folded array indexes; maintained 2,128B/561-i386 NONEXACT, 292/1,960 ordinary overlap bytes, 7/37 physical E8 and 4/5 data relocations aligned, 819 aggregate E8 offset delta, 24/24 scoped exact helper replays.

- [CORE/RECON-1116 — exact 21B Animation alpha and 19B Vector3 field readers](evidence/ANIMATION_FIELD_READ_LEAVES_21_19_STRICT_EXACT.md) — entire original 21/21B and 19/19B with real 4KB/9KB caller E8 evidence, zero PE/COFF relocations; +40 disjoint game-authored native bytes and 2/2 one-source scoped replay.

- [Card spell-start 1,896B full 62-E8 /26-data original role graph](evidence/CARD_START1896_FULL_CALL_DATA_ROLES_FRONTIER.md) — independent true file getters and seven stage-table reloads, authentic PMR-string destructor lifetime, current full 1,848B nonexact source, affected exact Card/HUD children preserved.

- [Card bit-8 getter 23B whole strict exact](evidence/CARD_FLAG8_GETTER23_STRICT_EXACT.md) — 6 original physical E8 caller sites, actual Card flags offset, 23/23 original bytes, independent exact child of 875B Card/6073B battle Bosses.

- [Card periodic-update 875B Boss plus 32B HUD leaf full strict exact](evidence/CARD_TICK_BOSS875_AND_UI32_STRICT_EXACT.md) — 28 native E8/8 PE data roles, 731 ordinary bytes, genuine Card/Timer/Enemy/Player dependencies and 0.05f interpolation. 907 newly accepted authored `.text` bytes.

- [Card 121B FunctionChain registration and two 13B typed callback bridges whole strict exact](evidence/CARD_REGISTRATION121_CALLBACK_BRIDGES13_STRICT_EXACT.md) — original PE callback pointer anchors and real Session/Context, six E8 + three PE HIGHLOW, 147 new authored bytes, 6/6 scoped replay.

- [Card 121B registration and two 13B update/draw callbacks whole strict exact](evidence/CARD_REGISTRATION121_CALLBACK_BRIDGES13_STRICT_EXACT.md) — original 6 E8/3 HIGHLOW owner, two real 13B bridges, 6/6 affected exact units, +147 new authored bytes.

- [Card Draw Boss 797B plus three AsciiInf state setters 25B each strict exact](evidence/CARD_DRAW_BOSS797_AND_ASCII_SETTERS75_STRICT_EXACT.md) — native 30 E8, 28 HIGHLOW, 565/565 ordinary bytes and 4/4 scoped replay, +872 authored original bytes.

- [Card clock 645B Boss and 37B callback whole exact](evidence/CARD_CLOCK_BOSS645_CALLBACK37_STRICT_EXACT.md) — all 14 E8/12 HIGHLOW original roles, 541 ordinary bytes, native FWAIT via exception-aware MSVC conversion, 2/2 scoped replay and 682 newly credited original bytes.

- [Card time archive 38B/41B selectors strict exact; 20B record-index helper exact but authorship unresolved](evidence/CARD_TIME_ARCHIVE_ACCESSORS_38_41_NATIVE_EXACT.md) — genuine 645B parent dependency, original indexed-array roles, 3/3 scoped replay, 79 new game-authored bytes and no 22B folded duplicate credit.

- [WindowState 1,819B screen layout and eleven setters strict exact](evidence/WINDOW_LAYOUT_RECONSTRUCTION.md) — display-mode scale selection, desktop-aspect and half-step viewport snapping, 640x480/384x448 placement; `/fp:strict` keeps the unfolded float placement constants; +2,088 authored bytes.

- [Window creation, window procedure and Graphics startup predicates strict exact](evidence/WINDOW_CREATION_PROCEDURE_RECONSTRUCTION.md) — "BASE" class/three window styles, split message switch with tables, orphan `break` dead jumps, `case 5: default:` table; +2,154 authored bytes.

- [Graphics viewport layout, view offset and startup predicates strict exact](evidence/GRAPHICS_VIEWPORT_LAYOUT_RECONSTRUCTION.md) — six ViewportState records, unsigned-to-float clip bounds, operand order of offset sums; +5,778 authored bytes.

- [AnimationPoolOwner draw-chain callbacks strict exact](evidence/ANIMATION_POOL_DRAW_CALLBACKS_RECONSTRUCTION.md) — 51 registered renderer-group callbacks and the +0x6C0 view reset; +875 authored bytes.

- [Graphics frame chain registration, start-up and frame clears strict exact](evidence/GRAPHICS_FRAME_CHAIN_RECONSTRUCTION.md) — original TU `game/mother.cpp`; D3D9 clear/target callbacks, version data load, seeded random streams; +2,373 authored bytes. EXACT-006 adds the 2,307B world compositor and four surface passes (+3,201 bytes).

- [Graphics scene transitions and update node strict exact](evidence/GRAPHICS_SCENE_TRANSITIONS_RECONSTRUCTION.md) — 1,402B scene state machine with lock guard, shared quit label and fall-through cases, scene release and per-frame update; +1,873 authored bytes. EXACT-008 adds surface-target setup and process shutdown (+1,318 bytes).

- [Laser extended-command steppers strict exact](evidence/LASER_COMMAND_STEPPERS_RECONSTRUCTION.md) — command-array constructor and Line/Curve commands 1/10/2/3 ported from the matched Bullet steppers; +2,557 authored bytes.

- [WindowState original 346B clock whole strict exact](evidence/WINDOW_SECONDS_CLOCK346_STRICT_EXACT.md) — QPC/timeGetTime, original unsigned DWORD correction table and shared real elapsed stack lifetime; 8 E8/19 HIGHLOW anchored native roles, source-scoped 1/1, +346 game bytes.

- [Window/Frame clock dispatch 32B whole strict exact](evidence/WINDOW_FRAME_CLOCK_DISPATCH32_STRICT_EXACT.md) — two original E8 and two HIGHLOW native sites, genuine 437B device frame callee and exact 37B Card clock callback, scoped 1/1 cold replay.

- [Window device frame-rate Boss 437B whole strict exact](evidence/WINDOW_FRAME_DEVICE_CLOCK437_STRICT_EXACT.md) — real frame interval/FPS limits, 0/2^32 correction table, 2 E8/14 HIGHLOW roles and all 373 ordinary bytes; 2/2 source-scoped replay with existing 32B Window dispatch.

- [Window frame pipeline 113B whole exact](evidence/WINDOW_FRAME_PIPELINE113_STRICT_EXACT.md) — real 8B time pair, 64-bit value and breakdown owner fields, original three E8 and 101 ordinary bytes; /GS- and no /sdl restore native cookie-free 34 instructions, 3/3 source-scoped replay.

- [Window time conversion 46B/42B/21B whole source-exact leaves](evidence/WINDOW_FRAME_TIME_LEAVES109_NATIVE_EXACT.md) — genuine nested pair temporaries, original emitted NOP, 7 native E8 and 109/109 ordinary bytes, scope-only 6/6 replay; library/game authorship unproven and uncredited.

- [Window active RepeatCounter 31B whole strict exact](evidence/WINDOW_ACTIVE_REPEAT31_STRICT_EXACT.md) — native 12B stride and original +0x2100/+0x2104 fields, 14 original 884B scheduler calls, source-scoped 1/1 exact, +31 authored game bytes.

- [Window frame scheduler 884B complete source nonexact frontier](evidence/WINDOW_FRAME_SCHEDULER884_FULL_SOURCE_FRONTIER.md) — full 890B candidate, original 32/32 E8 callee and 21/21 PE data targets in original order, 12/32 E8 and 6/21 data physical sites; independent original-only proof, zero new exact parent bytes.

- [Window scene/snapshot 574B complete typed nonexact source frontier](evidence/WINDOW_SNAPSHOT_SCENE574_FULL_SOURCE_FRONTIER.md) — real screenshot path/filename and third input-pointer byte offset, full source 551B, 20 E8 +12 PE HIGHLOW target roles in native order, 1/20 and 3/12 physical sites. Independent full original-proof verifier, no new exact parent credit.

- [Window screenshot pending Renderer 88B whole strict exact](evidence/WINDOW_CAPTURE_PENDING88_STRICT_EXACT.md) — native four real 40B surface copy records at Renderer+0x18, true E8 at +0x3E to previously exact 439B D3D9 blitter, source 84/84 ordinary bytes, one source-local 1/1 exact unit and +88 distinct game bytes.

- [Window Present/Reset 164B whole strict exact](evidence/WINDOW_PRESENT_NO_WAIT164_STRICT_EXACT.md) — original nine E8 and eight HIGHLOW physical locations/targets, entire 96/96 ordinary bytes, real IDirect3DDevice9 Present/Reset device lifetimes and original MSVC NOP from C++ scoped source. One distinct game-authored original exact 164B head, 1/1 local replay.

- [Window paced 385B D3D9 Present Boss whole strict exact](evidence/WINDOW_PACED_PRESENT385_STRICT_EXACT.md) — first complete natural C++ MSVC source compiles to 385/385 original bytes, 94-i386, original 1/60 pacing/Sleep and genuine Present/Reset recovery, all 12 E8 +17 HIGHLOW native physical sites and 269/269 ordinary bytes, one new authored head and 1/1 local replay.

- [Window screenshot scene Boss 574B whole strict exact](evidence/WINDOW_SNAPSHOT_SCENE574_STRICT_EXACT.md) — original 132 i386, native 20 E8/12 HIGHLOW physical positions/destinations, all 446 ordinary bytes. Real screenshot input short circuit, c_str locals, WindowState base+0x89 COFF addend, 574/574 localized replay. Adds one authored game head /574B.

- [Window frame scheduler 884B real D3D9 raster-status frontier](evidence/WINDOW_FRAME_SCHEDULER884_FULL_SOURCE_FRONTIER.md) — native 884B/239i original, maintained 866B/236i C++ candidate with actual D3DRASTER_STATUS and IDirect3DDevice9 GetRasterStatus/Present/Reset methods. All 32 E8/21 data target roles in original sequence, 13/32 E8 and 7/21 HIGHLOW physical sites, 367 positional ordinary bytes; NONEXACT. Its 574B screenshot child is separately whole exact.

- [Window frame controller Boss 433B whole strict exact](evidence/WINDOW_FRAME_CONTROLLER_BOSS433_STRICT_EXACT.md) — 110 original i386, FunctionChain real update/draw, native D3D9 BeginScene/SetTexture/EndScene, 32-bit render alpha, 15/15 E8 +18/18 HIGHLOW physical targets and 301/301 ordinary bytes; one distinct authored head/433B, local 1/1 replay.

- [Window no-wait frame controller Boss 583B strict exact](evidence/WINDOW_FRAME_NO_WAIT_BOSS583_STRICT_EXACT.md) — original 138 i386, real backwards-clock sync, 1ms threshold Sleep, FunctionChain and D3D9 scene with whole-exact 164B Presenter, 16/16 original E8 +20/20 PE HIGHLOW native locations and 439/439 ordinary bytes; 1/1 new exact unit /five bounded Window-header consumers, +583 distinct authored game bytes.

- [Window paced frame controller Boss 370B whole strict exact](evidence/WINDOW_FRAME_PACED_BOSS370_STRICT_EXACT.md) — original 97 i386 and literal-true guard, 15 E8/15 PE data original physical sites, 250/250 ordinary bytes, real FunctionChain and D3D9 scene with existing strict 385B paced Presenter. New authored 370B with one local source cold replay; six affected exact Window header consumers also replayed one unit each.

- [Window paced frame controller Boss 370B strict whole-native exact](evidence/WINDOW_FRAME_PACED_BOSS370_STRICT_EXACT.md) — original 97 i386, 15/15 E8 and 15/15 PE HIGHLOW physical relocations with native targets, 250/250 ordinary bytes; true gated scene, FunctionChain and real D3D9 SetTexture, existing 385B Presenter, bounded source cold replay and six exact header consumers; one distinct new 370B authored original head.

- [Graphics viewport clip switch 284B whole strict exact](evidence/GRAPHICS_VIEWPORT_CLIP284_STRICT_EXACT.md) — native 67 x86, Graphics+0x278 ViewportState stride0x16C, D3D9 SetViewport, unadjusted+0xE0 and adjusted+0x104 views, 2 native E8 /4 HIGHLOW and all 260 ordinary bytes; 1/1 scoped replay, one unique original 284B head distinct from sibling 280B.

- [Graphics frame Worker cleanup 53B whole strict exact](evidence/GRAPHICS_WORKER_CLOSE53_STRICT_EXACT.md) — real Graphics+0xD90 Worker close/detach then join, original SyncCloseSubThread message, 3/3 native E8 and one HIGHLOW physical target plus 37/37 ordinary bytes; 1/1 source-local replay and +53 distinct authored game bytes.

- [Graphics D3D9 matrix stage 194B whole strict exact](evidence/GRAPHICS_PREPARE_DEVICE194_STRICT_EXACT.md) — native 55 instructions, original 3/3 E8 and 7/7 PE HIGHLOW physical sites/targets and 154/154 ordinary bytes, real process-global device via 0x005C4D40, View/Projection SetTransform and original renderer first point; one exact source-local unit, +194 distinct game bytes.

- [Graphics camera matrix Boss 846B original strict exact](evidence/GRAPHICS_CAMERA_MATRIX_BOSS846_STRICT_EXACT.md) — genuine Vector3 eye/target/up, 32-bit unsigned dimensions lowered through true native 0/2^32 conversion table, D3DX9 LookAtLH and PerspectiveFovLH imports, 7/7 E8+20/20 PE HIGHLOW physical sites, 738/738 ordinary bytes and whole 846/846B strict source replay; +846 distinct game-authored original bytes.

- [Graphics camera tangent 35B source exact, origin held review](evidence/GRAPHICS_CAMERA_TAN_ADAPTER35_SOURCE_EXACT_ORIGIN_REVIEW.md) — corrected `_tan` at 0x00550000, complete 35/35B strict replay with correct external symbol; unknown wrapper origin and no authored credit. The earlier sqrt binding was wrong despite ordinary-byte agreement.

- [Window frame scheduler Boss 884B whole strict original exact](evidence/WINDOW_FRAME_SCHEDULER_BOSS884_STRICT_EXACT.md) — 239 x86 instructions, 32/32 original E8 plus 21/21 native PE HIGHLOW physical sites and targets, 672/672 ordinary original bytes; real D3D9 raster ScanLine/InVBlank loop, scoped device Reset and WinMM pacing, original locked SHA and 1/1 source-cold replay, +884 distinct game-authored native bytes.

- [Graphics D3D9 resource release 136B whole strict exact](evidence/GRAPHICS_D3D_RESOURCE_RELEASE136_STRICT_EXACT.md) — genuine Graphics global +0x19C/+0x1A0/+0x1A4 IUnknown COM Release and nulling, native 35 x86, 13 PE HIGHLOW source relocations with real symbol base/addends, 84 ordinary bytes; 136/136B source-only 1/1 cold replay and +136 game-authored original bytes.

- [Window D3D9 reset-state initializer](evidence/WINDOW_DEVICE_RESET_STATES_BOSS1954_FULL_SOURCE_FRONTIER.md#exact-closure) — complete 1,954-byte body and 92 relocations; scoped float fog arguments restore the native GS frame.

- [Five Renderer D3D9 reset hooks](evidence/RENDERER_DEVICE_RESET_HOOKS108_STRICT_EXACT.md) — four 21-byte setters and one 24-byte setter match independently of the parent.

- [ASCII text renderer typed unsigned-length source frontier](evidence/ASCII_TEXT_RENDER578_NATIVE_FRONTIER.md) — CORE/RECON-1182 resolves the original 16B 0x56CDD0 correction table and verifies the 574B natural-C++ candidate against all native call/data roles.
- [ASCII text conversion controls and call-role validation](evidence/ASCII_TEXT_RENDER578_CONVERSION_CONTROLS.md) — four bounded conversion/strict-FP controls retain the native frontier; a reproduced foreign-callee false pass is fixed with complete symbol-prefix checks. Public native replay scope zero.
- [Exact Line Laser extended-command dispatcher](evidence/LASER_LINE_COMMAND_DISPATCH_RECONSTRUCTION.md) — complete 3,706B body, 3,818B switch contribution, separately anchored 55B EH code and 44B metadata; allocator local, legacy move, comparison order and single-bit assignment restore the original compiler frame.

- [Curve Laser path equations and linked nodes](evidence/LASER_CURVE_PATH_EQUATION_RECONSTRUCTION.md) — complete append, allocator and motion evaluator; literal-expression compiler investigation.

- [LaserCurveInf::slot_08 natural C++ reconstruction frontier](evidence/LASER_CURVE_SLOT08_RECONSTRUCTION.md) — complete dispatch audit, compiler structural comparison, relocation and EH-tail ownership still open.

- [Japanese text cache and asynchronous atlas submission](evidence/JAPANESE_TEXT_CACHE_RECONSTRUCTION.md) — typed extent ABI, complete cache and callback, independently verified literals and EH, and bounded outer callable support.

- [ASCII per-character rendering](evidence/ASCII_GLYPH_RENDER_RECONSTRUCTION.md) — complete original 5639-byte renderer, four switch tables, shared geometry setters, font constants and EH-enabled PMR support.

- [Replay frame callbacks](evidence/REPLAY_FRAME_CALLBACKS.md) — playback and recording roots, input-lane history, chunk rollover and typed clock getter.
- [Replay result transition](evidence/REPLAY_RESULT_TRANSITION.md) — exact result-menu entry, panel blit, animation visibility and music-pause support.
- [Player replay state restoration](evidence/PLAYER_REPLAY_STATE.md) — fixed coordinates, focus, and all 33 history points.
- [Replay activation and input chunk lifetime](evidence/REPLAY_ACTIVATION.md) — complete activation/deactivation, stage restore and detached chunk retirement.
- [Player resource initialization](evidence/PLAYER_RESOURCE_INITIALIZE.md) — exact 1,620-byte initializer, filename unwind, feedback and context selection.
- [Replay playback slot lifetime](evidence/REPLAY_STAGE_LIFETIME.md) — real intrusive node construction and destruction.
- [ReplayInf native task lifetime](evidence/REPLAY_TASK_LIFETIME.md) — complete construction, retirement, factories, derived RTTI and unwind.
- [Trophy resource initialization](evidence/TROPHY_RESOURCE_INITIALIZE.md) — exact parser, message array allocation, and independent unwind contributions; natural nonexact encoder.
- [Wonder Stone announcement](evidence/STONE_ENEMY_ANNOUNCEMENT.md) — exact appearance text, color and four-pass interpolation.
- [Pause and result drawing](evidence/PAUSE_RESULT_DRAW.md) — complete native result dispatch, ranking, replay rows and name-entry keyboard.
- [Pause result preparation](evidence/PAUSE_RESULT_PREPARATION.md) — ranking insertion, practice best score, stage setters and music resume.
- [Pause result transitions](evidence/PAUSE_RESULT_TRANSITIONS.md) — exact entry/exit, dialogue restoration, music time and sprite capture.
- [PauseInf native task lifetime](evidence/PAUSE_TASK_LIFETIME.md) — concrete owner, callback registration, factories, RTTI and cleanup.
- [Music room resource parser](evidence/TITLE_MUSIC_COMMENTS.md) — exact PMR parser, worker return ABI and unwind.
- [PlayerInf native task lifetime](evidence/PLAYER_TASK_LIFETIME.md) — exact destructor, activation, factories, native class identity and scoped consumer migration.
- [Animation sprite crop](evidence/ANIMATION_SPRITE_CROP.md) — complete native UV, matrix and rectangle update.
- [Stone line effects](evidence/EFFECT_LINE_STONE.md) — native line callback construction, update, initialization and drawing.
- [Short line effects](evidence/EFFECT_SHORT_LINE.md) — exact two native short-line classes and their trajectory/alpha logic.
- [Stone attack state](evidence/STONE_ATTACK_STATE.md) — native pattern accessors and cumulative stone counters.
- [Stone attack initialization and EnemyInf lifetime](evidence/STONE_ATTACK_INITIALIZE.md) — complete native boss, closure ABI, script bank, lifetime and direct caller migration.

- [Stone gauge line effect](evidence/EFFECT_STONE_GAUGE_LINE.md): complete 993-byte update, configuration, draw, factory and math leaves.
- [Item drawing](evidence/ITEM_DRAW_RECONSTRUCTION.md) — exact draw member, both pass gates and iterator unwind.
- [Title background mesh](evidence/TITLE_BACKGROUND_MESH.md) — native mesh setup, packed color and callback.
- [Title task lifetime](evidence/TITLE_TASK_LIFETIME.md) — native global owner, construction, destruction, startup worker, RTTI, and scene creation.
- [Front transition retirement](evidence/FRONT_TRANSITION_RETIREMENT.md) — complete dialogue, message, animation and boss-panel cleanup.
- [Enemy controller frame](evidence/ENEMY_CONTROLLER_FRAME.md) — native frame logic and three complete leaf contributions.
- [Enemy controller startup](evidence/ENEMY_CONTROLLER_STARTUP.md) — native registration, gates, draw and ECL loader allocation.
- [Enemy controller lifetime](evidence/ENEMY_CONTROLLER_LIFETIME.md) — native global owner, cache cleanup, loader release and exact allocation.
- [PlayerShot initialization source](evidence/PLAYER_SHOT_INITIALIZATION_SOURCE.md) — complete maintained initializer and three independently located callback table prefixes.
- [ECL include resources](evidence/ECL_INCLUDE_RESOURCES.md) — ANIM/ECLI parser, renderer filename search and controller slot publication.

- [Green second-variant stone phase routines](evidence/STONE_GREEN_SECOND_PHASE.md)
- [Shared stone weapon behavior](evidence/WEAPON_BASE_BEHAVIOR.md) — native phase duration, base virtual members and shooting gates.
- [Green second-variant stone lifetime](evidence/STONE_GREEN_SECOND_LIFETIME.md) — native constructors, allocation, factories, shared virtual behavior and both derived vtables.
- [Green first-variant stone lifetime and phase](evidence/STONE_GREEN_FIRST_PHASE.md) — both native factories, option movement and strict-floating-point phase update.
- [Blue second-variant stone lifetime and phase](evidence/STONE_BLUE_SECOND_PHASE.md) — native concrete owners, factory, phase starts and shared update.
- [Blue stone option motion](evidence/STONE_BLUE_OPTION_MOTION.md) — both 421-byte orbit updates and angle setter.
- [Blue first-variant stone lifetime and phase](evidence/STONE_BLUE_FIRST_PHASE.md) — both factories, phase update, option installers and derived vtables.
- [Red stone concrete weapons](evidence/STONE_RED_LIFETIME.md) — all four factories, passive behavior, shared timed phases and derived vtables.
- [Yellow first-variant option effects](evidence/STONE_YELLOW_FIRST_OPTIONS.md) — both 659-byte option update routines and primary option accessor.
- [Yellow first-variant stone lifetime](evidence/STONE_YELLOW_FIRST_LIFETIME.md) — factories, phase start/update/exit, callback, Timer subtraction and derived vtables.
- [Yellow second-variant behavior](evidence/STONE_YELLOW_SECOND_BEHAVIOR.md) — phase and option activation, firing, resets and independent handle identities.
- [Yellow second-variant native lifetime](evidence/STONE_YELLOW_SECOND_LIFETIME.md) — both factories, native concrete types and callback provider migration.
- [Native StoneBaseInf identity](evidence/STONE_BASE_NATIVE_IDENTITY.md) — complete base and sixteen derived RTTI/vtables, 18 factory pointers and scoped owner migration.
- [Effect task startup](evidence/EFFECT_TASK_STARTUP.md) — resource loading, context publication, callback registration, readiness and factory.
- [Replay stage initialization](evidence/REPLAY_BEGIN_STAGE.md) — recording snapshots and playback RNG restoration.
- [Player hit entry](evidence/PLAYER_HIT_ENTRY.md) — enemy/card notifications, phase-dependent hit handling and player state publication.
- [Graphics load transitions](evidence/GRAPHICS_LOAD_TRANSITIONS.md) — success/failure animation retirement and clock-scaled music fade.
- [Native EffectInf owner](evidence/EFFECT_NATIVE_OWNER.md) — global task class, full RTTI and preserved direct consumers.
- [Front destruction](evidence/FRONT_DESTRUCTION.md) — native resource retirement, callbacks and immediate stone menu cleanup.
- [FPS task lifetime and display](evidence/FPS_TASK_LIFETIME.md) — native clock owner, factory, draw callback and float text formatting.
- [Card destruction](evidence/CARD_DESTRUCTION.md) — native handle retirement, callbacks and exception cleanup.
- [Dominant stone class](evidence/STONE_ENEMY_DOMINANT_CLASS.md) — active record and four-way charge selection.
- [Effect script table](evidence/EFFECT_SCRIPT_TABLE.md) — full native writable factory bank and unified callback ABI.
- [ASCII frame update](evidence/ASCII_FRAME_UPDATE_EXACT.md) — text compaction, native frame hook, pending tasks and owned EH.

- [Native File buffer reader](evidence/PBG_FILE_READ_BUFFER.md) — complete 248-byte buffer allocation, virtual read/seek and cleanup.

- [Script stack frame entry](evidence/SCRIPT_STACK_ENTER_FRAME.md) — native frame reservation and overflow handling.

- [Sound channel resume](evidence/SOUND_CHANNEL_RESUME.md) — complete result-menu channel restoration.

- [Enemy context selection](evidence/ENEMY_CONTEXT_SELECTION.md) — native outer and embedded context bindings.

- [Native Ryu arithmetic helpers](evidence/STL_RYU_FORMAT_HELPERS.md) — two complete large library routines and their arithmetic helpers.

- [Stone controller creation](evidence/STONE_CONTROLLER_CREATION.md) — exact startup publication and native value initialization.
- [Initial Front animation load](evidence/FRONT_ANIMATION_PRELOAD.md) — complete resource load and readiness protocol.

- [AnimationHandle previous-file sprite operation](evidence/ANIMATION_HANDLE_PREVIOUS_FILE_SPRITE.md) — 69-byte complete member and typed Card result HUD consumers.

- [Screen task destruction](evidence/SCREEN_DESTRUCTION.md) — derived destructor and compiler deleting wrapper.

- [Animation Y properties](evidence/ANIMATION_Y_PROPERTIES_EXACT.md) — complete ordinary COFF comparisons for the rotation, scale and forwarding members.

- [Archive catalog lifetime](evidence/ARCHIVE_CATALOG_LIFETIME.md) — native array allocation/release, entry and owner destruction, and catalog traversal.

- [Game loading leaves](evidence/GAME_LOADING_LEAVES.md) — native delay predicate and flag assignment.

- [EnemyInf allocation](evidence/ENEMY_INF_ALLOCATION.md) — native scalar factory from the shared template.

- [Session practice spell](evidence/SESSION_PRACTICE_SPELL.md) — native clamped assignment and mode transition.

- [Shared Stone option positions](evidence/STONE_OPTION_OFFSET_EXACT.md) — both complete folded position switches.

- [Shared HUD resource lifetime](evidence/FRONT_HUD_RESOURCE_LIFETIME.md) — front loading, native resource worker and shutdown.

- [Animation scalar release](evidence/ANIMATION_SCALAR_RELEASE.md) — native scalar allocator retirement and generated destructor chain.

- [Stage draw tint owner](evidence/STAGE_DRAW_TINT_OWNER.md) — typed renderer tint state and preserved full early-pass candidate.

- [Player special-state bridges](evidence/PLAYER_SPECIAL_STATE_BRIDGES.md) — native special-state transition, shot controller and bullet cooldown.

- [Dialogue typed allocation](evidence/DIALOGUE_TYPED_ALLOCATION.md) — native shared allocator and complete constructor-failure cleanup.

- [AnimationHandle visibility owner](evidence/ANIMATION_HANDLE_VISIBILITY_OWNER.md) — real handle members across Enemy, HUD, Pause and Stone callers.

- [Window capture queue](evidence/WINDOW_CAPTURE_QUEUE_EXACT.md) — complete native first-free-slot command publication.

- [Ending scene owner](evidence/ENDING_SCENE_OWNER.md) — typed scene global, completion predicate and real consumers.

- [Remaining CRT/STL archive origins](evidence/ORIGIN_CRT_REMAINING_ARCHIVE_REVIEW.md) — complete installed-library contribution review.

- [Complete MSVC SDK provider origin review](evidence/ORIGIN_STL_COMPLETE_PROVIDER_REVIEW.md) — typed call graph and whole-function library fingerprints.

- [Complete SDK provider tails and dependencies](evidence/ORIGIN_STL_COMPLETE_PROVIDER_TAIL_REVIEW.md) — whole switch contributions and rooted library dependencies.

- [Remaining matched gameplay origins](evidence/ORIGIN_GAMEPLAY_REMAINING_MATCHED_REVIEW.md) — original game caller evidence and scoped strict replay.

- [CRT archive owned tails](evidence/ORIGIN_CRT_ARCHIVE_TAILS_REVIEW.md) — complete library switch and exception contributions.

- [Out-of-line format implementation origins](evidence/ORIGIN_STL_FORMAT_OUT_OF_LINE_REVIEW.md) — full floating-format, visitor and SDK dependency contributions.

- [Out-of-line game provider dependencies](evidence/ORIGIN_STL_OUT_OF_LINE_GAME_PROVIDERS_REVIEW.md) — Worker, Enemy, glyph and Stone SDK origins.

- [CRT forwarding and guarded-call origins](evidence/ORIGIN_CRT_SEH_AND_FORWARDERS_REVIEW.md) — complete array lifetime, locale, time and startup contributions.

- [Rooted SDK leaf closure](evidence/ORIGIN_STL_ROOTED_LEAF_CLOSURE_REVIEW.md) — typed complete-provider dependency traversal.

- [Typed gameplay leaf origins](evidence/ORIGIN_GAMEPLAY_TYPED_LEAF_REVIEW.md) — game call and RTTI-slot evidence for existing strict units.

- [CRT conversion partitions](evidence/ORIGIN_CRT_CONVERSION_PARTITIONS_REVIEW.md) — corrected overlapping floating conversion and wide input dispatch.

- [Remaining typed STL and CRT owners](evidence/ORIGIN_STL_REMAINING_TYPED_OWNERS_REVIEW.md): complete SDK contributions and original error-category RTTI slots.

- [Game operations and DirectX identity](evidence/ORIGIN_GAME_OPERATIONS_AND_D3DX_IDENTITY_REVIEW.md) — actual SDK matrix definition and native game callback evidence.

- [SDK math, queue and thread origins](evidence/ORIGIN_STL_MATH_QUEUE_THREAD_REVIEW.md) — typed header math and actual container/thread providers.

- [Game position and range leaves](evidence/ORIGIN_GAME_POSITION_AND_RANGE_LEAVES.md) — native game accessors and sentinel protocol.

- [CP932 format codec origins](evidence/ORIGIN_STL_CP932_FORMAT_CODEC_REVIEW.md) — native legacy multibyte prefix measurement and codec initialization.

- [Compiler memberwise lifetime contributions](evidence/ORIGIN_COMPILER_MEMBERWISE_LIFETIME_REVIEW.md) — actual implicit/defaulted copy, move and destruction bodies.

- [Game lambda invokers](evidence/ORIGIN_COMPILER_GAME_LAMBDA_INVOKERS_REVIEW.md) — complete native compiler callback conversion contributions.

- [Game allocator and initialization policy](evidence/ORIGIN_GAME_ALLOCATOR_AND_VALUE_POLICY_REVIEW.md) — actual project allocator and game-specific state defaults.

- [Residual SDK container and format origins](evidence/ORIGIN_STL_RESIDUAL_CONTAINER_FORMAT_REVIEW.md) — typed native callers, full boundaries and residual SDK differences.

- [Glyph queue static lifetime](evidence/GLYPH_QUEUE_STATIC_LIFETIME.md) — actual global PMR list and full sentinel/cleanup contributions.

- [Diagnostic log static lifetime](evidence/DIAGNOSTIC_LOG_STATIC_LIFETIME.md) — real process log definition and original constructor/exit chain.

- [SDK sample and chrono/guard origins](evidence/ORIGIN_SDK_SAMPLE_CHRONO_AND_GUARD_REVIEW.md) — independent SDK source lineage and complete provider controls.

- [Game defaults and member lifetimes](evidence/ORIGIN_GAME_DEFAULT_POLICY_AND_MEMBER_LIFETIME_REVIEW.md) — original state initialization policy and mechanical special members.

- [ECL cache static lifetime](evidence/ECL_CACHE_STATIC_LIFETIME.md) — actual global PMR file cache construction and retirement.

- [Capture lifetimes and BulletCommand vector origins](evidence/ORIGIN_CAPTURE_LIFETIME_AND_BULLET_VECTOR_REVIEW.md) — original lambda RTTI, complete memberwise lifetimes and typed SDK operations.

- [Fixed-array accessors](evidence/ORIGIN_FIXED_ARRAY_ACCESSORS_REVIEW.md) — real SDK array dimensions and iterator call roles.

- [Residual member and vector guard lifetimes](evidence/ORIGIN_RESIDUAL_MEMBER_AND_GUARD_LIFETIME.md) — original base RTTI, captures and reserve exception graph.

- [Typed array aliases and glyph insertion](evidence/ORIGIN_TYPED_ARRAY_ALIAS_AND_GLYPH_INSERTION.md) — actual byte-array owner, folded array access, closure and vector insertion origins.

- [Scene defaults and SDK forwarders](evidence/ORIGIN_SCENE_DEFAULT_AND_SDK_FORWARDERS.md) — verified original scene default and Stone slots, actual SDK math and stream position.

- [Remaining member wrappers](evidence/ORIGIN_RESIDUAL_MEMBER_WRAPPERS_REVIEW.md) — actual arrays, shared ownership, erased callables and frame-base initialization.

- [Game zero-default construction](evidence/ORIGIN_GAME_ZERO_DEFAULT_CONSTRUCTION_REVIEW.md) — explicit native initialization and actual default-construction parent witnesses.

- [Actual system-clock pipeline](evidence/ORIGIN_SYSTEM_CLOCK_PIPELINE_REVIEW.md) — original SDK time types, corrected authored attribution and complete game caller migration.

- [Remaining CRT transcendental regions](evidence/ORIGIN_CRT_REMAINING_TRIG_DISPATCH_REGIONS.md) — complete original archive sections, dispatch table and shared return boundaries.

- [Proved game roles of folded entries](evidence/ORIGIN_PROVEN_GAME_FOLDED_ROLES_REVIEW.md) — separate actual game and SDK witnesses, one physical credit.

- [Final proved game folded roles](evidence/ORIGIN_FINAL_GAME_FOLDED_ROLES_REVIEW.md) — independently matched game and SDK roles, one physical credit.

- [Final shared allocator and capture lifetimes](evidence/ORIGIN_FINAL_SHARED_LIFETIME_ROLES_REVIEW.md) — real allocator conversion, mechanical captures and remaining ambiguous identity.

- [ECL interpolation frame default](evidence/ECL_INTERPOLATION_FRAME_DEFAULT_EXACT.md) — real member initializer, 44-byte constructor, complete header-dependent replay.

- [Title replay array end correction](evidence/TITLE_REPLAY_ARRAY_ORIGIN_CORRECTION.md) — actual SDK end accessor and original destructor call.

- [Actual Card progress-record owner](evidence/CARD_PROGRESS_RECORD_OWNER.md) — typed record counters, real array and four complete game callers.

- [Screen flash exact expression](evidence/SCREEN_FLASH_UPDATE_264_SOURCE_RECONSTRUCTION.md) — natural unsigned conversion and complete callback.

- [WAV chunk traversal](evidence/SOUND_WAVE_CHUNK_EXACT.md) — actual byte-header offsets and complete scanner.

- [Polygon segment array owners](evidence/POLYGON_SEGMENT_ARRAY_OWNERS.md) — actual Vector2/PackedColor/float arrays, real group array accessors and constructors; 48/48 affected exact units preserved, typed outline remains nonexact.

- [Pause cursor physical copies](evidence/PAUSE_CURSOR_PHYSICAL_COPIES.md) — same natural implementations, distinct native copy boundaries and typed call edges.

- [Actual renderer classification owner](evidence/RENDERER_CLASSIFICATION_REAL_OWNER.md) — real group lists and render state, typed callbacks and complete compiler array lifetime.

- [Actual renderer spawn owner](evidence/RENDERER_SPAWN_REAL_OWNER.md) — typed generation, group enqueue, spawn/child and detachment operations.

- [Effect callback class-key allocation recovery](evidence/EFFECT_CALLBACK_CLASS_KEY_ALLOCATION.md) — seven canonical allocator bodies and EH contributions; actual native base-class key, with all 1,640 affected canonical units replayed.

- [Actual polygon range contributions](evidence/POLYGON_REAL_RANGE_CONTRIBUTIONS.md) — 23 real SDK contributions, including 15 additional canonical units.

- [Remaining exact compiler controls](evidence/RESIDUAL_EXACT_COMPILER_CONTROLS.md) — bounded natural-expression, scalar-scope and compiler-profile counterexamples.
