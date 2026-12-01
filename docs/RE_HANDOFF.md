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

## Next useful action

The private reset candidate in
`.analysis/gpt61-bullet-reset/src/BulletReset.cpp` reproduces the complete
592-byte instruction layout with array iterators, braced counted-iterator /
subrange construction and real free-list operations. It is not yet a
canonical unit. Complete the remaining independent library/global role
bindings, add the real value-taking `AnimationHandle` constructor and accept
the full function through the canonical manifest. The new declaration's
captured include closure is 1,269 units in 433 providers; derive and snapshot
it again before editing, then run only that affected scope. The private
candidate also retains explicit out-of-line forwarding instantiations for
native SDK boundaries. Check its fill helper's forwarding path in full.

Attested reset/range exports and the unsuccessful 580-byte parenthesized
trial's comparison are in `.analysis/gpt61-bullet-reset/`. The initial wrapper
experiment inserted extra forwarding constructors; the actual array aliases
remove those boundaries. Current native builds are finished; old tool session
handles are terminal.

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
