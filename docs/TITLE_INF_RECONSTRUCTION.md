# TitleInf member reconstruction

`TitleInf` (`game/title.cpp`, vtable `0x574FBC`, 0x5978 bytes) is the title-screen
task, in `src/TitleInf.cpp` and `src/TitleInf.hpp`. The sections below follow the
checkpoints in order (CLAUDE/TITLE-01 to TITLE-14 and BIG-01); each records what
was matched and the compiler findings needed to match it.

## Status

Matched: the small members (`set_mode`, `set_substate`, `spawn_handle`,
`interrupt_and_clear_handle`, `interrupt_handle`, `retire_handle`, `send_event*`,
`handle_alive`, `find_child`, `release_title_file`, `enable`, the callback bridges,
`load`, `select_entry`), both dispatchers (`update_frame` `0x0051E3C0`, `draw_frame`
`0x0051F220`), every draw used by `draw_frame`, the background wave, and these update
substates: main menu, options, help, difficulty, character, stone select, practice
select, spell select, spell practice, music room, three-option and resume menus.

Pending update substates. Each is declared in `TitleInf.hpp` and bound by address
in the dispatcher. Blockers are the callees with no declaration yet:

| Address | Substate | Unresolved callees |
| --- | --- | --- |
| `0x005223E0` | `update_score_entry` (2,604 bytes) | `0x0052CE80`, `0x004E1FD0`, `0x0050F170` |
| `0x00523440` | `update_replay_list` (3,189 bytes) | `0x0052C220` (calls the string helper `0x00425A00`), `0x0052C300` |
| `0x00524C10` | `update_player_data` (3,019 bytes) | `0x0052CE80`, `0x004886B0` |
| `0x00526A90` | `update_replay_save` (3,394 bytes) | `0x004E1FD0`, `0x00508310`, `0x00509280`, `0x0052C220` |
| `0x0052A8A0` | `update_achievements` (3,017 bytes) | `0x004A1010`, `0x004DEC30`, `0x004DEC50` |

Also pending: `load_music_room` (`0x0051F890`, the music-room loader task),
`create_background_mesh` (`0x0052C030`) and `0x0051F490`. Find leaf owners with
`scripts/ghidra.py decompile` and the manifest's existing `target =` bindings. Many
"unknown" leaves are folded bodies already bound under another name.

## Layout

The task base is `TaskInfo` (16 bytes). Typed members, with the constructor
`0x0051DB00` as the main evidence:

| Offset | Member |
| --- | --- |
| +0x10 / +0x14 | `title.anm` / `title_v.anm` files |
| +0x18 / +0x1C / +0x20 | mode, previous mode, substate |
| +0x24 / +0x70 / +0xBC / +0x108 | four `Cursor`s (constructor `0x004AEF00`) |
| +0x154 | mode `Timer` |
| +0x164 / +0x390 / +0x394 | 139 slot handles, `handle_390`, 16 entry handles |
| +0x3D4 / +0x454 / +0x474 | music-room track (32) and comment (8) handles, demo animation handle |
| +0x478 | `std::atomic<bool> music_loaded` |
| +0x47C..+0x48C | music-room counts, selected/previous track, spoiler flag |
| +0x490 / +0xC90 / +0x14D0 / +0x56D0 | track files, titles, comments, scroll offset |
| +0x56D4..+0x5740 | replay-name entry (name, length, `name_entered`, name cursor, slot) |
| +0x5740 | `std::array<ReplayRecord*, 100>` |
| +0x58D0 / +0x58D4 | music-restart frames, title flag bitfields |
| +0x58D8 / +0x58DC / +0x58E4 | confirmed selection, selected row, five entry spells |
| +0x58F8 / +0x5900 | player-data spell flag, selected trophy |
| +0x5904 / +0x5914 | shake and confirm-flash Timers |
| +0x5924..+0x593C | background mesh and wave colors |
| +0x5960 / +0x5964 / +0x5968 | last stone, last stone-menu page, music `Worker` |

The remaining `unresolved_*` byte runs are unread by any matched body.

## Findings

- **A scope boundary produces the native NOP.** In `interrupt_and_clear_handle`,
  the native code has a NOP between the interrupt call and the slot reset.
  Enclosing the first statement in a block, or in `if (true)`, emits it. Two
  plain statements do not. The source uses a block.
- `handle_alive` is the plain `return resolve_handle(...) != nullptr;` with an
  `int32_t` result. The stack temporary comes from the bool-to-int conversion.
