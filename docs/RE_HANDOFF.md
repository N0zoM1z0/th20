# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), inspect the complete live Git status and use
the session's commit prefix, `scripts/repo-python` and serialized low-priority
native jobs. Query Ghidra only through `scripts/ghidra.py`.

## Accepted work and evidence

[WeaponStone effect initialization](WEAPON_STONE_EFFECT_INITIALIZERS_EXACT.md)
now matches the complete 581-byte phase and 467-byte progress roots: 1,048
authored bytes, 70 independently bound relocations and 30 PE HIGHLOW fields. EffectParameters
and Angle have a real scoped lifetime after callback publication. Full
comparison also restores the phase function's Player-first branch and fixes
progress's diagnostic to weaponstone.cpp:482 RenderMeshInf; the old one-NOP
frontier notes omitted those separate differences.

Only two source providers change, with no public header changes or existing
exact consumers. Both whole units pass from two fresh providers. The target
and all 1,358 existing canonical files retain their hashes. Six remaining
nonexact frontier objects, receipts and source/include closures are unchanged,
so prior evidence is reused. No whole-graph replay was run.

Both callers declare the four-argument RenderMesh allocator specialization
extern. MeshResourceAccess.cpp remains its explicit canonical C++17 owner,
whose complete 213-byte unit is independently rechecked. The local C++20
145-byte instantiation, class preclear and allocation EH support are suppressed. Other
runtime contributions are preserved, apart from the corrected progress literal;
linker-removed volatile metadata changes are retained. Emitted support matches
completely except the unchanged 63-byte SDK mutex lock and 28-byte unlock,
which still need independent CRT/throw bindings and receive no exact credit.

Evidence is `.analysis/gpt61-weapon-stone-effect-scopes/`: attested `native.asm`,
`canonical-proof.log`, `replay.log`, `products-check.log`, retained failed sources,
runtime removal records and `before/`. Canonical `Phase.obj` and `Progress.obj`
and their fresh receipts are under `build/gpt61-weapon-stone-effect-scopes/`.
All jobs are terminal; do not restart their old handles. Claims remains
header-only.

[WeaponStone activation and reset](WEAPON_STONE_ACTIVATION_FRONTIER.md) retain
complete 252-byte enable, 99-byte component mapping with its 116-byte owned
contribution, and 834-byte reset. The reset's three missing NOPs are resolved through table
lifetimes. Its latest replay was four units from one fresh provider; the
preceding four-header activation closure passed 571 units from 102 providers.
Preserve their objects/receipts and the original private header contexts.

[Shared task activation](TASK_CALLBACK_ACTIVATION_EXACT.md),
[Bullet creation](BULLET_CREATION_EXACT.md),
[initialization](BULLET_INITIALIZATION_EXACT.md),
[lifetime](BULLET_CONTROLLER_LIFETIME_EXACT.md) and
[stage reset](BULLET_STAGE_RESET_EXACT.md) retain their complete comparisons.
Generate overall progress from canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Next useful work

WeaponStone enable and reset are exact. The 134-byte configure_from_record
body still needs its actual four delegates reconstructed (`0x00534420`,
`0x005347D0`, `0x005344D0`, `0x00534600`) and their record getter roles reviewed.
Use a bounded attested Ghidra query. The saved-state pointer reader remains
an opaque non-owning play interface. WeaponStone disable is already exact
(20 bytes).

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
the unchanged Infinite, Line, Particle and VM frontier pairs
remain in `build/gpt61-bullet-creation/`; unchanged Draw remains under
`build/gpt61-bullet-reset/`. The latest Dialogue frontier pair is
under `build/gpt61-weapon-stone-activation/`; Phase and Progress are now canonical
in `build/gpt61-weapon-stone-effect-scopes/`. Other canonical products retain
their existing paths. Preserve supplied `../game_exe/`, pinned tools, this game's
Wine prefix and Ghidra project.
