# TH20 — remaining authored reconstruction work

This is the current bounded work queue, not a historical list of every prior
frontier. All twelve rows already have maintained C++ source. None has an
authored exact match unit. The live source of truth is `config/functions.csv`,
`config/function-origins.csv`, `config/matches.csv` and `config/match-units.toml`.

    scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size

## Open physical functions

| Address | Bytes | Maintained source | Actual blocker |
| --- | ---: | --- | --- |
| 0x00504E90 | 2949 | `PlayerShotInitialize.cpp` | Complete 2,972-byte contribution, including the switch table, agrees diagnostically. Auxiliary zero-only callback table and shared origin-vector identity require independent proof. [Extent controls](PLAYER_SHOT_INITIALIZATION_FRONTIER.md); [source](PLAYER_SHOT_INITIALIZATION_SOURCE.md). |
| 0x00472D10 | 1063 | `StageResourceRenderPasses.cpp` | 1,064-byte candidate; extra compiler NOP at +0x203 after the first Clear. Other 280 instruction heads and 61 relocation roles align. Scope and branch-exit experiments did not remove it. |
| 0x0041C730 | 697 | `GraphicsDeviceStartup.cpp` | Complete body length; seven differing stack displacement bytes at +0x198/+0x21B/+0x234/+0x274/+0x27F/+0x282/+0x285. The refresh-rate and COM-call temporary allocation order remains unresolved. |
| 0x004B9740 | 626 | `FrontInfDialogueCommand626.cpp` | Natural 623-byte candidate omits native WAIT/FNINIT. Thirty relocation roles agree. Do not add assembly or treat an omitted x87 reset as exact. [Front dialogue](FRONT_INF_DIALOGUE_COMMAND626_SOURCE_FRONTIER.md). |
| 0x0044ADD0 | 586 | `AnimationRendererCenteredText586.cpp` | Full-length candidate; native advance/strlen ordering and SSE spill schedule still differ. [Centered text](ANIMATION_RENDERER_CENTERED_TEXT_586_NATIVE_FRONTIER.md). |
| 0x0044B020 | 578 | `AsciiTextRender578.cpp` | Full length and all 19 relocation positions match; five ordinary SSE operand bytes differ. Natural unsigned strlen conversion is already maintained. [ASCII text](ASCII_TEXT_RENDER578_NATIVE_FRONTIER.md). |
| 0x0047DB70 | 273 | `BulletDrawGroup.cpp` | Mixed-language LTCG diagnostic matches the linked body; no ordinary COFF exact unit. Direct angle-expression alternatives introduce extra spills. [Bullet draw](BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md). |
| 0x005117E0 | 135 | `StoneEnemyControllerLifetime.cpp` | 141-byte factory uses memset rather than native compiler preclear; list composition alone did not resolve the initialization ABI. [Stone creation](STONE_CONTROLLER_CREATION.md). |
| 0x0045FAA0 | 104 | `AnimationPolygonMotionCall104.cpp` | 102-byte candidate; ESI lifetime across point-array data() call. Prior pointer/index/language variants do not reproduce native 104B. |
| 0x00512F60 | 69 | `StoneEnemyRecord.cpp` | Real EnemyID value-parameter construction and caller staging must agree with the exact 41,967-byte Enemy dispatcher. [Residual controls](RESIDUAL_EXACT_COMPILER_CONTROLS.md). |
| 0x004C7FD0 | 67 | `LaserRuntimeState.cpp` | 57-byte factory omits compiler preclear. Either pointer hypothesis at +0x30 or +0x34 matches, but no independent field identity chooses one. [Laser runtime state](LASER_RUNTIME_STATE_RECONSTRUCTION.md). |
| 0x004AADB0 | 61 | `StoneEnemyRecordUpdate.cpp` | Full ordinary bytes match; independent identity of the zero-vector fallback is unresolved. [Position leaves](ORIGIN_GAME_POSITION_AND_RANGE_LEAVES.md). |
| **Total** | **7208** | | **12 game-authored nonexact functions** |

All extents are physical game bodies, not necessarily entire COFF contributions.
The four formerly missing source-present registrations were reconciled from
the maintained definitions; no match credit was added.

## Recommended next investigations

For the Graphics and text roots, prefer genuine local/object or expression
models over repeated equivalent spelling experiments. The Sound worker's
two-field local state and Animation-list sentinel composition are successful
examples of correcting the actual source model. For PlayerShot and EnemyID,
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
also supersede the earlier open claims. The [stage object-layer checkpoint](TH20_RECONSTRUCTION_FOCUS.md)
remains locally exact. Factory acceptance and whole-game linkage remain separate.
