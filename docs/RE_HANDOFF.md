# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete Git status, then read the
[private Ascii queue/score frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md).
Use the current session's commit prefix, `scripts/repo-python`, and serialized
low-priority native jobs. Ghidra access goes through `scripts/ghidra.py`.

## Accepted state

The last native checkpoint is `f048992e`, [Front enable](FRONT_ENABLE_EXACT.md).
It adds five complete units, including the 1,647-byte enable method and its
72-byte handle cleanup. Its affected-only replay passed 816/816 units from
186 fresh providers; old runtime contents and seven affected nonexact
candidates were unchanged. Native source, compiler profiles, canonical units
and acceptance ledgers have not changed during this handoff cleanup.

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256:

`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`

Its embedded title/replay label is 1.00c in the same locked file. No playable
whole-game build has been linked or runtime-validated. Read current counts
from the canonical ledgers rather than historical checkpoint totals:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## In-progress private work

`.analysis/gpt61-ascii-score-queue/context/src/` contains the unpromoted
`AsciiTextQueue.cpp`, `GroupedScore.cpp` and modified `TextLine.hpp`.
The full private include closure and original build receipts are retained.
Eight private contributions pass complete comparisons, including the enqueue
jump table and the int32/int64 conversion backends' tables and EH support.
They have **no canonical acceptance or new ledger credit**. The focused
[frontier note](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md) gives all addresses,
extents, commands, useful failed source and the unresolved C++17/20 copy-chain
question. No compiler, Ghidra or probe job is live.

Resume by reviewing the drafts and regenerating the C++20 proposal with
`prove.py`; the old experimental acceptance fragments were removed.
C++17 experiments now leave acceptance metadata untouched. Promote reviewed
source and declarations only when ready to build the public providers and
replay their actual affected include closure. Preserve complete owned sizes,
independent bindings and separate origin classifications. The generic grouped
formatter's origin remains pending; SDK conversion code adds no authored credit.

The latest nonexact VM, Dialogue, Phase, Line, Infinite, Particle and Progress
objects/receipts are in `build/gpt61-front-enable/`. AnimationPool Draw remains
in `build/gpt61-front-frame/`. Derive future impact from these receipts.
Canonical Front Draw/Support products remain in `build/gpt61-front-draw/`.

## Other open work

Front's `ensure_boss_profile_marker()` at `0x004B8F60` (230 bytes) needs a
natural model for its indexed StageDefinition words. Dialogue's interpreter
at `0x004B0720` remains a reviewed interface. StoneMenu's three-mode transition
at `0x0051A0B0` (1,490 bytes) is exported in
`.analysis/gpt61-front-enable/interfaces.c`.

Pause transition `0x004E5F30` (359 bytes) is in
`.analysis/gpt61-game-frame/frame-interfaces.c`; Bullet reset `0x00483AD0`
(592 bytes) is in `.analysis/gpt61-game-start/interfaces.c`. Keep the two
unproven runtime-record pointer hypotheses in `.analysis/gpt61-runtime-preclear/`.
Use the [backlog](RE_OPEN_BOSS_BACKLOG.md) and [evidence index](EVIDENCE_INDEX.md)
for the remaining large functions. Front frame, drawing, enable and Game
loading are accepted, rather than open work.

## Retained products and cleanup scope

All 665 canonical object/receipt pairs, the latest frontier pairs, the target,
active Ascii private context/products and useful native exports remain intact.
Their protected hashes were checked during cleanup. The supplied `../game_exe/`,
pinned tools, this game's complete Wine prefix and Ghidra project are preserved.

Completed Front frame/draw/enable/score private build copies, stale frontier
copies, duplicate source contexts, before-objects and obsolete proposal/
registration files were retired. Their maintained source, canonical products,
focused knowledge and native exports remain. Historical transient paths are
not retention requirements; consult this handoff for current retained inputs.

This documentation/artifact cleanup changes zero native compiler inputs and
has **zero replay units**. No compiler, analyzer, CI or canonical replay was
run for cleanup. Progress was regenerated from the unchanged ledgers. Keep
`config/claims.csv` header-only and do not rewrite historical receipts.
