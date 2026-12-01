# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete Git status and use the
current session's commit prefix, `scripts/repo-python`, and serialized
low-priority native jobs. Ghidra access goes through `scripts/ghidra.py`.

## Accepted work and validation scope

[Bullet stage reset](BULLET_STAGE_RESET_EXACT.md) at `0x00483AD0` is now
complete exact: 592 authored bytes, 182 instruction heads and 27 relocations.
Seventeen SDK contributions bring this batch to eighteen units and 1,122
compared bytes. Its real 2,001-entry array owners replace the former raw-array
wrapper names while retaining the complete existing lifetime contributions.
The 24-byte handle value constructor folds with the existing PackedColor
head and receives no duplicate physical credit. `config/claims.csv` remains
header-only.

The handle declaration's 1,269 old units pass from 433 fresh providers.
The twelve initial new units pass from one fresh provider; six further SDK
units pass against that same object. Combined acceptance is 1,287 units in
434 providers. Complete old runtime bytes, data and relocation roles agree
with the storage checkpoint, apart from the added exact value constructor.
All eight nonexact frontiers retain their complete candidate code and roles.
The target and 478 unaffected canonical files retain their captured hashes.
No whole-graph replay was run.

Evidence is in `.analysis/gpt61-bullet-reset/`: `reset-consumer-replay.log`,
`reset-new-replay.log`, `canonical-proof.log`, `extra-replay.log`,
`reset-products-check.log`, `reset-runtime-differences.json` and
`reset-frontier-recheck.log`. The prior array-owner checkpoint and its one
reviewed literal storage move are documented in the focused note. All replay,
compiler and Ghidra sessions from this batch are terminal, including `92936`;
do not poll or restart their old handles.

The previous [StoneMenu and Cursor acceptance](STONE_MENU_TRANSITION_EXACT.md)
remains valid. Generate current progress from the canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Next useful work

Query the unclassified 49-byte deleting-wrapper candidate at `0x0047C790`
through attested Ghidra, then inspect its destructor and actual owner fields.
`lifetime-next.txt` in the current analysis directory records the bounded
vtable read. Bullet's enable slot reaches `0x004216A0` (the existing 53-byte
callback body); base TaskInfo enable reaches the distinct 20-byte wrapper at
`0x00421680`. Preserve that distinction when reconstructing the derived
lifetime/enable protocol.

The generic list reset/prepend helpers still have small ModRM differences and
receive no new exact credit. Follow the focused note's links to the existing
prepend and constructor/reset investigations before repeating source trials.
The complete accepted reset and SDK proof recipes are `prove-reset.py --canonical` and `prove-extra.py --canonical`; source-only additions should
reuse unchanged inputs and avoid the previous shared-header replay.

Pause transition `0x004E5F30` (359 bytes) remains private analysis in
`.analysis/gpt61-pause-transition/native.asm` and
`.analysis/gpt61-game-frame/frame-interfaces.c`. It needs a real Pause owner.
Dialogue and the deeper SDK copy chain remain open; see
[Ascii private frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md).

## Protected products

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256:

`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`

The embedded title/replay label is 1.00c in this same locked file. No playable
whole-game build has been linked or runtime-validated. New reset canonical
objects/receipts and all eight latest frontier pairs are in
`build/gpt61-bullet-reset/`. Existing Bullet storage providers retain their
manifest paths, including
`build/gpt61-player-state-canonical/BulletController.obj`. Prior product copies
remain under `.analysis/gpt61-bullet-reset/storage-before/` and `reset-before/`.

StoneMenu's canonical providers remain in `build/gpt61-stone-menu-transition/`;
the shared Card event provider is
`build/core1037-canonical/CardTextCallback111.obj`. Preserve supplied
`../game_exe/`, pinned tools, this game's Wine prefix and Ghidra project.