- `spawn_handle` relies on C++17 assignment ordering: the returned handle is
  evaluated before the indexed slot, as in the native code.

## Shared accessor batch

A second checkpoint added 24 shared callees that the title substates and other
menus use. They are declared in six headers, so one cold replay covers all of them:

- `Cursor`: `move` (`0x004BFA00`, 198 bytes) and its wrappers `next`/`prev`
  (`0x004BF020`/`0x004BF040`, 24 bytes each). `next`/`prev` are called by 21 menu
  bodies, always with an ignored zero argument. Also `forward`/`back`
  (`0x004E2000`/`0x004E2020`) and two `exclude` overloads (`0x0051D790`/`0x0051D810`).
- `Session`: ten accessors for +0x74, +0x7C, +0x80, +0x2BC and flag bits 5/6.
  A `flag56_fields` bit-field view reproduces the native masked writes.
- `AsciiInf` (`TextLine.hpp`): setters for +0x1A1DC, +0x1A1E4 and +0x1A1C8.
- `InputInf::keyboard_device`, `ProgressSaveManager::has_saved_metadata` and the
  two StoneMenuInfo state predicates.

The four 0x4C records at TitleInf +0x24..+0x108 are `Cursor`s
(`sizeof(Cursor) == 0x4C`), and `0x004AEF00` is the Cursor constructor.

Two findings came out of this batch:

- **Signed metadata count.** `has_saved_metadata` compares the metadata count at
  +0x124280 with `jle`, so the field is now `int32_t`. The constructor's zero
  store is unchanged.
- **Unsigned `exclude` overload.** The two `exclude` bodies are identical except
  for the vector `push_back` overload they call. An `int32_t` argument binds
  `push_back(const int&)` (`0x0052CBD0`). A `uint32_t` argument is converted to a
  temporary int and selects `push_back(int&&)` (`0x004E67B0`). The second overload
  therefore takes an unsigned parameter.

## Loader, entries and title progress queries

A third checkpoint added seven more members (1,493 bytes):

| Address | Member |
| --- | --- |
| `0x0051F3C0` | `TitleInf::load`: registers the callbacks and loads `title.anm` (+0x10) and `title_v.anm` (+0x14) |
| `0x0051FD80` | `TitleInf::select_entry`: highlights one of the five `entry_handles` (+0x394) and sends title events for `entry_spells` (+0x58E4) |
| `0x0052CB30` | `TitleInf::spell_group_attempted` over the `-1`-terminated groups at `0x5AF220` |
| `0x0051F310` | `title_sample_keyboard` |
| `0x0052C870` / `0x0052C320` / `0x0052C440` | ProgressSaveManager `any_configuration_available`, `pop_metadata`, `profile_statistic` |

Findings:

- **The 64-byte interval is a value stack.** `pop_metadata` decrements the count
  at +0x124280 and reads the interval at +0x124284 with `std::array::at` on 4-byte
  elements. The interval is therefore a `std::array<std::uint32_t, 16>`.
- **`second` is a `std::array`.** `profile_statistic` indexes
  `ProgressStatistics::second` (+0x76D4) through `std::array::operator[]`, so it is a
  `std::array<std::uint32_t, 7>`. Both type changes left the existing constructors
  exact.
- **The progress queries need /sdl and /EHsc.** All three hold lock 20 and have
  EH frames and a strict-GS cookie for the lock guard. They live in
  `src/ProgressTitleQueries.cpp` with that profile. `ProgressSaveManager.cpp`
  lacks /sdl and comes out 13 bytes short.
- **Two `this`-unused members.** `0x0052CB30` (called from `0x005284F0` with the
  title receiver) and `0x0051E100` take a receiver they never read. `0x0051E100` is
  called on a one-byte stack object, so it is a lambda `operator()` that belongs
  with its parent `0x0051ED90`.
- The keyboard sampler's native layout is `if (enabled) { ...; return 1; } return 0;`.
  Starting with an early `return 0` reorders the blocks.

## Title substate draws

The first three large title substates now replay exactly (3,998 bytes):

| Address | Member | Size |
| --- | --- | ---: |
| `0x005277F0` | `draw_replay_save`: the 25 replay slots, or the name-entry keyboard | 1,793 |
| `0x00528A50` | `draw_spell_practice`: five spell entries with score, capture and attempt counts | 1,380 |
| `0x00529B40` | `draw_practice_select`: six practice stages with their best scores | 825 |

