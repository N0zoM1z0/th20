# StoneMenu draw and stock counts

[`StoneMenuInfo::draw`](../../src/StoneMenuDraw.cpp) at `0x005189C0` matches
all 3,704 body bytes under MSVC 19.44.35211 x86. The 13-byte registration
bridge at `0x0051B4B0` passes the unchanged owner to `draw()`. The routine
compares state against 3 and 4; it has no switch table or disjoint EH.
The complete replay aligns 943 instruction heads, 62 direct branches, and
232 relocations (133 REL32 and 99 DIR32).

State 3 uses four two-coordinate `Vector3` values for the category-zero
view. In the other category views, it converts the animation's world
position by the current window scale, draws the name and description, and
resizes the backing animation. State 4 keeps querying the live category
when selecting the eight- or nine-row limit. For each choice it reads both
stock counts, caps the displayed difference at nine, and lets the mode-4
availability test override the text color. It retains the original label
order and resets the text style on exit.

The name-row expressions must preserve both their grouping and the live
cursor/player reads. Regrouping the addends changed the order of the
progress and player calls and propagated register differences into the
description loop. A candidate with flat addition emitted 3,699 bytes. The maintained expressions reproduce the
native LEA operands without extra captures.

The complete 116-byte read-only extent starts at `0x00574EEC`: nine colors
and ten eight-byte `std::string_view` records. Its ten pointer relocations
bind the adjacent Shift-JIS digit strings at `0x00574F60`. The digit
payloads, terminators and original four-byte alignment, plus the three
separate stock label strings, were checked independently. This palette
is byte-identical to the [update palette](STONE_MENU_UPDATE_FRONTIER.md),
but it has a different address. A typed pair of arrays preserves the native
36-byte displacement from the palette to the first digit view; separate
array definitions inserted four extra alignment bytes in the COFF object.

`ProgressSaveManager::continue_statistic` (`0x004BD610`) and
`used_stone_count` (`0x0051B970`) both lock slot 20, verify metadata, and
read a selected counter. The first reads `ProgressMetadata::stones` at
`+0x168` through unchecked `operator[]`; the second uses `used_stones`
at `+0x18C` through `std::array::at`. Both 151-byte bodies and both
40-byte leaves compare exactly. Their shared lock-guard cleanup and
handler occupy 52 bytes including alignment, and the unwind table and
FuncInfo occupy another 44 bytes. The compiler-owned contributions get no
separate authored credit.

Evidence: `.analysis/gpt62-stone-menu-update/draw/maintained-replay.log` and
`maintained-counts.log`. Six units passed on the two new providers. The
changed-header replay passed 2,373 units across 695 providers, and the
staged objects and original receipts were installed and re-attested.
The later input-macro rename in `StoneMenuUpdate.cpp` replayed only its
two units and preserved the update palette. See `draw/closure/`.
