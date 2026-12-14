# TH20 reconstruction handoff

Start with [AGENTS.md](../AGENTS.md), [the remaining work list](RE_OPEN_BOSS_BACKLOG.md),
and the live ledgers in `config/`. The native code baseline is commit
`36c45d77` (typed corner projection in Animation VM). The subsequent handoff
changes reconcile metadata and retire redundant local products without changing
native inputs.

## Current state

All 3,255 confirmed game-authored functions have maintained source and a mapping.
Of these, 3,253 have canonical local exact credit (967,886 of 969,050 authored
bytes, about 99.88%). The remaining two authored bodies total 1,164 bytes.
One eight-byte folded identity at 0x0040B280 still awaits final origin
classification; compiler/library support is tracked separately. The source
ledger includes 3,800 entries and the manifest defines 3,805 comparison units.

These are checkout-level ledger facts, not a fresh whole-graph replay or a
whole-game build. Read live totals rather than reusing this checkpoint's numbers:

    scripts/repo-python scripts/report-reconstruction-status.py --summary
    scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
    scripts/repo-python scripts/report-reconstruction-status.py --category authored --state source-missing

The target is the user-selected Japanese 1.00a Steamless executable, SHA-256
`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Embedded title/replay strings say 1.00c. Preserve both observations. Use the
pinned MSVC 19.44.35211 x86 compiler and per-unit profiles, and the attested
[Ghidra workflow](GHIDRA.md).

## Next work

- Pursue genuine remaining physical bodies, not already-exact refactorings
  presented as new coverage. The [backlog](RE_OPEN_BOSS_BACKLOG.md) lists all
  two current authored gaps and the useful negative controls.
- The two text renderers (578/586 bytes) share one SSE evaluation-order
  question: the native evaluates `LEN * W` and the outer subtraction right to
  left, which 19.44 does not do for these shapes. See the backlog for the
  rule and the rejected forms before trying new spellings.
- Do not reopen Animation VM (39,470B), Enemy opcode dispatch (41,967B), Bullet
  extended commands (12,140B), Animation Draw (5,993B), Dialogue VM, Player
  state frame or the three Animation-list leaves on the basis of old frontier
  notes. They have canonical local exact units. The Sound notification worker
  at 0x00426C70 is also closed (244B). See [source navigation](SOURCE_MAP.md)
  and [the evidence index](EVIDENCE_INDEX.md).
- The remaining origin question is documented in
  [final shared lifetime roles](ORIGIN_FINAL_SHARED_LIFETIME_ROLES_REVIEW.md).
  A byte-identical SDK identity does not establish an original game owner.

## Local verification and Factory status

The earlier [stage object-layer focus](TH20_RECONSTRUCTION_FOCUS.md) is a
historical local checkpoint, not an unresolved codegen target. The 1,119-byte
draw and 11-byte cursor leaf pass local exact comparison; the latest focused
StageResource CPU oracle completed 48,070 checks with no failures. Factory
acceptance is separate: TH20 had no configured replay worker in the last
confirmed Factory configuration. Do not claim a Factory accepted receipt or
change its acceptance rules. If a worker becomes available, submit the locally
verified contribution through the proper Factory workflow.

The local build cache is partial. At this handoff, 44 of 985 canonical
object/receipt pairs were incomplete. This does not change the historical
ledger, but missing or stale receipts must be rebuilt before a fresh exact
claim. Use explicit source filters to inspect stale inputs and only rebuild
what the selected task requires. Do not refill the cache as a handoff chore.

## Operating rules

Inspect all staged, unstaged and untracked changes and continue their useful
work. Use the existing native sources, independently established relocation
anchors, full contribution boundaries and owned tables. No assembly, padding,
fake semantic operations, receipt editing or truncated comparisons. Keep
large bosses and leaf functions in the same work queue; commit each meaningful
validated checkpoint with the prefix requested by the user.

For native changes:

    scripts/repo-python scripts/verify-target.py
    scripts/repo-python scripts/validate-tracking.py --require-target
    scripts/repo-python scripts/replay-exact-units.py --source src/SelectedOwner.cpp
    scripts/repo-python scripts/final-check.py

Use the actual affected source/include closure, not a full cold replay. For
documentation or cleanup with unchanged native inputs, replay scope is zero.
Keep compiler/Ghidra jobs serialized and at reduced priority. The
[workflow](RE_WORKFLOW.md) and [shared tools](SHARED_TOOLS.md) explain the
existing scripts; no new verification framework is needed.

## Protected local inputs

Preserve the executable, supplied game files, Ghidra project, compiler/SDK,
game-specific Wine/Java state, reference checkouts, canonical objects and
receipts, and active open-question evidence. Private output paths in old
evidence documents are historical; redundant snapshots and staging copies
may have been retired. Reproduce a needed probe using its source, recorded
profile and Git provenance. Do not infer a missing artifact is a new mismatch.

The whole game links (`scripts/build-game.py`) and runs headless to Stage 1
gameplay (`scripts/run-game.py`); see [GAME_LINK.md](GAME_LINK.md). Exact
function coverage, link coherence, runtime behavior and Factory acceptance
remain distinct. A full Lunatic all-clear replay matches the original
frame by frame in both links; see [REPLAY_TESTING.md](REPLAY_TESTING.md).
