# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[Bullet controller lifetime](BULLET_CONTROLLER_LIFETIME_EXACT.md) is now exact:
258 destructor code bytes plus five owned INT3 bytes, with its complete
49-byte compiler deleting wrapper. The full SDK metadata cleanup chain also
matches, including the native 85-byte pointer swap and both atomic count
releases. All eleven units in `src/BulletControllerLifetime.cpp` compare 691
bytes. Only the game-specific destructor adds authored credit: 258 bytes.

The old 20-byte vector-destructor attribution at `0x0047C300` was wrong. Its
entire 32-byte callee is shared-pointer control release. Canonical ownership
is now `shot_shared_ptr_destructor_library` in the lifetime source; the old
vector instantiation and its 158-byte `_Tidy` are retired. This transfer adds
no duplicate physical credit. The vector source's six remaining operations
retain every runtime byte and relocation role.

Validation is 17/17 complete units in two fresh providers, plus ten complete
existing-object comparisons for the known shared-destructor consumers. No
shared header changed. All other 1,344 canonical files and the target retain
their hashes. Eight nonexact frontier source/include closures and receipts
are unchanged, so their prior complete comparisons are reused. No whole-graph
or frontier cold replay was needed. `config/claims.csv` remains header-only.

Evidence is in `.analysis/gpt61-bullet-lifetime/`: `canonical-proof.log`,
`replay.log`, `consumer-recheck.log`, `products-check.log`,
`vector-runtime-differences.json` and the attested native/EH/support listings.
`prove.py --canonical` reproduces every emitted function and the shared EH
records. Old vector source/object/receipt copies and the retired unit block
preserve the corrected attribution's evidence. All jobs from this batch are
terminal; do not restart or poll their old session handles.

The earlier [Bullet stage reset](BULLET_STAGE_RESET_EXACT.md) and
[StoneMenu/Cursor](STONE_MENU_TRANSITION_EXACT.md) comparisons remain valid.
Generate current progress from the canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Next useful work

Review Bullet initialization at `0x00480FA0`, its allocator/factory at
`0x0047B5F0` and the remaining enable protocol through attested Ghidra.
The actual enable slot points to `0x004216A0`, the existing 53-byte callback
body, whereas base TaskInfo enable points to the separate 20-byte wrapper at
`0x00421680`. Preserve that distinction and the shared semantic owner.
Original RTTI spelling and whole-program template/COMDAT selection remain
separate from the accepted code/EH extents.

The generic list reset/prepend helpers still have ModRM differences. Follow
the existing investigations linked from the reset note before repeating
source trials. Pause transition `0x004E5F30` (359 bytes) remains private
analysis in `.analysis/gpt61-pause-transition/native.asm` and needs a real
Pause owner. Dialogue and the deeper SDK copy chain remain open; see
[Ascii private frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md).

## Protected products

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256:

`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`

The embedded title/replay label is 1.00c in this same locked file. No playable
whole-game build has been linked or runtime-validated. New lifetime products
are `build/gpt61-bullet-lifetime/Lifetime.obj` and its receipt. The six vector
operations retain `build/core254-canonical/ShotMetadataVectorInstantiation.obj`.
The reset provider and all eight latest frontier pairs remain under
`build/gpt61-bullet-reset/`. Preserve all other canonical products, supplied
`../game_exe/`, pinned tools, this game's Wine prefix and Ghidra project.
