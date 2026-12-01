# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete Git status and use the
current session's commit prefix, `scripts/repo-python`, and serialized
low-priority native jobs. Ghidra access goes through `scripts/ghidra.py`.

## Accepted state and validation scope

The latest native batch accepts [Ascii submission and grouped-score
formatting](ASCII_SCORE_QUEUE_EXACT.md): eight complete units, including owned
switch tables and signed SDK conversion support. Three Ascii methods add
759 authored bytes. The formatter's origin remains pending; the four SDK
conversions receive library classification, separate from authored credit.

The two declarations added to `TextLine.hpp` affect 79 old units in 14 captured
providers. All 87/87 affected-only canonical comparisons pass from 16 fresh
providers. The complete old runtime sections and relocation roles are unchanged.
The one affected VM frontier retains its complete prior candidate; seven other
frontier closures are unchanged. No whole-graph replay was run. Evidence is in
`.analysis/gpt61-ascii-score-queue/`, especially `replay.log`,
`canonical-proof.log`, `products-check.log` and `frontier-recheck.log`.
No compiler, Ghidra or replay job is live.

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256:

`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`

Its embedded title/replay label is 1.00c in the same locked file. No playable
whole-game build has been linked or runtime-validated. Generate current counts
from the canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Next useful work

Front's `ensure_boss_profile_marker()` at `0x004B8F60` (230 bytes) reads
StageDefinition words `+0x94/+0xC8`, suppresses negative values and otherwise
spawns script `150 + word`. Its native interface is in
`.analysis/gpt61-front-frame/interfaces-1.c`. Review direct maintained fields
before changing the complete row layout. Dialogue's interpreter at `0x004B0720`
remains a reviewed interface. StoneMenu's three-mode transition at `0x0051A0B0`
(1,490 bytes) is exported in `.analysis/gpt61-front-enable/interfaces.c`.

The [SDK copy-chain frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md) retains
the unresolved C++17/20 comparison and original private inputs. The eight
Ascii/formatter units are now public and accepted; do not repeat their promotion.

Pause transition `0x004E5F30` (359 bytes) is in
`.analysis/gpt61-game-frame/frame-interfaces.c`; Bullet reset `0x00483AD0`
(592 bytes) is in `.analysis/gpt61-game-start/interfaces.c`. Keep the two
unproven runtime-record pointer hypotheses in `.analysis/gpt61-runtime-preclear/`.
Use the [backlog](RE_OPEN_BOSS_BACKLOG.md) and [evidence index](EVIDENCE_INDEX.md)
for remaining large functions.

## Retained products

All canonical objects/receipts and useful native exports remain intact; the
target and 1,302 unaffected canonical files retain their captured hashes.
New Ascii/formatter products and the latest nonexact VM pair are in
`build/gpt61-ascii-score-queue/`. Dialogue, Phase, Line, Infinite, Particle and
Progress frontier pairs remain in `build/gpt61-front-enable/`; AnimationPool
Draw remains in `build/gpt61-front-frame/`. Derive future impact from these
receipts. Preserve the supplied `../game_exe/`, pinned tools, game-specific
Wine prefix and Ghidra project. Keep `config/claims.csv` header-only.
