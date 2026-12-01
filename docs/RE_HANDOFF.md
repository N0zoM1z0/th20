# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete Git status and use the
current session's commit prefix, `scripts/repo-python`, and serialized
low-priority native jobs. Ghidra access goes through `scripts/ghidra.py`.

## Current work and accepted state

The current bounded task is [Bullet stage reset](BULLET_STAGE_RESET_EXACT.md),
`0x00483AD0` (592 bytes). Its two 2,001-entry storage owners are now genuine
SDK arrays. The three existing array lifetime contributions and every caller
role have been migrated from the old raw-array wrapper names, with unchanged
layout and exact native extents. This ownership correction adds no authored
exact bytes. `config/claims.csv` remains header-only.

Storage-only validation covers 133 existing units in 53 fresh providers,
selected from the captured `Bullet.hpp` include closure. All scoped canonical
comparisons pass. Complete runtime bytes and roles are preserved with one
reviewed CString move in the Curve rectangle provider; both payloads, all
references and zero alignment are checked separately in the linked note. No retained
nonexact frontier includes this header. The target and unaffected canonical
files retain their hashes. Evidence is in
`.analysis/gpt61-bullet-reset/storage-replay.log`, `storage-products-check.log`,
`storage-affected-before.json` and `storage-runtime-differences.json`.

The prior [StoneMenu and Cursor acceptance](STONE_MENU_TRANSITION_EXACT.md)
remains valid. Its complete comparison and shared-header migration evidence
is retained in `.analysis/gpt61-stone-menu-transition/`; do not repeat that
replay for unchanged inputs. Generate current totals from the ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Active reset validation

`src/BulletStageReset.cpp` and the real value-taking `AnimationHandle`
constructor are now source-present. The new provider passes 12/12 canonical
units and the complete 952-byte proof; its main reset contributes 592 bytes,
182 instruction heads and 27 relocations. All SDK dependencies are reviewed,
including the existing 123-byte fill body and the genuine forwarding calls.
No new authored exact credit is accepted yet.

The changed `AnimationHandle.hpp` declaration affects 1,269 existing units in
433 captured providers and eight nonexact frontiers. Snapshots are in
`.analysis/gpt61-bullet-reset/reset-before/`, `reset-affected-before.json` and
`reset-protected-before.json`. Only the sources in `reset-sources.txt` should
be replayed. The twelve new units already pass from one fresh provider; reuse
that result while their inputs remain unchanged. Combined acceptance scope
is 1,281 units in 434 providers, with no whole-graph replay.

The filtered consumer replay is live in tool session `92936`, writing
`.analysis/gpt61-bullet-reset/reset-consumer-replay.log`. Resume that session;
do not start another replay while it is active. The handle provider has
already rebuilt: all old runtime bytes and roles are retained, and its only
new section is the complete 24-byte PackedColor-folded value constructor.

After the consumer replay finishes, run
`check-reset-products.py` and `recheck-reset-frontiers.py` in that analysis
directory, one heavy job at a time. Keep the original strict product-comparison diagnostic if a literal
storage move needs review. The new value constructor adds one 24-byte runtime
section in the existing handle provider; prove its complete PackedColor fold.
Do not restart a live replay or mix compiler/Ghidra jobs. Once all consumers
pass, rerun tracking, accept the new rows and authored reset in the canonical
ledgers, update the focused note and commit/push.

Six additional SDK dependency identities now have complete 170-byte proof in
`extra-proof.log`; their proposed units are in `extra-units.toml` and metadata
in `extra-units.json`. The focused note identifies each head. After the live
replay, register these library units and compare them individually against the
unchanged fresh `Bullet.obj`; do not cold-build it again. Keep their credit
separate from the authored reset. They are not yet in the canonical ledgers.

The one-off ledger writers are `register-extra-units.py` and `accept-reset.py`.
Use the first only after the live consumer process is terminal and passing;
write the six individual comparison results to `extra-replay.log`. The second
checks the completed comparison sets and frontier/product results before
accepting the eighteen units and one authored reset. Inspect their diff.

The generic list reset/prepend helpers retain small register-order differences
outside the new units; they receive no exact helper credit. Attested exports,
failed parenthesized range comparison, private candidate and canonical proof
remain under `.analysis/gpt61-bullet-reset/`. Current canonical new-source
replay and Ghidra sessions have finished.

The next Bullet lifetime query is the unclassified 49-byte deleting wrapper
at `0x0047C790`. The focused note and `lifetime-next.txt` identify the actual
vtable entries: Bullet enable reaches `0x004216A0` (53 bytes), whereas base
TaskInfo enable reaches `0x00421680` (20 bytes). Preserve the distinction while
investigating the derived destructor/enable source.

Pause transition `0x004E5F30` (359 bytes) remains private analysis in
`.analysis/gpt61-pause-transition/native.asm` and
`.analysis/gpt61-game-frame/frame-interfaces.c`. It needs a real Pause owner
before source reconstruction. Dialogue and the deeper SDK copy chain remain
open; see [Ascii private frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md).

## Protected products

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256:

`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`

The embedded title/replay label is 1.00c in this same locked file. No playable
whole-game build has been linked or runtime-validated. Existing Bullet
canonical providers remain in their manifest paths, including
`build/gpt61-player-state-canonical/BulletController.obj`. Storage baselines
are in `.analysis/gpt61-bullet-reset/storage-before/`.

StoneMenu canonical objects and all eight latest nonexact frontier pairs
remain in `build/gpt61-stone-menu-transition/`; the shared Card event provider
remains `build/core1037-canonical/CardTextCallback111.obj`. Preserve supplied
`../game_exe/`, pinned tools, this game's Wine prefix and Ghidra project.