Findings:

- **`TitleInf.cpp` uses `/fp:strict`.** `draw_replay_save` computes
  `320.0f - 108.0f` at run time. `/fp:precise` folds it and the body comes out 8
  bytes short. All 22 members also match under `/fp:strict`, so the whole source
  now uses it.
- **Replay types.** TitleInf +0x5740 is a zero-initialized
  `std::array<ReplayRecord*, 100>`: the constructor stores the first element, then
  memsets the rest. Its first 25 entries are the save slots. `ReplayRecord` keeps
  its summary pointer at +0x1C, read through the folded getter `0x00421810`.
  `ReplayInfo` (in `ReplayRecords.hpp`) types the name, timestamp, slowdown,
  character, shot, difficulty and stage fields that the list prints.
- `0x004AC270` is the UCRT inline `localtime_s`. The source calls the real
  function on a `std::tm`, value-initialized in the slot list and uninitialized
  in the name entry, as in the native code.
- **The original passes an extra argument.** In the slot list the format has
  three `%s` after the time, but the call passes four name strings (character,
  shot, difficulty, stage) before the slowdown. The source passes all four.
- **Signed spell defaults.** The spell-practice draw compares
  `progress_spell_defaults[spell] <= 4` with `jg`, so the table is now `int32_t`.
  Its manifest symbol changed from `3PAIA` to `3PAHA`.
- **Ambiguous constants and literals.** Some `__real@` constants and short
  literals occur more than once in `.rdata`. The bindings use the standalone,
  4-aligned narrow copy and reject copies inside float arrays or UTF-16
  strings. `"%s"` is a single pooled literal at `0x56E0E4`.

## Three-option menu, Cursor arithmetic and completeness queries

CLAUDE/TITLE-05 adds seven more bodies (2,011 bytes):

- `0x005265A0` `TitleInf::update_three_option_menu` (1,229 bytes, plus a
  five-entry jump table compared through `compare_size` 1,252). Confirm goes to
  mode 23 when the cursor is on entry 2, otherwise to mode 11. Cancel returns to
  mode 1.
- Cursor `operator+` (`0x0051E080`), `operator/` (`0x0051E0A0`) and `operator%`
  (`0x0051E0C0`), used on TitleInf's first Cursor. All three return `int32_t`;
  callers narrow the sum with `static_cast<std::int16_t>` (corrected in BIG-01).
- ProgressSaveManager `statistic_in_all_profiles` (`0x0052C4F0`),
  `statistic_complete` (`0x0052C640`) and `any_player_configuration_available`
  (`0x0052C7B0`), each under lock 20.

Findings:

- **Channel-0 input checks are a macro.** The menu reads input through
  `!((0 & 1) == 1 || !process_input_views[0]) ? view->query(mask) : 0`. The /Od
  build still evaluates the constant-false channel test (`xor; jne`), as in the
  exact `GameControllerFrame` body. The source keeps this as a local
  `TITLE_INPUT` macro.
- **Each confirm/cancel branch has its own `break`.** Two consecutive `jmp`s to the
  function end show that each branch contains a `break`, followed by the
  case's own trailing `break`.
- `std::int32_t slot = 78;` is a real non-const local; a `const` local would
  fold into immediates.
- Jump-table entries bind as `$LN` label offsets within the same contribution.

## Resumable seven-entry menu

CLAUDE/TITLE-06 adds `TitleInf::update_resume_menu` (`0x00528FC0`, 1,104 bytes
plus a five-entry table, `compare_size` 1,124) and `Cursor::clear_exclusions`
(`0x004E68A0`, the folded `pmr::vector<int>::clear` at `0x00497F40`). When the
stage-entry mode is 5, the menu restores the saved selection at `0x5B0A54` and
jumps straight into the confirm tail inside case 3. That jump is a real `goto`
to a label in the case-3 `if` block. Two consecutive `jmp`s to the label are
MSVC's own output for that `goto`. Confirm and cancel store the cursor at
`0x5B0A50`; confirm then records it at TitleInf +0x58D8 and sets mode 19.

## Difficulty menu and the shared-header batch

CLAUDE/BIG-01 batches the shared-header additions that several pending bodies
needed, so the large include closures replay once:

