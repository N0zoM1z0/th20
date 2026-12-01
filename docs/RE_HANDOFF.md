# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[Bullet creation](BULLET_CREATION_EXACT.md) now matches its complete 92 bytes,
with the real 73-byte allocation and a 44-byte SDK ownership-level check.
Only creation adds authored credit: 92 bytes. Allocation origin stays under
review; the SDK leaf is library code. The original `.?AVBulletInf@@` descriptor
and private 60/73-byte trials support the class declaration and its natural
compiler preclear. Public inheritance, member access and layout are preserved.

Bullet.hpp and Context.hpp select 690 existing units in 176 providers through
captured include closures. Main replay passes 692/692 units from 177 fresh
providers; the SDK leaf compares using that same fresh object, for 693 scoped
units without another build. Every old provider retains all runtime bytes and
relocation roles except two supported Bullet class-category descriptor bytes.
The target and 998 unaffected canonical files retain their hashes. Seven
captured nonexact frontier providers are freshly rebuilt and retain complete
candidate bytes, relocations and runtime sections. Draw inputs and its receipt
are unchanged. No whole-graph replay was needed; claims.csv is header-only.

Evidence under `.analysis/gpt61-bullet-creation/` includes `canonical-proof.log`,
`replay.log`, `extra-replay.log`, `products-check.log`,
`runtime-differences.json`, `frontier-recheck.log`, `native.asm` and
`support-and-draw.asm`. Private struct/class contexts and `class-key.diff`
retain the actual compiler trial. All jobs in this batch are terminal;
do not poll their old handles or restart them.

[Initialization and callbacks](BULLET_INITIALIZATION_EXACT.md),
[lifetime](BULLET_CONTROLLER_LIFETIME_EXACT.md) and
[stage reset](BULLET_STAGE_RESET_EXACT.md) retain their complete comparisons.
The lifetime source owns the true shared-pointer cleanup at `0x0047C300`;
the earlier vector-destructor attribution is corrected. Generate current
progress from canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Next useful work

The fresh native listing includes the complete 273-byte Bullet draw-group at
`0x0047DB70`. Its pi/two result is pushed directly before the Angle accessor;
maintained source has a named offset and two extra SSE spills (283 bytes).
Read [the existing frontier](BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md) before
a private current-header baseline and a bounded direct-argument expression
trial. The old core371–375 raw probe files cited there are no longer present;
do not repeat their floating-point/profile matrix without new evidence.
The new listing is `.analysis/gpt61-bullet-creation/support-and-draw.asm`.

The remaining enable slot points to `0x004216A0`, the existing 53-byte callback
body, whereas base TaskInfo enable uses the separate 20-byte wrapper at
`0x00421680`. Preserve that distinction and one shared semantic body. Try a
private source-level factoring before changing the high-fanout TaskInfo header.
Original RTTI spelling and whole-program COMDAT selection remain open.

Generic list reset/prepend retain their known ModRM differences; read the
investigations linked from the reset note before repeating trials. Pause
transition `0x004E5F30` (359 bytes) remains private analysis in
`.analysis/gpt61-pause-transition/native.asm` and needs a real Pause owner.
Dialogue and the deeper SDK copy chain remain open; see
[Ascii private frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md).

## Protected products

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256:

`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`

The embedded title/replay label is 1.00c in this same file. No playable whole
build has been linked or runtime-validated. New creation products are
`build/gpt61-bullet-creation/Creation.obj` and its receipt. Seven latest frontier
pairs are now in that directory; unchanged Draw remains under
`build/gpt61-bullet-reset/`. Existing initialization, reset and lifetime units
retain their paths with fresh receipts. The six vector operations remain at
`build/core254-canonical/ShotMetadataVectorInstantiation.obj`. Preserve all
other canonical products, supplied `../game_exe/`, pinned tools, this game's
Wine prefix and Ghidra project.
