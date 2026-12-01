# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete Git status and use the
current session's commit prefix, `scripts/repo-python`, and serialized
low-priority native jobs. Ghidra access goes through `scripts/ghidra.py`.

## Accepted state and validation scope

The latest accepted work closes the [StoneMenu transition and Cursor exclusion
protocol](STONE_MENU_TRANSITION_EXACT.md). The main batch has seventeen units
and 3,031 compared bytes; transition/availability/choice update add 1,910
authored bytes. Source checkpoint `c57fcb25` and exact acceptance `358e61f2`
preserve that work. The follow-on Cursor query, value predicate and SDK loop
add three complete units and 271 bytes from one fresh provider, with no new
authored-byte credit. Its header and old consumers are unchanged.

Nine shared headers and that transfer affect 1,489 old units in 458 captured
providers. All 1,506/1,506 affected-only canonical comparisons pass from 461
fresh providers. The complete new-unit/EH proof also passes. Full old runtime
contents and roles are preserved, with two explicitly reviewed CString storage
reorderings and the one Card method-name transfer. Every string byte, all code
and all reference roles agree; zero alignment changes are recorded separately.
All eight nonexact frontier candidates retain their complete code and roles.
The target and 420 unaffected canonical files retain their captured hashes.
No whole-graph replay was run.

Evidence is in `.analysis/gpt61-stone-menu-transition/`: `replay.log`,
`canonical-proof.log`, `products-check.log`, `runtime-differences.json` and
`frontier-recheck.log`. The initial literal-layout diagnostic remains in
`products-check-initial.log`. All prior replay/monitor/compiler sessions have
finished. Do not poll or restart their old handles.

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

Cursor's exclusion query is now accepted. Its exact recipe is
`.analysis/gpt61-stone-menu-transition/cursor-proof.py --canonical`, and its
new provider is `build/gpt61-stone-menu-transition/Cursor.obj`. Do not repeat
the previous shared-header replay for changes confined to this source.

Dialogue's interpreter at `0x004B0720` remains a reviewed interface. The
[SDK copy-chain frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md) retains the
C++17/20 question. Pause transition `0x004E5F30` (359 bytes) is in
`.analysis/gpt61-game-frame/frame-interfaces.c`; Bullet reset `0x00483AD0`
(592 bytes) is in `.analysis/gpt61-game-start/interfaces.c`. Keep the two
runtime-record pointer hypotheses in `.analysis/gpt61-runtime-preclear/`.

## Retained products

StoneMenu canonical products are `Menu.obj`, `Progress.obj`, `Support.obj`,
`Cursor.obj` and
their fresh receipts under `build/gpt61-stone-menu-transition/`. The existing
Card event wrapper/callback provider remains
`build/core1037-canonical/CardTextCallback111.obj`. All eight latest frontier
pairs, including VM, Dialogue and Draw, are now in the StoneMenu directory.
Use their captured include closures for future impact analysis.

The original native exports, failed source models and current comparison
inputs remain in `.analysis/gpt61-stone-menu-transition/`. Preserve supplied
`../game_exe/`, pinned tools, this game's complete Wine prefix and Ghidra
project. Keep `config/claims.csv` header-only.
