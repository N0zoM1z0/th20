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

## Current checkpoint

[Front drawing and signed numeric text](FRONT_DRAW_EXACT.md) closes both Front
draw members at `0x004B5790` (52 bytes) and `0x004B4730` (4,179 bytes). The
secondary draw has 1,046 heads and 354 independently bound relocation fields.
Twenty supporting heads add 2,393 bytes. The 22 new units contain 6,624 bytes;
fourteen game-specific methods add 6,173 authored bytes. Primitive helpers and
the generic pad formatter retain pending origins.

The source preserves elapsed/saved spell clocks, mixed-width score snapshots,
live progress/power fractions, repeated text/shadow alpha observations and the
gated boss clock. PlayerFeedback's complete 683-byte draw preserves combo
catch-up, color cycling, singular/plural text and ordered Ascii restoration.
The Ascii numeric overloads use signed int32 values: the native charconv
backend handles a negative sign. The earlier padded overload declaration is
corrected, preserving its old caller's bytes and physical target. The genuine
320-row queue, scratch buffer, shadow color lane and mutex slot 18 remain on
the real owner. Text enqueue and grouped-score formatting remain interfaces.

Six public headers select 578 old units in 117 providers. **600/600 affected-
only canonical comparisons pass from 119 fresh providers.** All 117 old
providers retain their complete runtime contents and relocation roles after
normalizing the independently proven padded-int32 symbol change. The four
affected VM, Dialogue, Phase and Progress frontier candidates retain their
complete prior code/roles and remain nonexact; four other candidates reuse
unchanged include-closure evidence. The complete Game load/default-array proof
passes. The target, 1,090 unaffected canonical files and sixteen prior frontier
files retain their captured hashes. The unchanged Stage table retains its
complete runtime content and reuses its existing binding proof.

The new-unit proof covers both formatters' full EH code/data and the signed
converter's complete 728-byte code/table contribution, 39-byte handler and
36-byte FuncInfo. The current SDK's deeper char-pointer copy helper remains
nonexact. Tracking validation passes. No native job is live.

Evidence is `.analysis/gpt61-front-draw/`: `draw.asm`, `support-full.asm`,
`charconv-eh.asm`, `children.c`, `charconv.c`, `charconv-peer.c`,
`data-xrefs.txt`, `digits-xrefs.txt`, `replay.log`, `canonical-proof.log`,
`products-check.log`, `runtime-differences.json`, `frontier-recheck.log` and
`loading-proof.log`. Canonical Draw/Support objects and the latest affected
VM, Dialogue, Phase and Progress objects/receipts are in
`build/gpt61-front-draw/`. Line, Infinite, Particle and AnimationPool Draw
remain in `build/gpt61-front-frame/`. Preserve private contexts, the failed
unsigned hypothesis and before-objects. Future implementation changes need
the affected filters and `prove_draw.py --canonical`; header changes expand
through current captured closures.

Earlier [Front frame](FRONT_FRAME_EXACT.md), [score publication](FRONT_SCORE_ADVANCE_EXACT.md),
[Game startup](GAME_STAGE_START_EXACT.md), [Game frame](GAME_FRAME_EXACT.md)
and [Game loading](GAME_LOADING_EXACT.md) retain their evidence. Front's real
result method keeps its complete 1,552-byte body/alignment/table unit.

## Next agent

Continue Front's enable/resource protocol at `0x004B5BB0` (1,647 bytes),
already exported in `.analysis/gpt61-front-frame/producer.c`. It corroborates
the real Animation pointer pair at `+0x88`. The new drawing support leaves
`format_grouped_score` at `0x00453500` (1,462 bytes) and Ascii text enqueue at
`0x0046CA40` (provisional 467-byte code span) as reviewed interfaces. Reconcile
the enqueue switch tables before accepting its extent.

Main-frame children `FrontInf::ensure_boss_profile_marker()` at `0x004B8F60`
(230 bytes) and `Dialogue::execute_frame()` at `0x004B0720` have reviewed
interfaces only. The marker helper's indexed StageDefinition words need a
natural storage model before matching its debug index arithmetic. Existing
start/clear spell methods still use borrowed Front views; their two Animation
pointers are now established on the real owner.

The pause transition at `0x004E5F30` (359 bytes) remains in
`.analysis/gpt61-game-frame/frame-interfaces.c`. Bullet reset at `0x00483AD0`
(592 bytes) remains in `.analysis/gpt61-game-start/interfaces.c`. Other open
questions are in [the backlog](RE_OPEN_BOSS_BACKLOG.md). Preserve the actual
Background owner and earlier allocation/preclear evidence. The two runtime-
record pointer hypotheses in `.analysis/gpt61-runtime-preclear/` remain
unproven.

## Protected products

Preserve the target, supplied `../game_exe/`, pinned `.tools/`, this game's
Wine prefix, `ghidra-project/`, shared Factory runtime/cache and all canonical
objects/receipts named by `config/match-units.toml`. Preserve the useful native
exports, private contexts, before-objects and current frontier products in
`.analysis/gpt61-front-draw/` and `build/gpt61-front-draw/`, together with
the still-current unaffected frontier products in `build/gpt61-front-frame/`.

Earlier score, Game frame/start/loading, Card creation and Front loading
contexts remain useful evidence. Do not replace their historical receipts.
Keep `config/claims.csv` header-only. Native source changes require complete
owned extents and canonical relocations; documentation alone needs diff
review and no compiler replay. Follow [the workflow](RE_WORKFLOW.md) and
[shared tools instructions](SHARED_TOOLS.md).
