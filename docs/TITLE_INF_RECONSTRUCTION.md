# TitleInf member reconstruction

`TitleInf` (`game/title.cpp`, vtable `0x574FBC`, 0x5978 bytes) is the title-screen
task. Fifteen of its small members now replay exactly (873 bytes), in
`src/TitleInf.cpp` and `src/TitleInf.hpp`. They were chosen because they are the
most shared unknown callees of the title menu: the 20 title substate bodies
between `0x0051E3C0` and `0x0052B8E0` (1–3.5 KB each, about 45 KB) call them
repeatedly.

| Address | Member |
| --- | --- |
| `0x0051FD20` | `enable()` (vtable +0x04) |
| `0x0052CED0` | `set_mode` |
| `0x0052CE50` | `set_substate` |
| `0x0052CF80` | `spawn_handle` |
| `0x0052CC30` | `interrupt_and_clear_handle` |
| `0x0052CCD0` | `interrupt_handle` |
| `0x0052CDF0` | `retire_handle` |
| `0x0052CBF0` / `0x0052CC90` / `0x0052CD10` | `send_event_2` / `send_event_3` / `send_event` |
| `0x0052C750` | `handle_alive` |
| `0x0052C240` | `find_child` |
| `0x0052C1F0` | `release_title_file` |
| `0x0052C1E0` / `0x0052C210` | cdecl update/draw callback bridges |

## Layout

The task base is `TaskInfo` (16 bytes). The typed members are:

| Offset | Member | Evidence |
| --- | --- | --- |
| +0x10 | `AnimationFile*` | `spawn_handle` spawns `"title"` scripts through it |
| +0x18 / +0x1C / +0x20 | mode, previous mode, substate | `set_mode`; the 23-entry draw dispatcher at `0x0051F220` switches on +0x18 |
| +0x154 | mode `Timer` | reset by `set_mode` and `set_substate` |
| +0x164 | `std::array<AnimationHandle, 139>` | constructed by `0x0051DAA0` (count 0x8B), indexed through the folded `operator[]` at `0x00414580` |

The four 0x4C-byte records at +0x24/+0x70/+0xBC/+0x108 (constructor
`0x004AEF00`) and everything after +0x390 remain untyped bytes. The constructor at
`0x0051DB00` (922 bytes) shows what comes next: a fifth 0x4C record at +0x56E8,
two Timers at +0x5904/+0x5914, an Angle, and three IntRectangles at
+0x5930..+0x5950.

## Findings

- **A scope boundary produces the native NOP.** In `interrupt_and_clear_handle`,
  the native code has a NOP between the interrupt call and the slot reset.
  Enclosing the first statement in a block, or in `if (true)`, emits it. Two
  plain statements do not. The source uses a block.
- `handle_alive` is the plain `return resolve_handle(...) != nullptr;` with an
  `int32_t` result. The stack temporary comes from the bool-to-int conversion.
- `spawn_handle` relies on C++17 assignment ordering: the returned handle is
  evaluated before the indexed slot, as in the native code.

## What is still blocking the title substates

After these members, most substates are missing only a few callees. These
need shared-header additions and are planned as one batch:

- `Cursor` (`Cursor.hpp`): `move(delta)` at `0x004BFA00` (198 bytes), plus the
  24-byte ±1 wrappers `0x004BF020`/`0x004BF040`. These wrappers are called by 13
  title substates and 8 other menu bodies.
- `Session` (`Session.hpp`): eleven 17–47-byte accessors used by the title update
  `0x0051E3C0`. They read and write +0x6C bits 5/6, +0x74, +0x7C, +0x80 and
  +0x2BC, and forward through the first 0x30-byte context record.
- `InputInf` keyboard device getter `0x0052C2A0`, StoneMenu state predicates
  `0x0052C700`/`0x0052C9C0`, ProgressSaveManager metadata check `0x0052C9F0`.
- `TaskInfo` has a fourth virtual slot that the source does not declare. In
  TitleInf's vtable it is `0x0052CF70`, which returns 0x5978, the object size.
  Adding it touches `TaskInfo.hpp` (388 canonical objects).
- Not needed by the title: the ShortLine3 Timer method and the MenuWindow
  Animation `+0x4A4` setter (see [EffectMenuWindowInf](EFFECT_MENU_WINDOW_RECONSTRUCTION.md)).

`0x0052CE80` forwards to an AnimationHandle at +0xE4, inside the third 0x4C
record. It waits until that record type is reviewed.