- `Timer::minus` (`0x00466A00`), `Animation::set_scale_mode` (`0x004614E0`),
  `AnimationHandle::set_flag0_recursively`/`clear_flag0_recursively`
  (declarations bound to `0x0044FA30`/`0x00450120`), the sixth
  `AnimationCallback` virtual slot, `Session::set_player_field_08`/`_0c`
  (`0x0050A3E0`/`0x0052CF40`) and `PlayerRecord::set_field_08` (folded at
  `0x0049C4E0`).
- First consumers: `TitleInf::update_difficulty_menu` (`0x00521BC0`, 2,047 bytes
  plus a five-entry table, `compare_size` 2,068), `EffectMenuWindowInf::configure`
  (`0x00461310`) and the ShortLine3 effect (constructor, update, draw, segment
  draw and factory).

Findings:

- **`Cursor::operator+` returns `int32_t`.** Callers narrow the sum with
  `static_cast<std::int16_t>`. With an `int16_t` return the difficulty menu was
  four bytes long, because `(cursor + 7) + 6` then sign-extends before the
  second addition. Existing callers are unchanged.
- `0x0052CF40` is `contexts[0].player_record()->set_field_0c(value)`. Its callee
  `0x00412DC0` is the folded body shared with `FunctionChainNode::set_before_insert`.
- The difficulty menu's stage-entry shortcut is another real `goto` into the
  case-3 confirm block.

## Title substates, style reset and progress unlock

CLAUDE/TITLE-07 adds eighteen bodies (14,097 bytes):

| Address | Body |
| --- | --- |
| `0x00521060` | `update_character_menu` (2,886 bytes, table `compare_size` 2,908) |
| `0x0051ED90` / `0x0051E100` | `update_background_wave` and its `fade` lambda |
| `0x0051FEB0` | `draw_spell_list(group, row, entries, selected)` |
| `0x005284F0` | `update_spell_select` (1,355 bytes, `compare_size` 1,376) |
| `0x00520C80` | `draw_music_room` |
| `0x00522E20` | `draw_score_entry` |
| `0x005257F0` | `draw_player_data` (3,502 bytes) |
| `0x0051F220` | `draw_frame` (175 bytes plus jump and index tables, `compare_size` 239) |
| `0x004E67E0` | `AsciiInf::reset_style` and its five setters at `0x004E6920`-`0x004E6AF0` |
| `0x00519840` / `0x004DFAD0` | `StoneMenuInfo::close` / `stone_name` |
| `0x0051E1C0` | `ProgressSaveManager::unlock_all` (lock 20) |

`0x0046C210` (`game/ascii.cpp`, 1,823 bytes) is declared as the variadic
`AsciiInf::render_japanese_format(const Vector3&, std::string_view, ...)` and bound
by address. Its callers pass the format as a by-value `string_view` constructed in
the argument area. `draw_frame` also dispatches to the pending mode 1, 12 and 23
draws (`0x0052A700`, `0x005240D0`, `0x0052B480`), declared and bound the same way.

Layout found on the way: the music room occupies TitleInf +0x47C..+0x56D4 (track
and comment-line counts, selected track, spoiler flag, 32 titles of 0x42 bytes and
32×8 comment lines). The background mesh and wave state are at +0x5924..+0x593C,
and the player-data mode flag is at +0x58F8. In the shared headers,
`ProgressScore::stage`/`continues` are signed bytes (`movsx`),
`ProgressStatistics` starts with an unsigned 64-bit play time (`__aulldiv`) and a
`std::array<uint32_t, 7>`, and `ProgressMetadata` +0x36 is a `std::array<uint8_t, 32>`
of heard tracks.

Findings:

- **A braced header block.** Both score views open with
  `{ render name; StoneMenuInfo* stones = ...; render stone; reset_style(); }`. The
  `nop` after `reset_style` is the scope end. Without the braces each body is one
  byte short. The two locals are evaluated before the second `Vector3` temporary,
  which is why they are named.
- **The character exclusion loop is unsigned.** The second
  `ProgressCharacters` loop calls `Cursor::exclude(uint32_t)` (`0x0051D810`), so its
  variable is `std::uint32_t`. The two overloads differ only in the call target,
  so the structural score cannot see this; the canonical replay caught it.
- Arguments still evaluate right to left. A `string_view` argument is constructed
  in place after the arguments to its right, and a `Vector3` temporary is built
  when its position is reached.
- The wave's alpha and color words feed a captureless lambda; MSVC calls its
  `operator()` as `__thiscall` on a one-byte stack object.
