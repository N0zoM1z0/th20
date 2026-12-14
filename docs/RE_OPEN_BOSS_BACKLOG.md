# TH20 — remaining authored reconstruction work

This is the current bounded work queue, not a historical list of every prior
frontier. All five rows already have maintained C++ source. None has an
authored exact match unit. The live source of truth is `config/functions.csv`,
`config/function-origins.csv`, `config/matches.csv` and `config/match-units.toml`.

    scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size

## Open physical functions

| Address | Bytes | Maintained source | Actual blocker |
| --- | ---: | --- | --- |
| 0x00504E90 | 2949 | `PlayerShotInitialize.cpp` | Complete 2,972-byte contribution, including the switch table, agrees diagnostically. Auxiliary zero-only callback table and shared origin-vector identity require independent proof. [Extent controls](PLAYER_SHOT_INITIALIZATION_FRONTIER.md); [source](PLAYER_SHOT_INITIALIZATION_SOURCE.md). |
| 0x0044ADD0 | 586 | `AnimationRendererCenteredText586.cpp` | Full-length candidate; native advance/strlen ordering and SSE spill schedule still differ. [Centered text](ANIMATION_RENDERER_CENTERED_TEXT_586_NATIVE_FRONTIER.md). |
| 0x0044B020 | 578 | `AsciiTextRender578.cpp` | Full length and all 19 relocation positions match; five ordinary SSE operand bytes differ. Natural unsigned strlen conversion is already maintained. [ASCII text](ASCII_TEXT_RENDER578_NATIVE_FRONTIER.md). Native multiplies with the length register as destination (`mulss xmm0,xmm1`) after spilling the width term; operand swaps, association, literal 2.0f/1.0f, `/fp:strict`/`fast`, inline call arguments and strlen intrinsic pragmas all keep the left-operand destination or reorder the call. |
| 0x0047DB70 | 273 | `BulletDrawGroup.cpp` | Mixed-language LTCG diagnostic matches the linked body; no ordinary COFF exact unit. Direct angle-expression alternatives introduce extra spills. [Bullet draw](BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md). |
| 0x005117E0 | 135 | `StoneEnemyControllerLifetime.cpp` | 141-byte factory uses memset rather than native compiler preclear; list composition alone did not resolve the initialization ABI. [Stone creation](STONE_CONTROLLER_CREATION.md). |
| **Total** | **4521** | | **5 game-authored nonexact functions** |

All extents are physical game bodies, not necessarily entire COFF contributions.
The four formerly missing source-present registrations were reconciled from
the maintained definitions; no match credit was added.

## Recommended next investigations

For the text roots, prefer genuine local/object or expression
models over repeated equivalent spelling experiments. The Sound worker's
two-field local state and Animation-list sentinel composition are successful
examples of correcting the actual source model. For PlayerShot,
seek independent producer/consumer evidence; do not solve a compared
relocation to choose an otherwise indistinguishable zero object.

The final eight-byte origin-review entry at 0x0040B280 is separate from the
twelve authored gaps; see [final shared roles](ORIGIN_FINAL_SHARED_LIFETIME_ROLES_REVIEW.md).
The [Ascii SDK copy chain](ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md) and
[glyph PMR helpers](GLYPH_OFFSET_PMR_FIVE_PARENTS_NATIVE_FRONTIER.md) are
library/compiler frontiers, not additional authored gaps.

## Closed checkpoints

Do not use old NONEXACT notes to reopen the exact Animation VM, Animation Draw,
Enemy ECL dispatch, Bullet commands, Dialogue VM, Player state frame, Enemy
damage frame, particle grid, or Front frame. The [list sentinel leaves](INTRUSIVE_LIST_SENTINEL_COMPOSITION.md),
three Vector2 array constructor units, and [Sound worker](SOUND_NOTIFICATION_WORKER244_EXACT.md)
also supersede the earlier open claims. The 1,063-byte early stage pass
at 0x00472D10 is exact: its fog-clear HRESULT is consumed by an empty
`FAILED` condition, which removes the post-call NOP that a discarded call
statement emits before the `else` jump. The 626-byte FrontInf dialogue
setter is exact with an inline x87 `finit` under the AGENTS.md x87 exception.
`EnemyID::position` (61 bytes) is exact: its fallback is the function-local
zero Vector3 at 0x0057038C, which only this helper reads. The 67-byte
LaserRuntimeState factory is exact: MSVC `/sdl` emits `__autoclassinit2` only
for a `class`-key type with a pointer reachable through `class`-key members
(see [Laser runtime state](LASER_RUNTIME_STATE_RECONSTRUCTION.md)). The Stone
controller factory needs the same trigger, but its list member is the
`struct`-key `IntrusiveList`. The 104-byte polygon outline is exact once both
array addresses and a literal `16.0f` are written directly as call arguments:
MSVC then holds the scaled point index in ESI across `data()`. The 69-byte
Stone record append is exact: it keeps the dispatcher's raw `int` handle and
forwards those bytes as `Start`'s `EnemyID` argument through a reference cast.
An `EnemyID` parameter instead needs an `EnemyID` local in the dispatcher,
which moves its frame (`this` from -0x3F4 to -0x3FC). The 697-byte
`configure_graphics_device` is exact: MSVC /Od places a write-only local after
every other slot, so the first refresh probe must be read. An empty
`if (refresh_rate != 60) {}` emits no code and restores the native order
(-0x60, -0x64, -0x68, -0x6C); removing `[[maybe_unused]]`/`const`, hoisting the
variable or moving `break` out of its block did not. The [stage object-layer checkpoint](TH20_RECONSTRUCTION_FOCUS.md)
remains locally exact. Factory acceptance and whole-game linkage remain separate.
