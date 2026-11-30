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

- Latest [Controller draw](LASER_CONTROLLER_DRAW_RECONSTRUCTION.md): complete
  263-byte group-12 traversal matches on the first candidate. Its folded EH
  graph is independently anchored by existing canonical bindings. All nine
  Controller provider units pass using one fresh object.
- Latest [Controller frame work](LASER_CONTROLLER_FRAME_RECONSTRUCTION.md):
  complete 694-byte update, 39-byte unlink and 103-byte allocator reference
  release match. Six canonical units, including STL/EH support, pass with one
  fresh object. The five newly needed intrusive template folds and complete
  44-byte Controller EH metadata are independently proved.
- Latest [frame-parent work](LASER_FRAME_PARENTS_RECONSTRUCTION.md): Curve
  update, all three draw parents and four shared operators/accessors match
  complete native bodies. Their eight canonical units pass using three fresh
  objects. Animation submission now has one shared Animation member contract;
  the existing 26-byte wrapper and Graphics physical bindings are retained.
- The [Line endpoint](LASER_DRAW_ENDPOINT_RECONSTRUCTION.md) is the complete
  110-byte output helper at `0x004D6BD0`, forcing zero Z and translating X/Y
  separately. The earlier [update-parent evidence](LASER_UPDATE_RECONSTRUCTION.md)
  covers Infinite/Line +0x1C entries (235/268 bytes), joining motion, Player collision,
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
- Latest replay scope: the changed Laser declaration captures 101 existing
  units across 52 sources. Nine Controller old/new units reuse their fresh
  object; the other 95 units across 51 sources pass filtered cold replay.
  Combined: 104/104 units across 52 fresh objects. Controller update and
  both EH graphs, the independent Enemy EH fold, Line/Curve EH metadata and
  family vtable checks pass. Evidence is
  `.analysis/gpt61-laser-controller-draw/`. Other inputs retain their passing
  evidence from the preceding 451/451 Controller checkpoint.
- Remaining stale providers predate this work and are outside the affected
  closure. The current list is
  `.analysis/gpt61-laser-controller/remaining-stale-sources.txt`; earlier reasons
  are in `.analysis/gpt61-curve-session/unrelated-stale-reasons.txt`.
  Review those owners individually rather than replaying the whole graph.

## Next work

1. **Laser family.** Controller update/draw and referenced release are exact.
   Review the Controller deleting-destructor entry `0x004C9250`
   (46 bytes), independently read from constructor vtable `0x00571400`;
   follow it to the actual destructor. The destructor is already declared,
   so its maintained source may avoid another shared-header edit. Initial
   evidence is private `gpt61-laser-controller-draw/next-lifetime.txt`.
   The shared 67-byte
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
- Laser frame parents: `.analysis/gpt61-laser-frame/` and canonical
  `build/gpt61-laser-frame/{Operators,Update,Draw}.obj` with receipts.
- Laser Controller frame: `.analysis/gpt61-laser-controller/` and canonical
  `build/gpt61-laser-controller/Frame.obj` with its receipt.
- Controller draw: `.analysis/gpt61-laser-controller-draw/`; it shares the
  canonical Controller object and receipt above.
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
