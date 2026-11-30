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

- Latest [Curve command-7 step](LASER_CURVE_COMMAND7_EXACT.md): complete
  526-byte player-homing interpolation at vtable +0x78. Opcode 31 seeds its
  slot-7 state; the step uses sample zero as position and preserves the native
  integer return, Timer expiry and unreachable else-join jump.
- [Curve lifetime](LASER_CURVE_LIFETIME_RECONSTRUCTION.md): the authored
  destructor calls complete forward-chain/buffer cleanup before automatic
  member/base destruction. Both bodies and the compiler scalar wrapper match;
  the destructor comparison includes five owned original INT3 bytes. Cleanup
  returns int32 zero, correcting its provisional shared virtual declaration.
- [Default lifetimes](LASER_DEFAULT_LIFETIMES_EXACT.md): Beam, Infinite
  and Line default destructors and scalar deleting wrappers reproduce six
  complete native contributions (333 bytes). Their compiler origin remains
  separate from authored credit. Vtable +0x84 entries and weak defaults agree.
- [Controller destruction](LASER_CONTROLLER_LIFETIME_RECONSTRUCTION.md) is
  exact: bulk shutdown, destructor with owned padding and by-value release,
  plus compiler deletion/noexcept support. Its [frame update](LASER_CONTROLLER_FRAME_RECONSTRUCTION.md)
  and [group-12 draw](LASER_CONTROLLER_DRAW_RECONSTRUCTION.md) are exact too.
  The family frame, collision, parameter and hit-record evidence is linked
  through [the index](EVIDENCE_INDEX.md).
- Latest replay scope: the pre-edit Curve-header closure's 31 existing units
  plus its new command-7 unit: 32/32 canonical comparisons pass after 19 fresh
  source-provider builds. The preceding
  lifetime checkpoint passed 118/118 comparisons across 54 fresh providers;
  unchanged providers retain that evidence. Current command proof is in
  `.analysis/gpt61-curve-output/`, lifetime and complete shared allocator/EH
  proof in `.analysis/gpt61-laser-curve-lifetime/`.
- The runtime-state allocator's compiler preclear remains open in
  [the focused note](LASER_RUNTIME_STATE_RECONSTRUCTION.md).
- Remaining stale providers predate this work and are disjoint from this
  checkpoint's captured include closure. The current list is
  `.analysis/gpt61-laser-controller/remaining-stale-sources.txt`; earlier reasons
  are in `.analysis/gpt61-curve-session/unrelated-stale-reasons.txt`.
  Review those owners individually rather than replaying the whole graph.

## Next work

1. **Laser family.** Inspect Curve vtable +0x7C at `0x004D4660` (123 bytes)
   and proximity +0x48 at `0x004D46E0` (272 bytes). Command-7 homing, Curve
   lifetime and the other family/Controller lifetimes have matching evidence.
   The shared 67-byte allocator at `0x004C7FD0` still lacks its original
   compiler preclear; retained controls are in the runtime-state note. Incoming
   and runtime path chains share the 0x3C layout while their allocations remain
   separate; copied backward pointers are retained.
2. **Remaining mother.cpp.** Configuration loader `0x004DC1C0` (836 bytes,
   EH and std::string/std::function locals), WinMain `0x0041E7D0` (2,537
   bytes), and frame scheduler callers of `create_surface_targets_4dbd70`
   in `0x00419xxx`.
3. **AnimationPoolOwner constructor** `0x00447E00` (2,794 bytes, EH): recover
   the full layout used by `src/AnimationPoolDestructor138.cpp`.
4. **Open large parents:** Animation Draw 5,993 bytes (candidate 5,977;
   four register-source reloads), Particle Update 2,884 (candidate 2,888),
   Player state frame 4,043 (relocation bindings). See
   [the backlog](RE_OPEN_BOSS_BACKLOG.md).
5. **Origin review:** the 35-byte deleting-destructor candidate at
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
