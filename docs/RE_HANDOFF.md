# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete Git status and use the
current session's commit prefix, `scripts/repo-python`, and serialized
low-priority native jobs. Ghidra access goes through `scripts/ghidra.py`.

## Accepted state and validation scope

The latest native batch accepts the complete 230-byte
[Front boss-profile marker](FRONT_PROFILE_MARKER_EXACT.md). Independent Card,
Front dialogue and marker indexing now support four 52-byte script/marker
records in `StageDefinition`; its 308-byte row layout and complete 2,464-byte
table remain unchanged. The previous checkpoint `dc9d9062` accepts
[Ascii submission and grouped-score formatting](ASCII_SCORE_QUEUE_EXACT.md).

The changed `StageDefinition.hpp` and initializer affect 34 old units in seven
captured providers. All 35/35 affected-only canonical comparisons pass from
eight fresh providers. The complete old runtime sections and relocation roles
are unchanged. The complete stage table and all 156 filename bindings pass.
Dialogue retains its 622-byte nonexact candidate and 30 relocation roles;
seven other frontier closures are unchanged. No whole-graph replay was run.
Evidence is in `.analysis/gpt61-front-profile-marker/`: `replay.log`,
`canonical-proof.log`, `stage-proof.log`, `products-check.log` and
`frontier-recheck.log`. No compiler, Ghidra or replay job is live.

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

Dialogue's interpreter at `0x004B0720` remains a reviewed interface.
StoneMenu's three-mode transition at `0x0051A0B0` (1,490 bytes) is exported in
`.analysis/gpt61-front-enable/interfaces.c`. These are the next related large
methods; Front's boss-profile marker is accepted. Reuse the existing typed
stage groups and real owner interfaces when reviewing their native control flow.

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
target and 1,320 unaffected canonical files retain their captured hashes.
Marker products and the latest nonexact Dialogue pair are in
`build/gpt61-front-profile-marker/`. Ascii/formatter products and the latest VM
pair remain in `build/gpt61-ascii-score-queue/`. Phase, Line, Infinite, Particle
and Progress frontier pairs remain in `build/gpt61-front-enable/`; AnimationPool
Draw remains in `build/gpt61-front-frame/`. Derive future impact from these
receipts. Preserve the supplied `../game_exe/`, pinned tools, game-specific
Wine prefix and Ghidra project. Keep `config/claims.csv` header-only.
