# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), then the focused owner note in
[the evidence index](EVIDENCE_INDEX.md). Inspect staged, unstaged and untracked
work before continuing. Use the session's requested commit prefix,
`scripts/repo-python`, and low-priority serialized native jobs (`nice -n 15`).
Ghidra queries go through `scripts/ghidra.py`; do not use REA or IDA.

## Target and live status

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256:

`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`

The embedded title/replay label is 1.00c in this same file. See
[target provenance](TARGET_PROVENANCE.md). No playable build has been linked
or runtime-validated. Read current counts from the ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Current work and verification

- [Context player and popup lifetime](CONTEXT_PLAYER_POPUP_LIFETIME_EXACT.md):
  complete 48/48-byte slot methods and 39/27-byte indexed wrappers preserve
  hit-before-player retirement. Popup's 201/132-byte lifecycle, generated
  deletion, enable, full vtable and EH agree, including owned padding. Its
  actual TaskInfo/Animation/two-eighteen-record layout shares ScoreEntry;
  enqueue remains a ten-slot producer and its getter now uses Context.
  The three header closures select 535 old units in 153 sources; eight new
  units select 543 units in 154 providers. All 543 fresh comparisons, 45
  consumer EH graphs and complete Game/Graphics support proofs pass.
  Of the old providers, 113 retain their entire COFF contents except timestamps;
  the target and 978 unaffected products retain their hashes. Six fresh
  frontier candidates retain their complete bytes/relocations. Evidence is in
  `.analysis/gpt61-game-final-retirement/`, especially `context-replay.log`
  and the Context/popup/consumer proof logs. Next recover popup allocation,
  callback registration and its 1,326/200-byte update/draw methods. Check the
  original SmallScoreInf class tag and allocation initialization when closing
  that factory.
- [StoneEnemyController lifetime](STONE_ENEMY_CONTROLLER_LIFETIME_EXACT.md):
  Game's former HUD-named call is actual Stone controller retirement. The
  complete 186/191-byte destructor, 32-byte global wrapper, deletion/allocator
  graph and 39-byte handler/36-byte FuncInfo agree. Records retain trivial
  destruction. No shared header changes: 9/9 fresh canonical comparisons in
  two providers and full independent Stone/Game proofs pass. The target and
  1,280 unaffected products retain their hashes. Evidence is in
  `.analysis/gpt61-game-final-retirement/`.
- [Ascii transition-animation creation](ASCII_TRANSITION_ANIMATION_EXACT.md):
  complete 174-byte creation and the existing 20-byte getter agree. The
  getter now belongs to actual AsciiInf; Card and VM share its single body
  and `current_ascii`. The obsolete getter view is removed. The header and
  consumer changes select 33 old units in eight sources; one new unit selects
  34 units in nine providers. All 34 fresh canonical comparisons pass, along
  with nine complete consumer EH graphs and full Game destruction/vtable
  proof. The fresh VM retains all 39,764 candidate bytes and 719 relocation
  records after the two owner-symbol substitutions. The target and 1,264
  unaffected products retain their hashes. Evidence is in
  `.analysis/gpt61-ascii-transition/`.
- [Enemy transition retirement](ENEMY_TRANSITION_RETIREMENT_EXACT.md):
  the complete 362-byte body, 107 heads and 21 relocations agree, together
  with its full iterator EH and PMR string-vector support graph. The genuine
  EnemyHandle value constructor shares the existing 24-byte word fold.
  Its header selects 107 existing units in 27 sources; eight new units select
  115 units in 28 providers. All 115 fresh canonical comparisons pass, along
  with twelve consumer EH graphs and complete Game destruction/vtable proof.
  Twenty old objects retain their complete COFF contents except timestamps;
  the target and 1,224 unaffected products retain their hashes. Both rectangle
  candidates retain their complete bytes/relocations after fresh builds.
  Evidence is in `.analysis/gpt61-enemy-transition/`.
