# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[Shared task activation](TASK_CALLBACK_ACTIVATION_EXACT.md) now supplies the
real Bullet enable override. TaskInfo's helper and Bullet's override emit
identical complete 53-byte bodies from one semantic implementation in
TaskCallbackActivation.cpp. The canonical head stays with TaskInfo and is
counted once; its separate 20-byte virtual wrapper is preserved. TaskInfo's
complete 46-byte compiler deleting entry is also accepted without authored
credit. Authored totals do not increase for this shared-role completion.

Six complete units pass from two fresh providers. No public header changes.
TaskInfo retains every other runtime byte and role; only the shared helper
moves unchanged, with one internal reference becoming external. The target
and 1,350 unaffected canonical files retain their hashes. All eight nonexact
frontier source/include closures and receipts are unchanged, so their previous
full comparisons are reused. No whole-graph replay or frontier cold build was
needed. Claims remains header-only.

Evidence in `.analysis/gpt61-bullet-enable/` includes `canonical-proof.log`,
`replay.log`, `products-check.log`, `runtime-differences.json`, `native.asm`
and `deleting.asm`. The private proof independently resolves the complete
46/49-byte deleting bodies and actual kind-1 no-library weak fallbacks, then
checks all three function-pointer slots in both owners' constructor/destructor
providers. Linked RTTI and whole-program COMDAT selection remain open.
All jobs in this batch are terminal; do not poll or restart their old handles.

[Bullet creation](BULLET_CREATION_EXACT.md),
[initialization](BULLET_INITIALIZATION_EXACT.md),
[lifetime](BULLET_CONTROLLER_LIFETIME_EXACT.md) and
[stage reset](BULLET_STAGE_RESET_EXACT.md) retain their full comparisons.
Generate current progress from canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Next useful work

WeaponStoneInfo declares enable/disable but has no definitions. Its independently
anchored table at `0x00576228` has entries `0x00532AE0`, `0x005332B0`,
`0x00533700`. Review the latter two through bounded attested Ghidra queries;
do not substitute generic TaskInfo activation. The actual 0x84-byte owner,
transition retirement, menu and handle consumers are already maintained.
Player's missing enable is also a distinct native entry at `0x004FB420`
(table `0x00572BAC`), rather than the shared 53-byte head.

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
build has been linked or runtime-validated. Current activation products are
`build/gpt61-bullet-enable/Activation.obj` and
`build/core142-canonical/TaskInfo.obj`, with their fresh receipts. Creation and
seven latest frontier pairs remain in `build/gpt61-bullet-creation/`; unchanged
Draw remains under `build/gpt61-bullet-reset/`. Other canonical products retain
their existing paths. Preserve supplied `../game_exe/`, pinned tools, this game's
Wine prefix and Ghidra project.