- Constants: the 30.0f operand uses the shared `native_thirty` copy at
  `0x0056F280`, `"_"` reuses the replay-save binding at `0x00572524`, and the single
  `__real@43300000` COMDAT (176.0f) is `0x0057566C`.

## Main menu and achievements

CLAUDE/TITLE-08 adds `draw_main_menu` (`0x0052A700`), `draw_achievements`
(`0x0052B480`), `trophy_text::line`/`title` (`0x0052F4E0`/`0x0052F540`) and
`ProgressSaveManager::trophy_unlocked` (`0x0052CA70`, lock 20), 1,776 bytes in all.

- The main menu passes two Timers at TitleInf +0x5904 (shake step) and +0x5914
  (confirm flash) to the cdecl entry styler `0x0046B590`, declared as
  `style_menu_entry` and bound by address. The TitleInf constructor builds both
  Timers.
- `ProgressMetadata` +0x68 is `std::array<uint8_t, 128> trophies`, read through the
  bounds-checked `at` (`0x0052C1B0`). `trophy_unlocked` returns `int`
  (`test eax, eax` at both callers).
- The trophy messages are a `Message*` table at `0x005C685C`; an entry whose `id`
  differs from its index is unused.

## Replay list

CLAUDE/TITLE-09 adds `draw_replay_list` (`0x005240D0`, 2,877 bytes),
`ReplayRecord::version_text` (`0x0050A220`, in the new /sdl source
`src/ReplayRecordAccess.cpp`) and `PlayerTable::score` (`0x0052C400`).
`ReplayRecord::stage` is declared and bound to `0x00488770`, whose canonical owner
is the existing card archive view accessor (`card_time_alternate_archive_41`).
With it, every mode handled by `draw_frame` has a matched draw.

- `ReplayInfo` gains a flag byte at +0xA (bit 1 marks a spell-practice replay, printed
  with its spell number at +0xFC), the final score at +0x18 and the continue count at
  +0xF8. `ReplayRecord` holds `std::array<ReplayStageSlot, 8>` at +0xE8 (0x2C bytes
  each, state pointer at +0x10). Each `ReplayStageState` carries the stage-start
  `PlayerTable` at +0x70.
- The row formats are a five-entry table at `0x005B0A74`: game, empty, user file,
  empty user file and spell practice. The user-file format has one more `%s` than
  the native passes arguments for; the source keeps the native argument list.
- The selected-replay summary in substate 4 is a braced block; the `nop` after
  `set_shadow(1)` opens it. Without the braces the body is one byte short.
- `version_text` copies with `std::memcpy`. The CRT memcpy/memmove body at
  `0x00543E20` is already bound as `_memcpy`.

## Update dispatcher

CLAUDE/TITLE-10 adds `TitleInf::update_frame` (`0x0051E3C0`, 2,412 bytes plus a 25-entry
table, `compare_size` 2,512). It waits for a scene task at `0x005C49E8` (finished bit at
+0x20 bit 3, `0x0052C730`), plays a demo replay after 1,800 idle frames, restarts the
title music 30 frames after mode 0 armed it, and dispatches each mode. The pending
update substates are declared on TitleInf and bound by address; their names follow
the matching draws (see the header). TitleInf +0x58D0 counts the restart frames and
+0x58D4 holds the title flags.

- **Mode 0 routes with real `goto`s.** By stage-entry mode it ends in the score
  entry (3), main menu (0/1), replay list (2), achievements (6), character menu (5)
  or difficulty menu (4). Each target is a label after its case label. The
  mode-1 route also jumps explicitly; only mode 0 falls through into case 1. The
  jump pattern (`goto` `jmp` plus one exit `jmp` per nesting level) gives the order.
- `0x0051E170` is `std::random_device::operator()`. The seeding block is
  `{ std::random_device device; ...seed(device()); stone_menu_info()->enable(); }`;
  the `nop` after the virtual call is that block's end.
- Mode 24 calls `0x00412540`, a folded `return 0` body, as the empty substate
  `update_unused`.
- The demo loader `0x0050A8E0` (`game/replay.cpp:188`) is declared as `load_replay`,
  and `Session::set_field_70` (`0x0050A4A0`) is declared and bound.

## Main-menu update

CLAUDE/TITLE-11 adds `TitleInf::update_main_menu` (`0x00529E80`, 2,061 bytes plus three
jump tables, `compare_size` 2,164).

- The title flags at +0x58D4 are bitfields: bit 1 is read with `shr; and`, not a
  mask. Bit 0 reads identically in both forms, so `update_frame` was unaffected.
