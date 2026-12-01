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

[Front callback/resource enable](FRONT_ENABLE_EXACT.md) closes
`FrontInf::enable()` at `0x004B5BB0`: all 1,647 bytes, 457 instruction heads
and 84 independently bound relocation fields. Four supporting heads bring
this checkpoint to five complete units and 1,829 bytes. The enable entry and
72-byte handle cleanup add 1,719 authored bytes; the three forwarders retain
pending origins.

The real Front vtable's enable slot now has a maintained implementation.
It preserves the base/secondary callbacks, conditional seven/seven/two
Animation creation loops, separate pointer/handle arrays, recursive flag
clearing, byte viewport mode, live progress clamps, state/restart/continue
marker gate, menu transition and ordered final resets. The new flag-4 spawn
wrapper takes an explicit layer, unlike the existing fixed-layer wrapper.
The primary profile path preserves its distinct PlayerRecord forwarding
step and full signed EAX result. StoneMenu transition remains a reviewed
`void(int32)` interface on its real owner.

Five public declaration headers select 811 old units in 185 providers.
**816/816 affected-only canonical comparisons pass from 186 fresh providers.**
All 185 old providers retain complete runtime sections and relocation roles,
without semantic aliases or runtime differences. Existing EH/table/data
bindings therefore retain their complete contents. Seven affected VM,
Dialogue, Phase, Line, Infinite, Particle and Progress frontier candidates
retain their complete prior code/roles and remain nonexact. AnimationPool
Draw reuses its unchanged include closure. The target, 958 unaffected
canonical files and sixteen prior frontier files retain their hashes.
Tracking validation passes. No native job is live.

Evidence is `.analysis/gpt61-front-enable/`: `enable.asm`, `support.asm`,
`profile-leaf.asm`, `interfaces.c`, `replay.log`, `canonical-proof.log`,
`products-check.log`, `runtime-differences.json` and `frontier-recheck.log`.
The full producer export is also in `.analysis/gpt61-front-frame/producer.c`.
Canonical Enable and the seven refreshed frontier objects/receipts are in
`build/gpt61-front-enable/`. AnimationPool Draw remains in
`build/gpt61-front-frame/`. Retain the private source context and complete
before-object comparison inputs. Future implementation changes need the
selected source filters and `prove_enable.py --canonical`; header changes
expand through current captured include closures.

Earlier [Front drawing](FRONT_DRAW_EXACT.md), [Front frame](FRONT_FRAME_EXACT.md)
and [score publication](FRONT_SCORE_ADVANCE_EXACT.md) retain their full exact
results. Draw/Support canonical products remain in `build/gpt61-front-draw/`.
The complete Game loading and Stage table retain their prior bindings;
this checkpoint verifies unchanged full runtime contents, including data and
relocations, in their fresh providers.

## Next agent

Continue Front's remaining frame/resource children. The grouped-score
formatter at `0x00453500` (1,462 bytes) and Ascii text enqueue at `0x0046CA40`
(provisional 467-byte code span) remain reviewed interfaces. Reconcile the
enqueue switch tables before accepting its extent. StoneMenu transition at
`0x0051A0B0` (1,490 bytes) is newly exported in
`.analysis/gpt61-front-enable/interfaces.c`; preserve the full three-mode
behavior when implementing it, including mode zero's profile updates.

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
`.analysis/gpt61-front-enable/` and `build/gpt61-front-enable/`, together with
Draw/Support canonical products in `build/gpt61-front-draw/` and the unchanged
AnimationPool Draw candidate in `build/gpt61-front-frame/`.

Earlier score, Game frame/start/loading, Card creation and Front loading
contexts remain useful evidence. Do not replace their historical receipts.
Keep `config/claims.csv` header-only. Native source changes require complete
owned extents and canonical relocations; documentation alone needs diff
review and no compiler replay. Follow [the workflow](RE_WORKFLOW.md) and
[shared tools instructions](SHARED_TOOLS.md).
