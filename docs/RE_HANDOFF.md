# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[WeaponStone frame update](WEAPON_STONE_FRAME_EXACT.md) now matches the
complete 1,018-byte native method at 0x00532B20, with 49 independently bound
relocations and eleven HIGHLOW fields. Its positive Game/Front gate, shared
phase completion, conditional boolean policy and direct cancellation calls
naturally reproduce the native 0x48 frame and radius-evaluation order.

The bit-6 getter's sole attested caller consumes AL. GameController.hpp and
GameControllerFlag6.cpp now use a byte return; its complete 26-byte code stays
identical and its primitive origin stays pending. This source protocol models
the observed caller without claiming the original typedef spelling. All
316 frame instructions are compared, including the unreachable five-byte jump
at 0x00532C52. Reachability agrees with the 315 heads in the attested listing.

The actual GameController.hpp include closure selects 96 old units in
24 providers. All 97 scoped units pass from 25 fresh providers. Every old
runtime byte and role is retained after accounting for the bit-6 return-type
symbol alone. The target and 1,316 unaffected canonical files keep their
hashes. Only Dialogue and VM require frontier builds; their full 622/39764-byte
candidates and runtime contributions remain unchanged. Four unchanged frontier
closures reuse valid receipts. No whole-graph replay was run.

Evidence is `.analysis/gpt61-weapon-stone-frame/`: `native.asm`, `full-range.asm`,
`flag6-callers.txt`, `canonical-proof.log`, `replay.log`, `products-check.log` and
`frontier-recheck.log`. Its `baseline-inputs/` retains 36 headers at the original
1,023-byte public-baseline receipt's hashes; `narrow-inputs/` retains the separate
private ABI context. The first structured 1,018-byte candidate was nonexact
and is retained. Historical receipts are intact. Current `Frame.obj` and the
latest Dialogue/VM pairs are under `build/gpt61-weapon-stone-frame/`; the flag
provider retains its existing canonical path. All jobs are terminal. Claims
remains header-only.

[WeaponStone configuration](WEAPON_STONE_CONFIGURATION_EXACT.md) retains the
complete delegates, requested-choice reader, typed 72-byte factory table and
Weapon release chain. Its preceding 559-unit/99-provider replay passed the
captured three-header closure. Factory interfaces and diagnostic identities
are established, but their concrete allocation owners and source bodies remain
open. Six folded accessor roles and the bit-6 helper receive no duplicate credit.

[Effect initialization](WEAPON_STONE_EFFECT_INITIALIZERS_EXACT.md),
[activation and reset](WEAPON_STONE_ACTIVATION_FRONTIER.md),
[shared task activation](TASK_CALLBACK_ACTIVATION_EXACT.md) and
[Bullet creation](BULLET_CREATION_EXACT.md),
[initialization](BULLET_INITIALIZATION_EXACT.md),
[lifetime](BULLET_CONTROLLER_LIFETIME_EXACT.md) and
[stage reset](BULLET_STAGE_RESET_EXACT.md) retain their complete comparisons.
Generate overall progress from canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Next useful work

The 1,780-byte WeaponStone update_progress_mesh at 0x00533970 remains
nonexact. Its latest documented candidate was 1,675 bytes; take a current
private baseline and review the complete native extent, actual Angle/timer
work, radius storage and vertex evaluation before changing source. The old
unused-Angle interpretation needs native liveness/effect review; do not add
inert locals or padding to close a size gap. Both 467/581-byte effect
initializers and the 1,018-byte frame caller are now complete exact, despite
older sibling-status text in the mesh note.

The sixteen 21-byte factory interfaces have independent native identities but
no complete concrete storage/constructors or source bodies. Follow their
diagnostic types and actual allocation/constructor evidence before declaring
derived layouts. The saved-state pointer reader remains an opaque non-owning
play view; the shared native getter at 0x00421810 reads +1C.

[Bullet draw-group](BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md) remains
nonexact: fresh public baseline 283 bytes against native 273. Direct arguments,
scalar braces, `/permissive` and private Angle getter visibility all emit
293 bytes with both arguments staged. Five complete objects/receipts and
21 baseline headers are retained under `.analysis/gpt61-bullet-draw-group/`
and `build/gpt61-bullet-draw-group/`. Do not repeat those forms or the missing
historical core371–375 profile matrix as speculative fixes.

Generic list reset/prepend retain their known ModRM differences; read the
investigations linked from the reset note before repeating trials. Pause
transition `0x004E5F30` (359 bytes) needs a real Pause owner. Dialogue and
the deeper SDK copy chain remain open; see
[Ascii private frontier](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md).

## Protected products

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256:

`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`

The embedded title/replay label is 1.00c in this same file. No playable whole
build has been linked or runtime-validated. Shared task activation products are
`build/gpt61-bullet-enable/Activation.obj` and
`build/core142-canonical/TaskInfo.obj`, with their fresh receipts. Creation and
unchanged Infinite, Line and Particle frontier pairs remain in
`build/gpt61-bullet-creation/`; unchanged Draw remains under
`build/gpt61-bullet-reset/`. The latest Dialogue and VM pairs are under
`build/gpt61-weapon-stone-frame/`; Phase and Progress are canonical in
`build/gpt61-weapon-stone-effect-scopes/`. Other canonical products retain
their existing paths. Preserve supplied `../game_exe/`, pinned tools, this game's
Wine prefix and Ghidra project.