- [Effect lifetime and request initialization](EFFECT_LIFETIME_EXACT.md):
  complete 211/190/158-byte owner bodies, generated deletion, two arrays,
  fill graph, vtable and four shared EH graphs agree, including owned padding.
  Aggregate member defaults retain the original 106/65-byte constructor bodies
  in the real lifetime provider. The two shared headers select 111 old units
  in 20 sources; eight new units select 119 units in 21 final providers.
  All 119 fresh canonical comparisons and full independent proof pass.
  Fifteen old objects retain their entire COFF contents except timestamps;
  the target and 1,236 unaffected products retain their hashes. Fresh Particle
  and VM candidates retain their complete bytes/relocations; WeaponStone
  phase/progress remain one byte short. Rectangles do not consume these
  headers. Evidence is in `.analysis/gpt61-game-dependent-retirement/`,
  including `effect-replay.log`, `effect-canonical-proof.log` and
  `effect-frontier-consumers.log`. The STL Seek helper remains 15/24 bytes
  with no exact credit.
- [WeaponStone transition retirement](WEAPON_STONE_RETIREMENT_EXACT.md):
  the complete 103-byte method and 55-byte shared file-retirement entry agree,
  including the 22-byte array accessor and 97-byte mesh allocator fold.
  The existing file-teardown header selects five existing providers; with
  the two new providers, 7/7 fresh canonical comparisons pass. All five old
  objects retain their complete COFF contents except timestamps, including
  EH code/data. The target and 1,262 unaffected products retain their hashes.
  Evidence is in `.analysis/gpt61-game-dependent-retirement/`, including
  `weapon-replay.log` and `weapon-canonical-proof.log`.
- [Front stage-resource retirement](FRONT_STAGE_RETIREMENT_EXACT.md):
  the complete 183-byte method, 45 heads and 11 relocations agree, including
  duplicate pointer resets and the independently proved 97-byte Dialogue
  allocator fold. Only the new provider changes: 1/1 fresh canonical replay
  passes. No shared header changes; existing consumer evidence is reused.
  The target and 1,270 existing canonical products retain their hashes.
  Evidence is in `.analysis/gpt61-game-dependent-retirement/`, including
  `front-replay.log` and `front-canonical-proof.log`.
- [Sound request/channel retirement](SOUND_RETIREMENT_EXACT.md):
  complete 120/96/30-byte comparisons match GetStatus/Stop, the request sentinel
  and 90-channel loop, and queued-track clearing. Two protocol bodies add
  216 authored bytes; the setter's origin remains pending. The stop declaration
  selects 78 existing units in 31 sources; three new units select 81 units in
  32 providers. All 81 fresh canonical comparisons pass, along with complete
  23/20-byte accessor folds and the affected Game/Graphics code, vtable and
  EH data. The target and 1,206 unaffected canonical products retain their
  hashes. Rectangles do not consume this header, so their prior evidence is
  reused. Evidence is in `.analysis/gpt61-sound-retirement/`, including
  `replay.log`, `canonical-proof.log`, `game-proof.log` and `graphics-proof.log`.
- [Game destruction and Session gates](GAME_CONTROLLER_LIFETIME_EXACT.md):
  the complete 1,214-byte authored destructor and five owned padding bytes,
  generated 49-byte deletion, shared 29-byte handler/36-byte FuncInfo and three
  vtable slots agree. Four helper bodies match with origin pending. The real
  API additions and Graphics clamp routing select 433 existing units in 113
  sources; seven new units select 440 units in 114 providers. All 440 fresh
  comparisons pass, as does the final five-unit Graphics confirmation and its
  full code/table/EH proof. Complete Game proof and 21 supporting checks pass;
  both nonexact rectangle candidates retain their full bytes and relocations.
  The target and 1,040 unaffected canonical products retain their hashes.
  The old Sound profile-only staleness is resolved by the scoped fresh build.
  Evidence is in `.analysis/gpt61-game-controller-lifetime/`, including
  `replay.log`, `canonical-proof.log`, `graphics-final-replay.log`,
  `graphics-proof.log`, `support-proof.log` and `rectangle-rebuild.log`.
