# TH20 — remaining authored reconstruction work

This is the current bounded work queue, not a historical list of every prior
frontier. Both rows already have maintained C++ source. None has an
authored exact match unit. The live source of truth is `config/functions.csv`,
`config/function-origins.csv`, `config/matches.csv` and `config/match-units.toml`.

    scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size

## Open physical functions

| Address | Bytes | Maintained source | Actual blocker |
| --- | ---: | --- | --- |
| 0x0044ADD0 | 586 | `AnimationRendererCenteredText586.cpp` | Full-length candidate; native advance/strlen ordering and SSE spill schedule still differ. [Centered text](evidence/ANIMATION_RENDERER_CENTERED_TEXT_586_NATIVE_FRONTIER.md). |
| 0x0044B020 | 578 | `AsciiTextRender578.cpp` | Full length and all 19 relocation positions match; five ordinary SSE operand bytes differ. Natural unsigned strlen conversion is already maintained. [ASCII text](evidence/ASCII_TEXT_RENDER578_NATIVE_FRONTIER.md). Native multiplies with the length register as destination (`mulss xmm0,xmm1`) after spilling the width term; operand swaps, association, literal 2.0f/1.0f, `/fp:strict`/`fast`, inline call arguments and strlen intrinsic pragmas all keep the left-operand destination or reorder the call. |
| **Total** | **1164** | | **2 game-authored nonexact functions** |

All extents are physical game bodies, not necessarily entire COFF contributions.
The four formerly missing source-present registrations were reconciled from
the maintained definitions; no match credit was added.

## Text width evaluation order (both remaining rows)

Both renderers compute a glyph-width offset with one `strlen` call. The
native order is right-to-left throughout: the width term `W = glyph*2-1` is
evaluated and spilled first, then `LEN = (float)strlen(...)`, then
`LEN * W` with LEN as destination, then the left operand of the final
subtraction (`extent` in ASCII, `extent / 2` in the centered text). The
pinned 19.44 compiler instead evaluates a binary operator left to right
unless the left operand is a plain memory leaf: `LEN * W` evaluates the call
first, and `W * LEN` makes W the destination; in the centered text it also
evaluates `extent / 2` before the call.

Rejected controls (2026-12-14, `.analysis/claude-ascii/`): 144 combinations of
operand order, association, five LEN conversion spellings, three W spellings,
literal or global constants and `/fp:precise|strict`; `/fp:fast`,
`/fp:contract`, `/std:c++17|latest` (C++14 cannot build the `std::pmr`
headers), `/Oi`, `#pragma function|intrinsic(strlen)`, `__builtin_strlen`
(inlined), inline call arguments, volatile or mutable constants, user-defined
length functions, and front-end/debug switches (`/permissive`,
`/Zc:twoPhase-`, `/Zi`, `/Z7`, `/JMC`, `/RTC1`, `/d2SSAOptimizer-`). None
changes the order. A source construct that 19.44 evaluates right-first
(assignment, compound assignment or call arguments) would add stores or
calls that the native does not have.

Compiler version is unlikely to explain it. The companion `custom.exe` Rich
header lists C++ objects from 19.44.35211 (the CRT/STL libraries are 35207),
and it was linked one day before the game with the same 14.44 linker. A
diagnostic-only compile with the 17.13 toolset (19.43.34808, from the pinned
manifest via `.analysis/claude-alt-compile.py`) gives the same order and the
same five differing bytes. Helpers marked `[[msvc::forceinline]]` or called
under `[[msvc::forceinline_calls]]` are not inlined at `/Ob0`, although their
right-to-left argument evaluation reproduces the native W-before-LEN prefix.

## Recommended next investigations

For the text roots, prefer genuine local/object or expression
models over repeated equivalent spelling experiments. The Sound worker's
two-field local state and Animation-list sentinel composition are successful
examples of correcting the actual source model.

The final eight-byte origin-review entry at 0x0040B280 is separate from the
twelve authored gaps; see [final shared roles](evidence/ORIGIN_FINAL_SHARED_LIFETIME_ROLES_REVIEW.md).
The [Ascii SDK copy chain](evidence/ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md) and
[glyph PMR helpers](evidence/GLYPH_OFFSET_PMR_FIVE_PARENTS_NATIVE_FRONTIER.md) are
library/compiler frontiers, not additional authored gaps.

## Closed checkpoints

Do not use old NONEXACT notes to reopen the exact Animation VM, Animation Draw,
Enemy ECL dispatch, Bullet commands, Dialogue VM, Player state frame, Enemy
damage frame, particle grid, or Front frame. The [list sentinel leaves](evidence/INTRUSIVE_LIST_SENTINEL_COMPOSITION.md),
three Vector2 array constructor units, and [Sound worker](evidence/SOUND_NOTIFICATION_WORKER244_EXACT.md)
also supersede the earlier open claims. The 1,063-byte early stage pass
at 0x00472D10 is exact: its fog-clear HRESULT is consumed by an empty
`FAILED` condition, which removes the post-call NOP that a discarded call
statement emits before the `else` jump. The 626-byte FrontInf dialogue
setter is exact with an inline x87 `finit` under the AGENTS.md x87 exception.
`EnemyID::position` (61 bytes) is exact: its fallback is the function-local
zero Vector3 at 0x0057038C, which only this helper reads. The 67-byte
LaserRuntimeState factory is exact: MSVC `/sdl` emits `__autoclassinit2` only
for a `class`-key type with a pointer reachable through `class`-key members
(see [Laser runtime state](evidence/LASER_RUNTIME_STATE_RECONSTRUCTION.md)). The 135-byte
Stone controller factory is exact with `class`-key `IntrusiveList` and
controller types and a user-provided constructor; see
[Stone creation](evidence/STONE_CONTROLLER_CREATION.md). The 2,949-byte PlayerShot
initializer is exact after correcting a 1.6f scale to the native 1.1f and
anchoring its auxiliary table by the rdata layout; see
[its frontier](evidence/PLAYER_SHOT_INITIALIZATION_FRONTIER.md). The 273-byte Bullet
draw loop is exact in ordinary COFF with a literal quarter-turn under
`/fp:strict`; see [Bullet draw](evidence/BULLET_DRAW_GROUP_FULL_SOURCE_FRONTIER.md). The 104-byte polygon outline is exact once both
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
variable or moving `break` out of its block did not. The [stage object-layer checkpoint](evidence/TH20_RECONSTRUCTION_FOCUS.md)
remains locally exact. Factory acceptance and whole-game linkage remain separate.
