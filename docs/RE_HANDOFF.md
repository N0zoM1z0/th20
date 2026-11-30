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

- The [Curve command interpreter](LASER_CURVE_COMMAND_DISPATCH_RECONSTRUCTION.md)
  at `0x004D0380` passes strict replay: complete 3,817-byte body, 3,934-byte
  compiler contribution and two separate EH code units. All 114 root
  relocation fields and the complete 44-byte EH metadata are independently
  reconciled. The former 3,953-byte structural claim was unsupported and
  has been replaced by fresh evidence.
- [Curve path equations and nodes](LASER_CURVE_PATH_EQUATION_RECONSTRUCTION.md)
  now include the exact 172-byte interval lookup at `0x004D62E0` and 843-byte
  step evaluator at `0x004D6830`. Together with append and full evaluation,
  they provide the initializer's actual linked-node motion protocol.
- [Type2 parameter assignment](LASER_CURVE_INITIALIZATION_RECONSTRUCTION.md)
  at `0x004C8D70` is now exact (278 bytes). Native ECX is the destination,
  followed by hidden result and source-reference stack arguments; the operator
  returns a complete parameter object by value and ends with RET 8.
- Latest replay scope: the new assignment unit plus all 71 existing units in
  the `LaserParameters.hpp` include closure. All 72/72 pass in 34 cold objects;
  Curve root EH metadata is also checked on the rebuilt object. Evidence is
  `.analysis/gpt61-curve-init/assign-{new,consumer}-replay.log` and
  `assign-root-metadata-check.log`. Earlier passing scopes remain in their
  focused notes; unchanged providers were not rebuilt again.
- A separate 98-provider receipt backlog concerns inputs already changed
  before this session and does not intersect either affected set. The lists
  and reasons are in `.analysis/gpt61-curve-session/{stale-sources-final,unrelated-stale-reasons}.txt`.
  Review those owners individually rather than replaying the whole graph.

## Next work

1. **Curve Laser.** The 2,665-byte type-2 initializer at `0x004D3230`
   (vtable `+0x14`) remains open; its path append, lookup and both evaluators
   are now exact.
   The borrowed input and owned runtime chains share the same 0x3C-byte record
   type; preserve their separate allocation ownership.
   The 278-byte parameter assignment is now exact and returns a 92-byte
   temporary destroyed by `0x0048B8B0`. Preserve that expression lifetime in
   the initializer. Continue with animation routing, the 0x20-byte point and
   0x38-byte draw arrays, node copying and allocation failure paths. Existing
   private exports are in `.analysis/laser-curve-session/`.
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
  `build/gpt61-curve-init/Assign.obj` with its receipt.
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
