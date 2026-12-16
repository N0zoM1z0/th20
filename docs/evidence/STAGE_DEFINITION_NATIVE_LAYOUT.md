# Native stage-row layout for loading and FrontInf

The [Front stage-loading checkpoint](FRONT_STAGE_LOADING_EXACT.md) introduced
the complete maintained row and current-row owner. The later
[Front marker reconstruction](FRONT_PROFILE_MARKER_EXACT.md) uses the native
constant-index marker calculations together with Card's script-group indexing
to model four 52-byte script/marker records. The observations below preserve
the original layout investigation and its then-open association question.

The stage table occupies eight complete 308-byte rows at `0x005B0038` through
`0x005B09D8` exclusive. The writable process pointer at `0x005C6110` selects
the current row. Native selection, advancement and restoration all multiply
the index by `0x134`; none adds a bounds exception or lower clamp.

This note applies to the locked Japanese TH20 v1.00a Steamless target, SHA-256
`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
These are native layout observations, independent of compiler emission.

| Row offset | Observed data and consumers |
| --- | --- |
| `0x00` | Stage number, 0 through 7 in the eight rows |
| `0x04` | STD background filename; Game loading can override stage 4 by character |
| `0x08` | ECL filename |
| `0x0C`, `0x10` | Two music path stems; Front dialogue appends `.wav` |
| `0x14..0x50` | Two-by-eight nullable message filenames; Front loading selects by live record values |
| `0x54` | Stage-logo ANM filename, loaded into Front's message-file slot |
| `0x58`, `0x5C` | Signed voice identifiers passed by Front dialogue |
| `0x60..0x130` | Integer configuration words; Card and Front expose the script groups below |

The fresh private `stage-layout.json` retains all eight rows: 168 nullable
filename pointers and 448 scalar words, including each stage number. All
message filenames, music stems, STD/ECL names and logo names are decoded from
the verified target. The original scalar grouping is not recovered by the
historical reference's flat `fields_58[55]` declaration.

## Script groups and their remaining type question

Card start re-reads the current-row pointer at each native use. The script base
is `row + 0x64 + group * 0x34`. Its two main variants occupy three signed words
each: animation-file identifier, script index and a flag-9 operand. The optional
third operation reads only file/script words at group-relative `+0x18/+0x1C`.
That operation does not establish a third homogeneous three-word descriptor.

Front's separate consumer at `0x004B0720` independently uses the same `0x34`
group stride and script base. For example, `0x004B164E..0x004B16C5` reads the
file/script pair at group-relative `+0x28/+0x2C`, selects the EnemyController
animation file and spawns the requested script. The later paths repeat that
pair for a live group and for constant group 1.

Front's 230-byte method at `0x004B8F60` also reads signed marker words at row
`+0x94` and `+0xC8`; a negative value suppresses a script spawn, otherwise it
adds 150. These words lie on the `0x34` group boundaries. Their association
with a leading or trailing group marker and the full final group extent still
need reconciliation. A complete maintained row should account for every word
without choosing that association solely to obtain size `0x134`.

The two maintained consumers currently declare the same borrowed byte-pointer
symbol, `native_card_script_table_5c6110`, in Card start and Front dialogue.
Introduce one canonical typed current-row owner when recovering the complete
definition; migrate both consumers together and preserve all original pointer
reloads. A second independent global definition would split the native state.

## Selector and loading behavior

- `0x004BE390` stores an unchecked index in PlayerTable `+0x1F4` and updates
  the process row pointer.
- `0x004BD8A0` increments `+0x1F4` only when it is less than 7, then updates
  the pointer even when the retained value is outside 0..7. It does not clamp
  a negative value to zero or an oversized value down to seven.
- `0x004DD8D0` copies PlayerTable `+0x1F8` into `+0x1F4` and updates the
  pointer without invoking a mutating getter.

Front's stage loader at `0x004B5960` loads the logo and message data separately.
It can consume prefetched message bytes at `0x005C4A14`, then clears that slot.
It resets the real Timer, snapshots the primary score and writes -1 sentinels
to its existing fields. Its 370-byte complete implementation remains pending.

The 55-byte message-path helper at `0x004BD4A0` is also a real shared-buffer
operation: it clears a 260-byte buffer at `0x005C4C20` using an empty string,
appends the requested filename with the secure CRT, and returns that buffer.
Returning the input pointer or caching a path string would change its lifetime
and aliasing. The empty literal at `0x00570AFC` has independent native consumers;
the buffer's three direct references are all inside this helper.

## Evidence and next action

Evidence under `.analysis/gpt61-game-load-factories/` is `stage-layout.json`,
`stage-xrefs.txt`, `stage-consumers.c`, `stage-fields-range.asm`, `front-reset.c`,
`message-path.c` and `message-path-xrefs.txt`. The focused Ghidra calls attest
the locked file and database. The historical reference type and its throwing
selection helper were read only as comparison evidence; neither was imported.

The maintained definition keeps each observed script set and marker word
separate, leaving the marker association open for the larger Front consumers.
The later checkpoint implements live primary-record selection and Front loading;
its source validation is recorded there. This original investigation changed no
native input and required zero replay.
