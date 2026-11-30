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

- Latest [Line endpoint](LASER_DRAW_ENDPOINT_RECONSTRUCTION.md): complete
  110-byte output helper at `0x004D6BD0`, used by Line drawing. It forces
  zero Z and translates X/Y separately; the three +0x20 parents are reviewed
  but remain open pending the shared Animation submit interface.
- Latest [update parents](LASER_UPDATE_RECONSTRUCTION.md): complete
  Infinite/Line +0x1C entries (235/268 bytes), joining motion, Player collision,
  sprite scales and animation updates. Line retains its third animation and
  postfix Timer advance.
- Latest [player collision/graze work](LASER_PLAYER_COLLISION_RECONSTRUCTION.md):
  complete Curve/Infinite/Line +0x4C consumers (720/930/817 bytes). The old
  `cancel_all` virtual name is corrected; hit cancellation, selected graze
  records, timing, tint and original dormant paths are retained.
- The [hit-record builders](LASER_HIT_RECORD_RECONSTRUCTION.md) and 118-byte
  runtime constructor are exact. The shared allocator remains open; see
  [the runtime-state note](LASER_RUNTIME_STATE_RECONSTRUCTION.md).
- All four parameter assignments are exact. The
  [Type0/Type1/Type3 flag-view finding](LASER_PARAMETER_FLAG_ASSIGNMENT_EXACT.md)
  recovers the aggregate-before-raw copy; Type2 retains its independently
  recovered by-value result ABI. The initializers, +0x18 motion/culling
  owners and Curve command/path helpers have passing focused evidence in
  [the index](EVIDENCE_INDEX.md).
- Latest replay scope: one new unit reuses its fresh pinned object;
  the changed Line header's captured closure contains 19 existing units
  across 11 sources. All 20/20 pass across 12 fresh objects, with Line EH
  metadata and constructor vtable checks. Evidence is
  `.analysis/gpt61-laser-draw/`, with complete proof, dependencies, replay
  logs and metadata/vtable checks. The preceding update/collision checkpoints'
  33/33 and 88/88 evidence remains unchanged for their other inputs.
- A separate 98-provider receipt backlog predates these changes and does not
  intersect the affected sets. Lists and reasons are in
  `.analysis/gpt61-curve-session/{stale-sources-final,unrelated-stale-reasons}.txt`.
  Review those owners individually rather than replaying the whole graph.

## Next work

1. **Laser family.** The +0x4C player-collision consumers and Infinite/Line
   +0x1C update parents are exact. Curve's update calls the 33-byte float
   Timer wrapper at `0x004C9100`; add/review the missing overload together
   with its captured shared-header consumers. The +0x20 parents are at
   `0x004CFBB0`/`0x004D01D0`/`0x004D0290`. First reconcile the existing
   26-byte Animation submission member, currently a Graphics-local view,
   with the shared Animation interface and canonical caller bindings.
   Line's 110-byte endpoint is already exact. The 118-byte runtime
   constructor is exact; the shared 67-byte
   allocator at `0x004C7FD0` still lacks its original compiler preclear.
   Source controls and actual tail-flag evidence remain in the runtime note.
   The incoming and runtime path chains share the 0x3C record layout, while
   their allocations remain separate; copied backward pointers are retained.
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
