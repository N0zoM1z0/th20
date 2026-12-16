# Title player records and achievements

Three Title state machines share Cursor operations and the existing Title animation and input protocols. Each owns a four-entry switch table; the comparisons include the alignment between code and table and bind the four destinations independently.

| Method | Address | Code bytes | Compared bytes | Relocations |
| --- | --- | ---: | ---: | ---: |
| `TitleInf::update_player_data` | `0x00524C10` | 3,019 | 3,036 | 203 |
| `TitleInf::update_score_entry` | `0x005223E0` | 2,604 | 2,620 | 148 |
| `TitleInf::update_achievements` | `0x0052A8A0` | 3,017 | 3,036 | 216 |

The player-data page switches between score and spell records. It keeps 16 component entries, five difficulty choices, and ten spells per page; the spell-kind count scans 113 defaults. The preview wrapper at `0x0052CE80` takes a `StoneMenuInfo` receiver from `stone_menu_info()` and sends the character choice to its animation at `+0xE4`. Both callers use that same wrapper. The `Cursor::previous_value` accessor and the empty Title hook fold to earlier bodies and add no new address coverage.

The score-entry page inserts a qualifying score into the active mode's ten records, shifts lower ranks, and snapshots stage, continue count, timestamp and frame slowdown. Its name grid has 13 columns and three special entries for space, backspace and confirm. It persists both the selected record name and the profile's default name. Exit chooses replay save for a run without continues; otherwise it releases the replay and restores the previous Title selection.

The achievement page navigates 41 slots. An unlocked slot through 17 sets the ending override and directly opens the ending viewer; slots 18–33 use a timed transition to stage 7 (the variant is split by quotient and remainder of the selection minus 18). The page resets the display counter at `+0x58FC` when the selected slot has a title. Its keyboard banks are independent of the player-data page's; both normalize virtual-key letters before computing pressed edges. The original scan-code sequences were checked independently at `0x00575298` (48 bytes) and `0x005755CC` (32 bytes).

The three new providers and 94 actual consumers of the changed headers passed all 471 scoped comparisons. The separate keyboard arrays and folded helpers were compared using the freshly rebuilt objects. Evidence is in `.analysis/gpt62-title-player-data/{replay.log,owned-final.log}` and `.analysis/gpt62-title-achievements/`. See also [Title ownership](TITLE_INF_RECONSTRUCTION.md) and [Ending scene selection](ENDING_SCENE_LIFETIME.md#scene-initialization).
