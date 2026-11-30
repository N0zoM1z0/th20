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

- Latest [Curve creation](LASER_CURVE_CREATION_EXACT.md): the shared typed
  allocator emits all 92 native bytes. Seven real Base null-result methods
  complete Curve's 34-entry dispatch array. Its defaulted constructor retains
  all 159 bytes and is now compiler-classified, removing its former authored
  credit. Controller creation retains its complete 492-byte contribution.
- [Base Laser construction](LASER_BASE_CONSTRUCTOR_RECONSTRUCTION.md):
  complete 522-byte body and five owned INT3 bytes, including aggregate
  flag/word-pair initialization, real floating factors and the existing
  24-element command wrapper. Shared noexcept EH and typed link folds agree.
- [Curve segment/shape cancellation](LASER_CURVE_SEGMENT_CANCELLATION_EXACT.md):
  mutable-mask trimming and child-Curve creation at +0x38, plus ellipse/star
  cancellation at +0x3C/+0x40. The Timer assignment facade and arithmetic core
  are separated with their original bytes; postfix decrement retains its
  existing direct core call. Split parameter lifetime has complete EH evidence.
- [Curve rectangle hits](LASER_CURVE_RECTANGLE_HITS_EXACT.md) and
  [polygon cancellation](LASER_CURVE_POLYGON_CANCELLATION_EXACT.md) are exact.
- Curve [wait/proximity](LASER_CURVE_WAIT_PROXIMITY_EXACT.md),
  [command-7 homing](LASER_CURVE_COMMAND7_EXACT.md) and
  [owned destruction/cleanup](LASER_CURVE_LIFETIME_RECONSTRUCTION.md) are exact.
  Other family [default lifetimes](LASER_DEFAULT_LIFETIMES_EXACT.md),
  [Controller destruction](LASER_CONTROLLER_LIFETIME_RECONSTRUCTION.md),
  [frame update](LASER_CONTROLLER_FRAME_RECONSTRUCTION.md) and
  [group-12 draw](LASER_CONTROLLER_DRAW_RECONSTRUCTION.md) have matching evidence.
  Family collision, command and hit-record notes are linked through
  [the index](EVIDENCE_INDEX.md).
- Latest replay scope: the Base/Curve declarations and three providers affect
  129 existing units in 58 sources. Adding Curve allocation selects 130 units;
  its two creation-provider units reuse the fresh object, while 128 consumers
  use 57 cold builds. All 130 passed, as did fourteen supporting code/data and
  dispatch checks. Proof and selections are in
  `.analysis/gpt61-curve-creation/`.
- Base constructor replay scope: six units share its freshly built canonical
  object; the new word-pair view affects 123 existing units in 57 other
  providers. All 129 passed with 58 fresh objects, reusing the Base build;
  thirteen supporting code/data and vtable checks passed. Proof and selections
  are in
  `.analysis/gpt61-laser-base-ctor/`.
- Previous replay scope: the real Timer interface correction affects the
  captured 1,217 existing units in 376 providers. Six new units share the Timer
  object and one new cancellation object, selecting 1,223 units in 377 source
  providers. All 1,223 passed fresh canonical replay; twelve supporting
  code/data and vtable checks also passed. Proof and compiler controls are in
  `.analysis/gpt61-curve-split/`. Unchanged providers retain earlier evidence.
- The runtime-state allocator's compiler preclear remains open in
  [the focused note](LASER_RUNTIME_STATE_RECONSTRUCTION.md).
- Remaining stale providers predate this work and are disjoint from this
  checkpoint's captured include closure. The current list is
  `.analysis/gpt61-laser-controller/remaining-stale-sources.txt`; earlier reasons
  are in `.analysis/gpt61-curve-session/unrelated-stale-reasons.txt`.
  Review those owners individually rather than replaying the whole graph.

## Next work

1. **Base dispatch and remaining family creation.** The native Base +0x04
   method is the empty two-argument head at `0x00414B60`, while all four
   derived families use the 66-byte polar method at `0x004D67E0`. The current
   source assigns that shared derived method to Base. Reconcile its canonical
   ownership, Base +0x24 at `0x004D2410` and the remaining Base
   defaults before claiming the Base dispatch array. Line/Infinite/Beam still
   need their actual overrides and joint 92-byte allocation/constructor proof.
2. **Shared allocator and Timer compiler frontiers.** Private class controls
   with a direct pointer at either runtime record +0x30 or +0x34 jointly match
   the 67-byte allocator, 118-byte constructor and 31-byte preclear helper.
   Both work, so independent field-type evidence is needed before choosing;
   public types and exact credit remain unchanged. See the runtime-state note
   and `.analysis/gpt61-runtime-preclear/`. Integer Timer `+=`
   remains a 33-byte candidate against 31 native bytes. The Base constructor
   is now exact; its old array/EH hypothesis is resolved.
3. **Remaining mother.cpp.** Configuration loader `0x004DC1C0` (836 bytes,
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
