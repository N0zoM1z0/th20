# TH20 reconstruction handoff

The public native graph is restored to `fd83c6f9`; the private beam proof is
recorded in `6af2833c`. The user requested cleanup and handoff, so no validation
job remains running. The complete beam candidate and interrupted work are
preserved locally for the next agent. This cleanup changes no native inputs or
acceptance ledgers; its replay scope is zero.

Read [AGENTS.md](../AGENTS.md), inspect staged, unstaged and untracked work, and
invoke Python through `scripts/repo-python`. The current session's commit prefix
is `gpt-6.1-sol:`; push stable checkpoints. Keep compiler and Ghidra jobs serial
and at reduced priority, using only attested `scripts/ghidra.py` analysis.
Derive current progress from the canonical ledgers and status script.

## Preserved candidate and next work

The [beam-hit protocol](PLAYER_SHOT_BEAM_HIT_FRONTIER.md) has a complete private
1,652-byte match, all 416 reviewed instruction heads and 72 independently bound
relocations. Four controls add 168 bytes. Its canonical acceptance remains open.
Evidence and recovery inputs are in `.analysis/gpt61-beam-hit-list/`:

- `phase-proof.log`, `consumer-proof.log` and the independent origin export/log;
- `candidate.patch`, `candidate-base.txt` and exact `public-candidate/` copies;
- `phase-inputs/`, the retained Motion conversion context and failed-expression
  source/ABI differences in `rejected-expression-controls.patch`;
- original partial `scoped-replay.log` and `replay-driver.log`, plus
  `partial-replay.json`: 504 passing comparisons and 108 fresh provider pairs
  retained in `cached-products/`.

The original driver was deliberately stopped between compiler jobs, before the
scope finished. Its interruption is not a passing final replay. The scope is
1,540 units in 511 providers and eight affected nonexact contexts. To resume
from the clean baseline, review the ignored one-off helper, then run:

```bash
nice -n 15 scripts/repo-python .analysis/gpt61-beam-hit-list/resume.py \
  > .analysis/gpt61-beam-hit-list/resume-driver.log 2>&1
```

The helper snapshots the current baseline, applies the saved patch, restores
cached pairs, builds only stale or missing providers, and compares the complete
selected scope with `--existing-objects`. It also refreshes affected nonexact
contexts. It was syntax-checked during cleanup and has not been executed.
After successful completion, review `prove-canonical.py`, `check-products.py`
and the guarded `accept.py` before recording acceptance. Original partial logs
remain unchanged. Old publication/cold-replay drivers and duplicate preimages
were removed; resume recreates the preimages needed for runtime comparison.

Keep the Motion value conversion, explicit conversion-member invocation in the
movement consumer, scalar EffectInfo publication API and signed SHT +0x2E.
Effect creation/publication share a scope; position.z clears before motion.z.
The private Enemy provider preserves complete runtime and EH metadata. The
movement proof preserves all 143 runtime sections with a private source-copy
namespace substitution; canonical validation still needs the real source path.
The circle wrapper's authorship remains unresolved.

## Existing product issue

A read-only audit found 18 existing canonical providers whose receipts disagree
with current headers, input metadata or profile. Details are retained in
`.analysis/gpt61-beam-hit-list/baseline-receipt-issues.json`. Six are inside the
beam scope and twelve outside it. Their original products and receipts remain
intact. Treat these as stale evidence needing focused verification before reuse;
restoring the prior graph does not establish that every existing receipt is
current. No builds or acceptance changes were made to resolve them during cleanup.

The beam origin comes from the initializer's independent anchor-six path at
`0x005050AC`; this edge cannot accept the initializer's own relocation. The
[2,949-byte initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md) still needs
independent callback-table/origin identities and migration from its old uint64
setter hypothesis. Later bounded callbacks are `0x00504180` and `0x00504160`,
provisionally 46 and 21 bytes, in the
[hit-member neighborhood](PLAYER_SHOT_SECONDARY_HIT_RECONSTRUCTION.md).
Other open owners are in the [backlog](RE_OPEN_BOSS_BACKLOG.md).

## Protected products

Preserve Japanese TH20 v1.00a Steamless `resources/th20.exe`, 1,858,560 bytes,
SHA-256 `a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Its embedded title/replay label is 1.00c in the same file. Keep `../game_exe/`,
shared tools, this game's Wine prefix and Ghidra project. No playable whole
build has been linked or runtime-validated.

Keep every manifest object/receipt pair, the six context pairs in
`build/gpt61-yellow-reimu/`, and StateFrame.obj in `build/gpt61-player-shot-fire/`.
Retain the active PhaseHit, PhaseInterfaces, TypedMotion, PhaseEnemy, movement
and conversion-probe pairs in `build/gpt61-beam-hit-list/`. Keep these unresolved
baselines and their captured private source/include contexts:

- `build/gpt61-player-shot-fire/Initialize-private.obj`;
- `build/gpt61-shot-hit/Hit-private.obj`, Interfaces-private.obj and Position-cpp20.obj.

Other open Draw, particle, Bullet argument-staging and SDK copy-chain contexts
remain retained. Private evidence and caches are ignored local files and are
not included in Git pushes. `config/claims.csv` stays header-only.
