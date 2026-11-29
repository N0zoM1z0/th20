# TH20 reconstruction — current handoff

## Start here

Read [AGENTS.md](../AGENTS.md), then this page, then the focused note for the
owner you pick from the [evidence index](EVIDENCE_INDEX.md). Inspect the
complete live Git status first. Use the commit prefix the user gives for your
session and `scripts/repo-python` for all repository Python. Keep compiler,
Ghidra and replay jobs serial at reduced priority (`nice -n 15`). Ghidra work
goes through `scripts/ghidra.py`; do not use REA or IDA.

The current Curve path checkpoint replays 66 units in the 30-source
Laser include closure, including the exact Line dispatcher and its EH units.

## Target and live status

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560B, SHA-256:

`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`

Its embedded title/replay label is 1.00c; both observations describe this same
locked file. See [target provenance](TARGET_PROVENANCE.md). No playable build
has been linked or runtime-validated.

Read counts from the ledgers instead of copying them:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

The current exact totals and origin review backlog come from the live ledger.

## Recent work

- [Curve path equations and linked nodes](LASER_CURVE_PATH_EQUATION_RECONSTRUCTION.md):
  exact 126B append and 1091B motion evaluator, plus a 57B allocator
  instantiation (origin review). The actual 0x3C node layout is now shared.

- [Line Laser command interpreter](LASER_LINE_COMMAND_DISPATCH_RECONSTRUCTION.md):
  entire 3,706B body, two tables, 55B EH code and 44B EH metadata are exact.
  The real allocator local and legacy move preserve the original compiler frame;
  the command-mask bitfield restores the final scratch-register sequence.

The 2026-11-28 session added 108 exact functions (+22,217 bytes) in nine
batches, mostly from the Graphics owner's original TU, which the allocation
labels name as `game/mother.cpp`:

- WindowState [screen layout](WINDOW_LAYOUT_RECONSTRUCTION.md) and
  [window creation and window procedure](WINDOW_CREATION_PROCEDURE_RECONSTRUCTION.md).
- Graphics [viewport layout and configuration predicates](GRAPHICS_VIEWPORT_LAYOUT_RECONSTRUCTION.md),
  [frame-chain registration, start-up, clears and surface passes](GRAPHICS_FRAME_CHAIN_RECONSTRUCTION.md),
  and [scene transitions, update node, surface targets and shutdown](GRAPHICS_SCENE_TRANSITIONS_RECONSTRUCTION.md).
- [AnimationPoolOwner draw-chain callbacks](ANIMATION_POOL_DRAW_CALLBACKS_RECONSTRUCTION.md).
- [Laser command steppers and command array](LASER_COMMAND_STEPPERS_RECONSTRUCTION.md).

