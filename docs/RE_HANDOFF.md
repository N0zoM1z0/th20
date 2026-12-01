# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete Git status and use the
current session's commit prefix, `scripts/repo-python`, and serialized
low-priority native jobs. Ghidra access goes through `scripts/ghidra.py`.

## Current work and live validation

The source checkpoint contains the StoneMenu transition batch:
`StoneMenuTransition.cpp`, `StoneMenuProgress.cpp`, `StoneMenuSupport.cpp`, nine
shared headers and the Card event-wrapper owner migration. Preserve and finish
this work. The [focused evidence note](STONE_MENU_TRANSITION_EXACT.md) records
seventeen complete private matches, 3,031 compared bytes, full EH graphs and
the constructor-backed scalar-handle correction. All seventeen entries are now
registered as source-present, with separate origins. No new exact credit has
been entered. The prior accepted native checkpoint remains `0dceb349`.

An affected-only canonical replay is **currently running** at nice 15. It
selects 1,489 old units in 458 captured providers and seventeen new units in
three new providers: 1,506 comparisons from 461 fresh providers. The command
uses explicit source filters derived from captured include closures, rather
than an unfiltered graph replay. Its log is
`.analysis/gpt61-stone-menu-transition/replay.log`. The live unified exec
session is `92004`; the replay Python process was independently observed as
PID `461593`. Poll that existing session/process and inspect its actual state
before doing anything else. Do not restart a live job or cold-build its
already passing providers. Process IDs and this prose are hints, not live
process evidence. No Ghidra query is running.

After the replay actually finishes, run these existing private recipes serially
at reduced priority:

```bash
nice -n 15 scripts/repo-python .analysis/gpt61-stone-menu-transition/prove.py --canonical
nice -n 15 scripts/repo-python .analysis/gpt61-stone-menu-transition/check_products.py
nice -n 15 scripts/repo-python .analysis/gpt61-stone-menu-transition/recheck_frontiers.py
```

Redirect their output to `canonical-proof.log`, `products-check.log` and
`frontier-recheck.log` in that directory. Review all results before promoting the seventeen source-present entries from
`units.json` to matching status and adding the three authored entries to
`matches.csv`. They are the 1,490-byte transition, 167-byte availability
predicate and 253-byte choice updater. The SDK `at` accessor is library code;
other new support origins stay pending. Origin classification has already been
recorded independently from exactness. Preserve the
existing event-four bridge's 22-byte authored credit once; its manifest and
mapping name already move from the borrowed view to the real AnimationHandle
member. Then validate changed ledgers, update the evidence note/handoff and
commit/push the native checkpoint with the current prefix.

The private source/include context, original failed array models, old-provider
snapshots and all successful proof inputs remain in
`.analysis/gpt61-stone-menu-transition/`. Only one precise method-symbol rename
is allowed by its full runtime-section comparison; literal bytes and all other
roles must agree. The prepared frontier check covers the eight retained
nonexact candidates, creating new pairs without overwriting their old inputs.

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

Finish the live StoneMenu batch first. Its declared Cursor exclusion predicate
at `0x0046A4D0` remains source-absent. A small `std::any_of` candidate, capturing
the requested integer by value, is prepared privately as
`.analysis/gpt61-stone-menu-transition/CursorSelection.cpp`; it has not been
compiled or compared. The existing Ghidra export independently identifies its
122-byte body, iterator begin/end and predicate-constructor call. With the new
public declaration already present, a later implementation should require only
its own provider rather than another shared-header replay.

Dialogue's interpreter at `0x004B0720` remains a reviewed interface. The
[SDK copy-chain frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md) retains the
C++17/20 question. Pause transition `0x004E5F30` (359 bytes) is in
`.analysis/gpt61-game-frame/frame-interfaces.c`; Bullet reset `0x00483AD0`
(592 bytes) is in `.analysis/gpt61-game-start/interfaces.c`. Keep the two
runtime-record pointer hypotheses in `.analysis/gpt61-runtime-preclear/`.

## Retained products

The current replay intentionally refreshes only its selected canonical pairs.
The target and 420 unaffected canonical files retain their captured hashes.
New StoneMenu canonical/private products are under
`build/gpt61-stone-menu-transition/`. The existing VM pair remains in
`build/gpt61-ascii-score-queue/`; Dialogue is in
`build/gpt61-front-profile-marker/`. Phase, Line, Infinite, Particle and Progress
remain in `build/gpt61-front-enable/`; AnimationPool Draw is in
`build/gpt61-front-frame/`. Preserve these until the fresh frontier comparison
has finished. Keep the supplied `../game_exe/`, pinned tools, this game's Wine
prefix and Ghidra project. Keep `config/claims.csv` header-only.