- [Game owner release](EXACT_GAME_CONTROLLER_RECONSTRUCTION.md#game-owner-release):
  the complete 52-byte wrapper clears the shared input latch before its null
  branch, retires the by-value owner virtually and clears its local pointer.
  Pause independently binds the latch. Graphics shares its public declaration;
  all six units in two fresh providers pass canonical replay, complete helper
  proof and full Graphics code/table/EH comparison. The target and 1,262
  unaffected canonical products retain their hashes. Evidence is in
  `.analysis/gpt61-game-controller-release/`; core destruction is the current
  lifetime checkpoint.
- [Context controller releases](CONTEXT_CONTROLLER_RELEASE_EXACT.md):
  eight owning-slot methods and eight indexed wrappers add 597 authored exact
  bytes through the shared virtual TaskInfo protocol. Scene-resource wrappers
  and Graphics now share canonical owners. The Context header closure plus
  the scene consumer selects 503 existing units in 150 sources; 16 new units
  select 519 units in 151 providers. All 519 fresh comparisons pass, along with
  independent root/helper proof, seven complete scene consumers, their full
  Graphics EH graph and 21 supporting code/data/EH checks. Both nonexact
  rectangle candidates retain their full bytes and relocations after separate
  builds. The target and 962 unaffected canonical products retain their hashes.
  Evidence is in `.analysis/gpt61-context-release/`, including `replay.log`,
  `canonical-proof.log`, `scene-consumer-proof.log`, `support-proof.log` and
  `rectangle-rebuild.log`. Public storage and finalness are unchanged.
- [Controller creation and callbacks](LASER_CONTROLLER_CREATION_EXACT.md):
  five authored entries add 530 exact bytes; the 26-byte Game draw predicate
  also matches with origin under review. Nonvirtual API additions to
  LaserParameters, Context and Game headers plus two Renderer source edits
  select 575 existing units in 190 sources; six new units select 581 units
  in 191 final providers. All 581 fresh comparisons pass. The initial run
  built one extra Game predicate output; its unit now uses the existing fresh
  GameController object and passes a separate comparison without rebuilding.
  Complete dependency/literal proof and 21 supporting code/data/EH checks
  pass. Both nonexact rectangle candidates retain their complete bytes and
  relocations after separate rebuilds. The target and 880 unaffected canonical
  products retain their hashes. Evidence is in
  `.analysis/gpt61-controller-creation/`, including `replay.log`,
  `canonical-proof.log`, `support-proof.log` and `rectangle-rebuild.log`.
  The shared 42-byte list reset still differs by one register-store byte;
  its source is tracked without an exact unit or credit.
- [Line/Infinite typed creation](LASER_LINEAR_CREATION_EXACT.md):
  joint 92-byte allocations and 88/87-byte defaulted constructors preserve
  shared preclear and value initialization. All four family creation paths
  now use the shared template; Controller and Line clone retain their full
  comparisons. The two constructors retain exact units with compiler origin.
  Captured Line/Infinite header closures and explicit consumer changes select
  64 existing units in 31 sources; two new allocations select 66 units in the
  same providers. All 66 fresh comparisons and eight supporting code/data
  proofs pass. The two nonexact rectangle candidates are separately rebuilt
  and retain their complete bytes and relocation records.
  Evidence and selections are in `.analysis/gpt61-linear-creation/`.
- [Infinite command dispatcher](LASER_INFINITE_COMMAND_DISPATCH_EXACT.md):
  complete 350-byte code and 399-byte contribution preserve all four opcodes,
  cursor/active-command gates and the separate animation continuation. Its
  one new provider passes fresh canonical replay and full code/table proof;
  no existing provider changes. Evidence is in `.analysis/gpt61-infinite-dispatch/`.
- [Line boundary reflection](LASER_LINE_BOUNDARY_REFLECTION_EXACT.md):
  the complete 1,717-byte +0x6C method preserves independent edge tests,
  creation suppression, real Type0 parameter mutation and opcode-6 completion.
  Its one new provider passes fresh complete canonical replay and independent
  code/data proof; no existing provider changes. Evidence is in
  `.analysis/gpt61-line-command6/`.
- [Line/Infinite rectangle hit-count frontier](LASER_LINEAR_RECTANGLE_HITS_FRONTIER.md):
  natural source preserves the native dual-coordinate sampling, different local
  steps, Enemy null handling and hit weights. Both remain NONEXACT, 36 bytes
  larger around nested angle normalization. C++14 reproduces the isolated call
  shape but cannot use the current PMR interfaces directly. Two fresh candidate
  providers compile; no existing exact provider changed, so replay scope is
  zero. Evidence and controls are in `.analysis/gpt61-linear-rectangle/`.
- [Line/Infinite segment cancellation](LASER_LINEAR_SEGMENT_CANCELLATION_EXACT.md):
  complete 972/742-byte splitters preserve prefix trimming, distinct child
  creation rules and Type1-to-Type0 flag transfer. The implicit Type0 copy,
  both compiler cleanup/handler contributions and their full metadata graphs
  are independently proved. Type0's shared flag view changes its captured
  include closure: 144 existing units in 61 sources, plus seven new units in
  two providers, select 151 units in 63 sources. All 151 fresh canonical
  comparisons pass; sixteen supporting code/data checks cover the affected
  dispatch, lifetime and EH graphs. Evidence and selections are in
  `.analysis/gpt61-linear-segments/`.
- [Shared family proximity](LASER_CURVE_WAIT_PROXIMITY_EXACT.md): Line,
  Infinite and Curve now define their native +0x48 override from one body.
  All three complete 272-byte emissions and ten relocations agree with the
  shared physical address; Curve remains the canonical owner. Only the one
  proximity provider changed and its fresh canonical replay passes. Evidence
  is in `.analysis/gpt61-linear-proximity/`.
- [Line/Infinite shape cancellation](LASER_LINEAR_SHAPE_CANCELLATION_EXACT.md):
  six complete polygon/ellipse/star methods preserve 16-pixel sampling,
  distinct endpoint/effect/retirement rules and one-time star radius squaring.
  Their six comparisons are included in the current header closure.
- [Base dispatch and Beam creation](LASER_BASE_DISPATCH_EXACT.md):
  all 34 method fields agree independently for Base, Curve and Beam. Base
  owns its real defaults and +0x24 detach; four derived classes own the shared
  polar method, with Line as canonical physical owner. Line +0x80 is a
  56-byte pointer-returning clone. Beam erase/setter match all 39/42 bytes;
  typed allocation/defaulted construction match 92/122 bytes. The constructor
  retains exactness with corrected compiler origin.
- [Curve creation](LASER_CURVE_CREATION_EXACT.md) and
  [Base construction](LASER_BASE_CONSTRUCTOR_RECONSTRUCTION.md) retain their
  complete comparisons. Curve initialization, path/sample processing,
  cancellation, frame methods and lifetime proofs are linked through
  [the evidence index](EVIDENCE_INDEX.md), alongside Controller/family work.
- Remaining stale providers predate this work and are disjoint from this
  checkpoint's captured include closure. The list is
  `.analysis/gpt61-laser-controller/remaining-stale-sources.txt`; earlier reasons
  are in `.analysis/gpt61-curve-session/unrelated-stale-reasons.txt`.
  Review those owners individually rather than replaying the whole graph.

## Next work

1. **Remaining family work.**
   Investigate the shared 42-byte list reset
   register-store difference using natural source; C++14 alone does not fix it.
   Resolve the rectangle hit-count compiler
   boundary documented above. Its C++14 call shape cannot directly use the
   current PMR interfaces. All four concrete allocation/constructor protocols
   are now jointly exact; continue with independent runtime-state field
   evidence rather than substituting layouts for its remaining allocator.
2. **Shared allocator compiler frontier.** Private class controls
   with a direct pointer at either runtime record +0x30 or +0x34 jointly match
   the 67-byte allocator, 118-byte constructor and 31-byte preclear helper.
   Both work, so independent field-type evidence is needed before choosing;
   public types and exact credit remain unchanged. See the runtime-state note
   and `.analysis/gpt61-runtime-preclear/`. The old integer Timer `+=`
   frontier was stale: `timer_add_integer` already compares all 33 bytes
   exactly under its existing canonical profile; its unchanged receipt and
   complete comparison were rechecked. The Base constructor is also exact.
3. **Game and mother.cpp parents.** Sound retirement is exact. Continue
   Front/Enemy/Effect/WeaponStone retirement or the Game factory at
   `0x004BEC70`. Configuration loader `0x004DC1C0` (836 bytes,
   EH and std::string/std::function locals), WinMain `0x0041E7D0` (2,537
   bytes), and frame scheduler callers of `create_surface_targets_4dbd70`
   in `0x00419xxx`.
4. **AnimationPoolOwner constructor** `0x00447E00` (2,794 bytes, EH): recover
   the full layout used by `src/AnimationPoolDestructor138.cpp`.
5. **Open large parents:** Animation Draw 5,993 bytes (candidate 5,977;
   four register-source reloads), Particle Update 2,884 (candidate 2,888),
   Player state frame 4,043 (relocation bindings). See
   [the backlog](RE_OPEN_BOSS_BACKLOG.md).
6. **Origin review:** the 35-byte deleting-destructor candidate at
   `0x00542A0F`, vtable `0x00597124`, has a retained listing in
   `.analysis/origin-boundary/runtime-542a0f/`.

## Protected products

Preserve the target, `../game_exe/`, pinned `.tools/`, this game's Wine
prefix, `ghidra-project/`, Factory runtime configuration/cache, and every
canonical object/receipt named in `config/match-units.toml`. Use
`scripts/prune-generated-artifacts.py` in dry-run mode before deleting outputs.

Retain these useful private products of open questions and current proofs:

- Curve: `.analysis/gpt61-curve-session/`, especially `accept_curve.py`,
  `accept_path.py`, `dispatch-audit.json`, the affected-source/unit selections
  and replay logs; all three canonical objects and receipts under
  `build/gpt61-curve-session/` named by the match manifest.
- Curve initialization: `.analysis/gpt61-curve-init/` and canonical
  `build/gpt61-curve-init/{Assign,Initialize,Callback}.obj` with their receipts.
- Curve samples: `.analysis/gpt61-curve-rebuild/` and canonical
  `build/gpt61-curve-rebuild/Rebuild.obj` with its receipt.
- Line initialization: `.analysis/gpt61-line-init/` and canonical
  `build/gpt61-line-init/Initialize.obj` with its receipt.
- Infinite initialization: `.analysis/gpt61-infinite-init/` and canonical
  `build/gpt61-infinite-init/Initialize.obj` with its receipt.
- Infinite advance: `.analysis/gpt61-infinite-rebuild/` and canonical
  `build/gpt61-infinite-rebuild/Advance.obj` with its receipt.
- Line advance: `.analysis/gpt61-line-advance/` and canonical
  `build/gpt61-line-advance/Advance.obj` with its receipt.
- Parameter flag views: `.analysis/gpt61-laser-param-flags/`; the canonical
  object/receipt are the existing `build/gpt61-player-state-canonical/LaserParameters.obj`
  and its adjacent receipt.
- Hit records: `.analysis/gpt61-laser-runtime/` and canonical
  `build/gpt61-laser-runtime/{Runtime,Curve,Infinite,Line}.obj` with receipts.
- Laser collision consumers: `.analysis/gpt61-laser-hit-consumers/` and
  `build/gpt61-laser-hit-consumers/{Curve,Infinite,Line}.obj` with receipts.
- Laser update parents: `.analysis/gpt61-laser-update/` and
  `build/gpt61-laser-update/Updates.obj` with its receipt.
- Laser draw evidence and Line endpoint: `.analysis/gpt61-laser-draw/` and
  `build/gpt61-laser-draw/Endpoint.obj` with its receipt.
- Laser frame parents: `.analysis/gpt61-laser-frame/` and canonical
  `build/gpt61-laser-frame/{Operators,Update,Draw}.obj` with receipts.
- Laser Controller frame: `.analysis/gpt61-laser-controller/` and canonical
  `build/gpt61-laser-controller/Frame.obj` with its receipt.
- Controller draw: `.analysis/gpt61-laser-controller-draw/`; it shares the
  canonical Controller object and receipt above.
- Controller lifetime: `.analysis/gpt61-laser-controller-lifetime/` and
  canonical `build/gpt61-laser-controller-lifetime/Lifetime.obj` with receipt.
- Default family lifetimes: `.analysis/gpt61-laser-default-lifetimes/` and
  the existing Beam/Infinite/Line constructor objects/receipts named in the
  canonical manifest.
- Curve lifetime: `.analysis/gpt61-laser-curve-lifetime/` and canonical
  `build/gpt61-laser-curve-lifetime/Lifetime.obj` with its receipt.
- Curve command 7: `.analysis/gpt61-curve-output/` and the existing canonical
  `build/claude-canonical/LaserCommands.obj` with its receipt.
- Curve wait/proximity: `.analysis/gpt61-curve-tracking/`, the command object
  above and canonical `build/gpt61-curve-tracking/Proximity.obj` with receipt.
- Curve polygon/rectangle dependency: `.analysis/gpt61-curve-segments/` and
  canonical `build/gpt61-curve-segments/CancelPolygon.obj` with receipt.
- Curve rectangle hits/Enemy selector: `.analysis/gpt61-curve-rectangle/` and
  canonical `build/gpt61-curve-rectangle/{EnemyAnimation,Rectangle}.obj` with
  their receipts.
- Curve segment/shape cancellation: `.analysis/gpt61-curve-split/`, canonical
  `build/gpt61-curve-split/Cancellation.obj` and the existing
  `build/core141-canonical/Timer.obj`, with their receipts.
- Base Laser construction: `.analysis/gpt61-laser-base-ctor/` and the existing
  canonical `build/gpt61-player-state-canonical/LaserBase.obj` with its receipt.
- Curve creation: `.analysis/gpt61-curve-creation/` and the existing canonical
  `build/gpt61-player-state-canonical/LaserCurveConstructor.obj` and
  `build/core195-canonical/LaserFactory.obj`, with their receipts.
- Base/Beam dispatch: `.analysis/gpt61-laser-base-dispatch/`, canonical
  `build/gpt61-laser-base-dispatch/Derived.obj` and the existing Base, Beam
  constructor, command-method and Controller creator objects named in the
  manifest, with their receipts.
- Linear shape cancellation: `.analysis/gpt61-linear-cancellation/` and
  canonical `build/gpt61-linear-cancellation/{Line,Infinite}.obj` with receipts.
- Shared family proximity: `.analysis/gpt61-linear-proximity/` and existing
  canonical `build/gpt61-curve-tracking/Proximity.obj` with its receipt.
- Sound retirement: `.analysis/gpt61-sound-retirement/` and canonical
  `build/gpt61-sound-retirement/Retirement.obj` with its receipt.
- Game lifetime: `.analysis/gpt61-game-controller-lifetime/`, including failed
  selector and bit-mask controls, canonical `build/gpt61-game-controller-lifetime/Lifetime.obj`
  and the fresh Session/Graphics objects selected by the captured closure.
- Game owner release: `.analysis/gpt61-game-controller-release/` and canonical
  `build/gpt61-game-controller-release/Release.obj` with its receipt.
- Context release: `.analysis/gpt61-context-release/`, including the typed
  finalness control, and canonical `build/gpt61-context-release/Release.obj`
  with its receipt. Earlier Laser-only private proof remains in
  `.analysis/gpt61-controller-release/`.
- Controller creation: `.analysis/gpt61-controller-creation/` and canonical
  `build/gpt61-controller-creation/Creation.obj`, along with the existing
  Context, Game and Renderer providers selected by the captured closure.
- Linear creation: `.analysis/gpt61-linear-creation/` and the existing
  canonical Line/Infinite constructor, Controller and derived-default objects
  named in the manifest, with their fresh receipts.
- Infinite command dispatch: `.analysis/gpt61-infinite-dispatch/` and canonical
  `build/gpt61-infinite-dispatch/Dispatch.obj` with its receipt.
- Line boundary reflection: `.analysis/gpt61-line-command6/` and canonical
  `build/gpt61-line-command6/Command.obj` with its receipt.
- Linear rectangle hit-count frontier: `.analysis/gpt61-linear-rectangle/`
  and `build/gpt61-linear-rectangle/`, including the isolated language-mode
  controls and the two nonexact public-source candidates.
- Linear segment cancellation: `.analysis/gpt61-linear-segments/` and
  canonical `build/gpt61-linear-segments/{Line,Infinite}.obj` with receipts.
- Player: `build/gpt61-player-state-abi/` and
  `.analysis/player-state4043-{session,abi}/`.
- Math: `build/gpt61-origin-tangent-{canonical,before,after}/`.
- Origins: `build/gpt61-origin-{locale,allocation,exception-copy}/` and
  `.analysis/origin-boundary/runtime-542a0f/`.
- Draw/Particle: `.analysis/draw-boss-session/`,
  `.analysis/gptweb-particle2884-owner-lifetime/`,
  `build/gptweb-drawboss-session/`, `build/gptweb-particle2884-owner-lifetime/`,
  `build/gptweb-particle2884-probe/`, C2 trace/VCTIP products,
  `build/gptweb-probe/` and `build/core835-probe/`.

Keep the tool-consumed `.analysis/{architecture,inventory,reference-functions,reference-review,progress,factory-runtime,bootstrap}`,
`ghidra.lock`, enemy opcode audit JSONs and `stage-resource-vm-cpu-compare.json`.
See [the workflow guide](RE_WORKFLOW.md) for retention and scoped validation.
