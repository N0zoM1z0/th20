# Stone menu startup and lifetime

`StoneMenuInf::initialize` (`0x00519960`) matches 1,836 bytes and 73 relocations. It selects the view, loads `stone.anm` in slot 24, registers update/draw at priorities 27 and 55, and reads `stonetext.txt`. The parser uses PMR strings and an input stream with a polymorphic allocator. It strips CR and form feed, recognizes `@` keys, skips empty/comment lines, and stops at the backslash marker. Base stones share four name rows; extra entries own one. Each entry has five description rows.

The 88-entry `std::string_view` catalog at `0x005742E0` matches all 704 bytes and 88 literal relocations. The 2,814-byte body at `0x00514750` is the STL's `to_array` copy expansion, not an authored initializer; it and the 61-byte forwarder match separately. The parent stream unwind matches at `0x0056AC90` (85 text and 68 metadata bytes).

The constructor and destructor match the global `StoneMenuInf` RTTI. `th20::StoneMenuInfo` remains the source alias. The factory publishes `process_stone_menu` only after initialization succeeds; the release function retires it and clears that slot. The destructor removes both callbacks, retires the first four menu handles, then releases animation file slot 24. The dtor comparison includes its five emitted `INT3` bytes. The three-slot vtable and derived RTTI match (116 bytes, 12 relocations), along with the scalar deleting wrapper and the ownership unwind (81 text and 80 metadata bytes). The already exact enable and two callback heads are not counted again.

The two new providers passed all eight canonical comparisons. The changed `SceneResources.hpp` and `ItemResourceOwners.hpp` declarations affected 49 existing objects; all 222 comparisons passed. Fresh update/draw objects also reproduced the separate color palettes and the 116-byte draw-style block with its digit strings.

Evidence: `.analysis/gpt62-stone-menu-initialize/{initialize.c,lifetime.c,StoneMenuInitialize-proof.log,StoneMenuLifetime-proof.log,replay.log,owned-migrated.log}`. See also [Stone menu update](STONE_MENU_UPDATE_FRONTIER.md) and [draw](STONE_MENU_DRAW_RECONSTRUCTION.md).
