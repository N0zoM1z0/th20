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

[Front frame update](FRONT_FRAME_EXACT.md) closes `FrontInf::update()` at
`0x004B2C90`: the complete 6,073-byte contribution, 1,496 instruction heads
and 256 independent relocation fields. Fourteen supporting heads add 606
bytes. Fifteen new units contain 6,679 bytes; the parent, transition reset,
Enemy HUD suppression and Dialogue update add 6,307 authored bytes. Primitive
accessors and forwarders retain unknown origins.

The `+0x88` pair now contains real borrowed Animation pointers, corroborated
by the separate producer at `0x004B5BB0`. The existing pointer-array model
preserves the complete Front constructor. The frame retains timer ordering,
live lookups, digit sprites, two boss panels, marker-fraction snapshots,
distance hysteresis, Dialogue release and phase-health thresholds. The full
shared getter establishes EnemyHealth `+0x08`, distinct from its `+0x10`
threshold word. Dialogue update returns a full integer; Enemy HUD suppression
returns bool. Two folded health getters add no duplicate physical credit.

Eight public headers and two existing implementations select 954 old units
in 303 providers. **969/969 affected-only comparisons pass from 305 fresh
providers**. All old providers retain every runtime section and relocation
role, without semantic alias changes. All eight affected recent frontier
candidates retain their complete prior code/roles and remain nonexact.
The complete Game loading/default-array proof passes. The target, 714
unaffected canonical object/receipt files and sixteen prior frontier files
retain their hashes; the unchanged Stage table reuses its existing proof.
Tracking validation passes. No native job is live.

Evidence is `.analysis/gpt61-front-frame/`: `update.asm`, `support.asm`,
`support-extra.asm`, `interfaces-1.c`, `producer.c`, `constant-xrefs.txt`,
`replay.log`, `canonical-proof.log`, `products-check.log`,
`runtime-differences.json`, `frontier-recheck.log` and `loading-proof.log`.
Canonical Frame/Support objects and the latest VM, Dialogue, Phase, Line,
Infinite, Particle, Progress and Draw candidate objects/receipts are in
`build/gpt61-front-frame/`. Private contexts and before-objects remain useful
for the complete comparison. Future implementation changes need the affected
source filters and `prove_frame.py --canonical`; header changes expand through
captured include closures. Derive future frontier impact from their latest
receipts.

Earlier [score publication](FRONT_SCORE_ADVANCE_EXACT.md),
[Game startup](GAME_STAGE_START_EXACT.md), [Game frame](GAME_FRAME_EXACT.md)
and [Game loading](GAME_LOADING_EXACT.md) retain their evidence. The real
Front result method keeps its complete 1,552-byte body/alignment/table unit.
Its existing glyph method interface now has one shared declaration header.

## Next agent

Continue Front's draw members at `0x004B5790` (52 bytes) and `0x004B4730`
(provisional 4,179 bytes). Inspect their complete native flow and call ABIs
through the attested frontend before implementing them. Main-frame children
`FrontInf::ensure_boss_profile_marker()` at `0x004B8F60` (230 bytes) and
`Dialogue::execute_frame()` at `0x004B0720` have reviewed interfaces only.
The marker helper's indexed StageDefinition words need a natural storage
model before matching its debug index arithmetic.

The complete 1,647-byte producer at `0x004B5BB0` is exported in
`producer.c`; Front's full enable/resource protocol remains separate work.
Existing start/clear spell methods still use borrowed
Front views. Their two Animation pointers are now established on the real
owner, so a later owner transfer can use that evidence.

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
`.analysis/gpt61-front-frame/` and `build/gpt61-front-frame/`.

Earlier score, Game frame/start/loading, Card creation and Front loading
contexts remain useful evidence. Do not replace their historical receipts.
Keep `config/claims.csv` header-only. Native source changes require complete
owned extents and canonical relocations; documentation alone needs diff
review and no compiler replay. Follow [the workflow](RE_WORKFLOW.md) and
[shared tools instructions](SHARED_TOOLS.md).
