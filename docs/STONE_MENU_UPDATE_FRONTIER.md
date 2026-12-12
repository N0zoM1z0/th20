# StoneMenu update boundary

The 8,686-byte routine at `0x005167B0` is the `StoneMenuInfo` update. The
initializer at `0x00519960` registers `0x0051B1D0` with the original object
and priority 27. The entire 13-byte callback loads its first stack argument
into ECX and calls `0x005167B0` without adjustment. The update increments
`age` at `+0x18`, then reads `state` at `+0x210F4`, consistent with the
[maintained owner](../src/ItemResourceOwners.hpp) and the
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

Begin with states 2 and 1 in their native physical order. State 2 waits
until age 20, publishes state 3, and resets age before touching the
animation handles. It sends category plus 7 to `+0xC4`, then cancels
`+0xCC` and `+0xD0`. A positive category spawns two `stone` scripts using
fresh cursor reads (category plus 15 and category plus 19). The slot
table, decoded instructions and ordered calls are in
`.analysis/gpt62-stone-menu-update/`. The update body is still source-open.
