# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[Bullet initialization and frame callbacks](BULLET_INITIALIZATION_EXACT.md)
now match all 602/65/44 bytes, adding 711 authored bytes. Initialization
loads slot 7, preserves its failure diagnostic, publishes the live indexed
Context, registers disabled update/draw nodes and fills the free pool with
2,000 indexed slots. Update advances age only after Game suppression passes.

The added Bullet member declaration selects 162 existing units in 55 providers
through captured include closures. With the new source, **165/165 complete
comparisons pass from 56 fresh providers**. Every old provider retains all
runtime bytes and relocation roles. The target and 1,238 unaffected canonical
files retain their hashes. All eight nonexact frontier source/include closures
and receipts are unchanged; prior comparisons are reused without cold builds.
No whole-graph replay was needed. `config/claims.csv` remains header-only.

Evidence in `.analysis/gpt61-bullet-initialize/` includes `canonical-proof.log`,
`replay.log`, `products-check.log`, `runtime-differences.json` and the attested
native/callback listings. `prove.py --canonical` covers every emitted function,
all new control flow and the unchanged two generic-list helper differences.
All jobs in this batch are terminal; do not poll their old session handles.

[Bullet lifetime](BULLET_CONTROLLER_LIFETIME_EXACT.md) and
[stage reset](BULLET_STAGE_RESET_EXACT.md) retain their full comparisons.
The lifetime source owns the true shared-pointer cleanup at `0x0047C300`;
the earlier vector-destructor attribution is corrected. Generate current
progress from the canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Next useful work

Continue the same Bullet creation protocol: its 92-byte factory at
`0x00486630` and 73-byte allocation at `0x0047B5F0`. Allocation requests
`0x286DA8`, checks null, preclears and constructs. Native RTTI string
`.?AVBulletInf@@` at `0x005B47E0` supports a private class-key trial like Card;
public BulletController still uses struct. Preserve the private header context
and derive the actual captured include closure before changing forward
references or mangled bindings. The factory's earlier decompilation is in
`.analysis/gpt61-game-load-factories/factories.c`.

The remaining enable slot points to `0x004216A0`, the existing 53-byte callback
body, whereas base TaskInfo enable points to the separate 20-byte wrapper at
`0x00421680`. Preserve that distinction and one shared semantic owner.
Original RTTI spelling and whole-program COMDAT selection remain open.

The generic list reset/prepend helpers retain their known ModRM differences;
read the investigations linked from the reset note before repeating trials.
Pause transition `0x004E5F30` (359 bytes) remains private analysis in
`.analysis/gpt61-pause-transition/native.asm` and needs a real Pause owner.
Dialogue and the deeper SDK copy chain remain open; see
[Ascii private frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md).

## Protected products

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256:

`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`

The embedded title/replay label is 1.00c in this same locked file. No playable
whole-game build has been linked or runtime-validated. New initialization
products are `build/gpt61-bullet-initialize/Initialize.obj` and its receipt.
Existing lifetime/reset providers retain their canonical paths with fresh
receipts. The six vector operations remain at
`build/core254-canonical/ShotMetadataVectorInstantiation.obj`; all eight latest
frontier pairs remain under `build/gpt61-bullet-reset/`. Preserve all other
canonical products, supplied `../game_exe/`, pinned tools, this game's Wine
prefix and Ghidra project.