The code-shape rules that settled these matches are collected in
[the workflow guide](RE_WORKFLOW.md#observed-od-code-shape-rules).

## Next work

1. **Laser family.** About 35 virtuals in `0x004C9000..0x004D8000` are still
   unmatched. Their vtables are listed in the Laser note. The headers have
   include closures of 4 to 27 sources, so iteration is cheap. The Line slot-08 parent is complete. Continue with the 3,817B Curve slot-08
   interpreter using the now-exact path-node dependencies, then other mid-size slots and
   2.6–3.8KB parents.
2. **Remaining `mother.cpp`.** The 836B configuration loader `0x004DC1C0`
   (EH frame, `std::string`/`std::function` locals) and the 2,537B WinMain
   body `0x0041E7D0` (goto into a loop; about 35 callees, most now declared).
   The window frame scheduler callers of `create_surface_targets_4dbd70` are
   in `0x00419xxx`.
3. **AnimationPoolOwner constructor** `0x00447E00` (2,794B, EH). It needs the
   full owner layout used by the overlay in `src/AnimationPoolDestructor138.cpp`.
4. **Open large parents** stay as recorded: Animation Draw 5,993B (candidate
   5,977B, four register-source reloads open), Particle Update 2,884B
   (candidate 2,888B), Player state frame 4,043B (relocation bindings open).
   See [the backlog](RE_OPEN_BOSS_BACKLOG.md).
5. **Origin review.** The 35B candidate at `0x00542A0F` (deleting-destructor
   pattern, vtable `0x00597124`) has a retained listing in
   `.analysis/origin-boundary/runtime-542a0f/`.

To find work with no new dependencies, list unmapped functions whose direct
callees are already mapped. Calls into still-unmatched inventoried functions
are also fine: bind each REL32 or function-pointer DIR32 to the native call
or immediate target, as 1,400+ existing relocations do.

## Protected products

Preserve the target, `../game_exe/`, pinned `.tools/`, the game-specific Wine
prefix, `ghidra-project/` and the Factory runtime configuration/cache. Every
canonical object and receipt named in `config/match-units.toml` is protected;
`scripts/prune-generated-artifacts.py` (dry run by default) enforces this.

Also keep these private products of open questions:

- Player state frame: `build/gpt61-player-state-abi/` and
  `.analysis/player-state4043-{session,abi}/`.
- Math bindings: `build/gpt61-origin-tangent-{canonical,before,after}/`.
- Origin compiler probes: `build/gpt61-origin-{locale,allocation,exception-copy}/`
  and the open candidate listing `.analysis/origin-boundary/runtime-542a0f/`.
- Draw/Particle: `.analysis/draw-boss-session/`,
  `.analysis/gptweb-particle2884-owner-lifetime/`, `build/gptweb-drawboss-session/`,
  `build/gptweb-particle2884-owner-lifetime/`, `build/gptweb-particle2884-probe/`,
  the C2 trace/VCTIP products, `build/gptweb-probe/` and `build/core835-probe/`.

Tooling reads `.analysis/{architecture,inventory,reference-functions,reference-review,progress,factory-runtime,bootstrap}`,
`ghidra.lock`, the enemy opcode audit JSONs and
`stage-resource-vm-cpu-compare.json`; keep them too.

At this checkpoint, build directories holding only superseded objects were
pruned (830 files, 51MB). Everything else under `.analysis/` was also
removed: historical probes, decompiler exports and the private proofs of
completed origin reviews (about 150MB in total). The CRT objects those reviews
used can be extracted again from the pinned toolchain libraries. Raw Ghidra
exports can be regenerated through `scripts/ghidra.py`.

## 2026-11-29 GPT-WEB checkpoint — Curve path lifetime leaves

The Curve path sentinel constructor, append owner and evaluator are now
separately represented by exact affected-source units. Their layouts and
relocation destinations are recorded in `config/match-units.toml`; see
[Curve path helper evidence](LASER_CURVE_PATH_HELPERS_EXACT.md). The large
Curve command interpreter at `0x004D0380` remains nonexact and is the next
parent owner to recover using these typed path dependencies.

### Curve Laser command root

The Curve path-state layout and its append/evaluate dependencies are now
recovered as natural C++ owners; see
[Curve path and command-dispatch reconstruction](LASER_CURVE_COMMAND_DISPATCH_RECONSTRUCTION.md).
Continue the full `LaserCurveInf::slot_08 @ 0x004D0380` root from
`src/LaserCurveRunCommands.cpp`. It is a source candidate only, not an exact
match. Preserve the 3,817-byte body plus its 34-byte index table, 20-entry
jump table and associated gaps as one complete compiler-contribution proof.
After that, attack the separate 2,665-byte `LaserCurveInf::initialize_laser
@ 0x004D3230` boss. Rebuild and replay only affected Curve path/root providers.

## 2026-11-29 — LaserCurveInf command interpreter

The Line command interpreter has a complete native C++ reconstruction and
its affected source units pass strict replay. The Curve path dependencies
(path-state constructor, allocator specialization, append-node helper and
1,091-byte evaluator) also have strict local results; see
[Laser Curve path equations](LASER_CURVE_PATH_EQUATION_RECONSTRUCTION.md).

The next large source candidate is `LaserCurveInf::slot_08` at `0x004D0380`
(`src/LaserCurveRunCommands.cpp`). This is the C++ class used by the native
type-2/Beam allocation branch; keep that factory label distinct from the
`LaserCurveInf` class name. Its complete native body is 3,817 bytes.
The first candidate comparison matches 3,480/3,480 ordinary bytes over a
3,953-byte compiler contribution, but relocation review and the 20-byte
trailing EH/funclet ownership at the provisional `0x004D12E0` boundary remain
open. Do not add an exact match unit or exact credit yet. The next parent after
this dispatcher is the 2,665-byte `LaserCurveInf` type-2 initializer at
`0x004D3230` (vtable slot `+0x14`).
