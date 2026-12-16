# StoneMenu update reconstruction

[`StoneMenuInfo::update`](../../src/StoneMenuUpdate.cpp) at `0x005167B0`
compares all 8,686 body bytes and the full 8,716-byte contribution with
zero differences under locked MSVC 19.44.35211 x86, `/Od /Ob0 /GS /sdl`.
The initializer at `0x00519960` registers the exact 13-byte callback at
`0x0051B1D0` with the original object and priority 27. The callback loads
its stack argument into ECX without adjustment. The update increments
`age` at `+0x18`, then reads `state` at `+0x210F4`, consistent with the
[exact transition method](STONE_MENU_TRANSITION_EXACT.md).

The dispatch subtracts 1 and checks an unsigned bound of 6. Its seven
entries at `0x005189A0` are:

| State | Entry |
| --- | --- |
| 1 | `0x00516987` |
| 2 | `0x00516822` |
| 3 | `0x005169D5` |
| 4 | `0x005173BF` |
| 5 | `0x00517D0A` |
| 6 | `0x00517D6E` |
| 7 | `0x00518334` |

The complete contribution ends before `0x005189BC`: 8,686 body bytes,
two alignment bytes (`66 90`), and 28 table bytes. The four following
`INT3` bytes separate it from the draw routine at `0x005189C0`, which the
same initializer registers through `0x0051B4B0`. All seven table entries
carry HIGHLOW relocations. The PE decode finds 1,981 heads,
309 calls and 126 HIGHLOW sites including the table. Four jumps are
unreachable from the entry and table traversal: `0x00516985`, `0x00516CE0`,
`0x00517874` and `0x00517879`. Keep them in the owned body. The prologue
uses a `0x3EC` frame, saves ESI and checks a stack cookie; it does not
register a C++ EH frame.

The source keeps states 2 and 1 in their native physical order. State 2
waits until age 20, publishes state 3, and resets age before touching the
animation handles. It sends category plus 7 to `+0xC4` and cancels `+0xCC`
and `+0xD0`. A positive category spawns two `stone` scripts using fresh
cursor reads (category plus 15 and category plus 19). State 1 falls through
to the same input path. In state 4, selection confirmation and rollback
share the usage-count rebuild and exit. State 6 creates the gauges before
falling through into state 7, which updates their clipping, scale, particles
and player-position visibility.

Braced `Vector2` arguments and assignments preserve the three anonymous
scale temporaries in state 3. Spelling these as explicit `Vector2(...)`
expressions at the call sites introduced a pointer temporary and changed
the frame from `0x3EC` to `0x3F0`; naming the objects instead placed them
in the wrong stack region. The state-7 sparks use the existing Timer
remainder operator, not the separate `every()` method. Their color lanes
are locals, distinct from the two read-only palettes.

`stone_menu_update_8686` covers the body, alignment, table and all 435
relocations. The additional byte replay aligned all 1,981 instructions
and 103 direct branch destinations, including the four unreachable jumps.
It checked the `stone` string, all scalar constants and the SIMD sign mask
against their read-only payloads. The update gauge palette is a 36-byte
object at `0x00574EC8`; the identical draw palette at `0x00574EEC` has
separate xrefs and is not used here. The configuration palette at
`0x005745A0` comes from the transition provider. Both referenced palettes
match their full 36 bytes and carry no relocations.

The current evidence is in `.analysis/gpt62-stone-menu-update/`:
`canonical-root.json`, `maintained-shape.log`, `owned-data.log`, and
`palette-xrefs.tsv`. The changed-header replay passed 2,096 units across
633 providers, in addition to the four units on the new update and animation
providers; see `closure/closure-run.log` and `closure/install.log`.

Draw (`0x005189C0`, 3,704 bytes) and the paired progress queries are separate
native boundaries. The query at `0x004BD610` reads `ProgressMetadata::stones`
unchecked; `0x0051B970` reads `used_stones` through `std::array::at`. Both
lock slot 20 and verify metadata before reading the counter. A private probe
matches both 151-byte bodies and their shared lock-guard EH.