- The cancel branch jumps into the confirm switch's case 9 with
  `if (cursor == 9) { goto quit; } else { ... }`. With the `quit:` label on case 9,
  MSVC reproduces the native layout, including the case-9 exit straight to the
  function end.
- Saved metadata events create a notice task (`0x004DFB90`, `game/notice.cpp`,
  declared as `create_notice`). The popped event is a named local. The notice task at
  `0x005C5B38` is polled through `0x00426370` (+0x90).
- TitleInf +0x474 is an AnimationHandle (the constructor builds it). The menu spawns
  it from the `title_v` file after 120 frames.

## Option and help updates

CLAUDE/TITLE-12 adds `update_options` (`0x00520FB0`, mode 3) and `update_help`
(`0x005204C0`, mode 17, previously declared as `update_mode_17`). Both write `substate`
directly instead of calling `set_substate`. The option and help task creators
(`0x004E1080`, `0x004BFC70`) and the help task's `+0xA8`/`+0xAC` accessors are declared
and bound by address.

## Music room, practice select and their shared headers

CLAUDE/TITLE-13 adds `update_music_room` (`0x005205D0`, `compare_size` 1,708),
`update_practice_select` (`0x00529430`, `compare_size` 1,796) and
`AnimationHandle::interrupt_plus_7` (`0x0051C6B0`). The shared-header changes ride
in one replay:

- `Worker::start(Owner*, Function, Argument&&)`. The music room starts its loader
  (`load_music_room`, `0x0051F890`) with `static_cast<void*>(nullptr)`. A named
  `void* argument` would be address-taken, and /sdl strict GS then adds a cookie the
  native lacks. Lvalue callers such as ProgressSaveManager still pick the `Argument&`
  overload. The TitleInf instantiation folds into `0x0050AB10`.
- `EffectInfo::spawn_effect_variant` takes `const EffectParameters*`: the practice
  select passes a null pointer. The effect-table callback type is pointer-typed too,
  matching the effect factories. The spawners compile unchanged.
- `EffectInfo::ready_value` (+0x38, folded `0x00438520`) and `Graphics::fade_music`
  (`0x004D99D0`) are declared and bound.

Findings:

- **The cancel check is a separate `if`.** Both the confirm and cancel branches of
  the music room end in `break`. With `else if`, MSVC adds a jump over the else that
  the native lacks. Without the `break`, the confirm branch's exit lands on the
  trailing `break` instead of the switch end. Both mistakes are 2–4 byte differences
  in jump displacements, which the structural score does count.
- The practice stage shortcut reads VK codes `'1'`–`'9'` (0x31–0x39) when
  `title_sample_keyboard` returns 0, otherwise DirectInput codes 2–10, from the key
  buffer at `0x005C6148`.

## Spell-practice and stone-select updates

CLAUDE/TITLE-14 adds `update_spell_practice` (`0x00527F00`, `compare_size` 1,520) and
`update_stone_select` (`0x0052B8E0`, mode 7, previously declared as `update_mode_7`,
`compare_size` 1,864). `Session::set_practice_spell` (`0x0050A7F0`, +0x88 member) and
`StoneMenuInfo::page` (`0x0051BB90`) are declared and bound. TitleInf +0x5960/+0x5964
hold the last shown stone and stone-menu page; the constructor sets both to -1.

- Stone select's stage-entry shortcut (entry modes 4 and 5) is a `goto confirm` into
  the `else` branch of case 3's `if (!session.field_70_nonzero())`. Small
  `switch` statements on the stone-menu page lay out their bodies in source order
  (2, 1, 0) after value-ordered compares.
- Both functions share the practice fade-out of `update_practice_select`.

## Still open

- `TaskInfo` has a fourth virtual slot that the source does not declare. In
  TitleInf's vtable it is `0x0052CF70`, which returns 0x5978, the object size.
  Adding it touches `TaskInfo.hpp` (388 canonical objects). Only two authored
  bodies of this kind are pending, so it waits.
- `0x0052CE80` calls `0x00464510` with `this` at TitleInf +0xE4, which is +0x28
  inside the Cursor at +0xBC (inside its selection-history deque). The constructor
  confirms all four Cursors, so the receiver type is unresolved. `0x00524C10`
  waits on it; its other callees (`unlock_all`, `StoneMenuInfo::close` and the
  spell-kind counter `0x004886B0`) are now known or trivial.
