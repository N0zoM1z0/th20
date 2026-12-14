# Position independence in TH20

TH20 reaches position independence (PI) when code and data can move within the
linked game and every reference still reaches the intended function, object
or member, without numeric addresses in the sources or build. This follows the
[TH08 standard](../../../th08-reconstruction/th08/docs/POSITION_INDEPENDENCE.md):
references follow their symbols, shared storage keeps its identity, bulk
operations stay inside owned ranges, and a moved link layout still behaves
like the original. Original addresses in `config/` describe the reference
executable and are expected there; they are used only as evidence.

The products are the regular whole-game link `build/game/th20.exe` and a
second link of the same objects in reverse order,
`build/game/reordered/th20.exe` (`scripts/build-game.py --reverse`). Both use
the same libraries and resources. Evidence below is from 2026-12-14.

## 1. References follow their symbols

No source or build input uses a numeric original address in code. All 369
original-range constants in `src/` are comments; there are no section pragmas
or `__declspec(allocate)` placements other than the name-table group below.

`scripts/verify-game-pi.py` reads every relocation field of every match unit
in the original and in the linked image. Exact units are byte-aligned with the
original, so each field can be checked against the linked map: the field must
equal the linked address of its symbol, after the build's same-address aliases
and member views, plus the original offset into that symbol.

| Product | Units checked | Fields | Data addresses | Code addresses | Failures |
| --- | ---: | ---: | ---: | ---: | ---: |
| Regular link | 3,795 | 41,786 | 1,498 | 5,675 | 0 |
| Reordered link | 3,793 | 41,797 | 1,498 | 5,677 | 0 |

Eight units are not linked because `/OPT:REF` removes them as unreferenced.
For 12 (regular) and 14 (reordered) template symbols the linker selects a
COMDAT from another object that was compiled with a different profile, so the
linked body is not the exact unit's; their fields are not compared. Which
copy is selected depends on link order. Both orders pass the replay check in
section 4.

## 2. Shared storage keeps its identity

The verifier requires each original data address to resolve to one linked
address, whichever name or view reaches it. Both products pass. The 104
original read-only constants that link as several copies with equal bytes
(literal pools and named constants of the same value) are recorded as notes,
not failures.

Identity depends on these build decisions, recorded in
[GAME_LINK.md](GAME_LINK.md):

- Names without a definition that share an original address with a defined
  symbol are bound with `/ALTERNATENAME` (158 names).
- Member views inside `window_state`, `process_sound` and `process_graphics`
  are retargeted to the container plus member offset in link copies of the
  referencing objects (22 views, 137 fields). This also merges six views that
  sources had defined as separate globals (for example `music_volume` is
  `process_sound.music_level`, `shared_text_animation_file` is
  `process_graphics.surface_animation`).
- `progress_metadata_default_name` was defined with internal linkage in
  `ProgressInitialize.cpp` and duplicated by the data definitions. It now has
  one external definition (2 units replayed exact).

Initialized contents: for 1,010 referenced objects in the original
initialized `.rdata`/`.data`, 24,706 non-pointer bytes are equal and 361
pointer slots point to the linked image of their original destination (13 of
them to an equal read-only duplicate). Import address slots are excluded;
the loader fills them in linker order. The comparison stops at the end of each
object: strings at their terminator, scalars and compiler literals at their
type width, pointer tables at the end of the original relocated run.

Two corrections came from this check. `ArchiveCipherParameters` has a byte at
+2 with a distinct value in each of the eight original entries (0xAA, 0xFF,
0x11, ...); it is now a declared field initialized with those values (57
units in its closure replayed exact). The only remaining static difference is
`native_quad_vertices`, whose colors the original stores statically and the
rebuild sets in its constructor during CRT startup. A runtime snapshot
(`run-game.py --snapshot`) read all 112 bytes equal to the original's static
contents in both products.

## 3. Bulk operations respect object boundaries

Of 130 `memset`/`memcpy`/`memmove`/`ZeroMemory` calls, three target globals:
`archive_dictionary` (8,192 bytes, its full size), `archive_lzss_nodes`
(`sizeof` the array) and `process_graphics.snapshot_pixels` (a heap buffer).
None spans another object.

The original also reads across object boundaries without a bulk operation:
`player_names[character * 9 + shot]` (0x00509A9D) indexes past the two-entry
table into the tables that follow it. The eight name tables from
`name_entry_characters` to `replay_result_difficulty_names` are therefore
placed in grouped sections `.data$th20names_a` to `_h`, which the linker
orders by name and merges contiguously. Both products keep the original
relative offsets (+4, +8, +8, +0x18, +0x28, +0x2C, +0x20).

## 4. Exercise a changed link layout

The reordered link moved code, initialized data and zero-initialized state:

| Symbol | Regular link | Reordered link |
| --- | --- | --- |
| `_WinMain@16` | `0x004C68D0` | `0x00488EF0` |
| `EnemyState::execute_opcode` | `0x0047F410` | `0x004C3CF0` |
| `player_names` | `0x005BBB2C` | `0x005BAB44` |
| `archive_member_parameters` | `0x005B45E8` | `0x005B4B78` |
| `shot_init_callbacks` | `0x005767F0` | `0x00570670` |
| `process_graphics` | `0x005DA490` | `0x005C5738` |
| `window_state` | `0x005E3C60` | `0x005BAC08` |
| `process_sound` | `0x005DD5D8` | `0x005BDBE8` |
| `session` | `0x005DD318` | `0x005C33D0` |
| `script_random` | `0x005DC924` | `0x005C3C54` |
| `native_quad_vertices` | `0x005BBC70` | `0x005E4D38` |

Behavior is compared on the title-screen demo replays, which play the same
recorded input on every run. `run-game.py --trace` samples, from outside the
process, the first `PlayerRecord` of `Session::table` (score and counters, no
pointers) and `script_random`, resolving them through the original's
addresses or the product's own map. A sample is kept only when two
consecutive reads agree. `scripts/compare-game-traces.py` then requires that
states seen by both runs appear in the same order, and that each state seen
by only one run lies on the `minstd_rand` chain between its neighbouring
common states with a score between theirs, so that a sampling gap is
distinguished from a divergence. States between two common states whose
score drops belong to a demo change (the engine is reseeded and the score
reset) and are counted separately. A trace with one altered state fails.

A 430-second run per executable played the attract demos in sequence; the
original passed through three complete demos and part of a fourth.

| Demo segment (original final score) | Original states | Common: regular | Common: reordered |
| --- | ---: | ---: | ---: |
| 1 (242,755) | 2,138 | 2,055 | 2,057 |
| 2 (27,763) | 1,798 | 1,758 | 1,758 |
| 3 (269,687) | 2,479 | 2,399 | 2,393 |
| 4 (41,401 when the trace ended) | 817 | 623 | 611 |

| Product | States | Common with original | Order | Demo-change states | Unexplained |
| --- | ---: | ---: | --- | ---: | ---: |
| Regular link | 7,068 | 6,835 | equal | 12 / 12 | 0 / 0 |
| Reordered link | 7,073 | 6,819 | equal | 12 / 12 | 0 / 0 |

(Pairs are original-only / product-only.) A shorter 180-second run of the
first demo gave the same result.

All runs are headless: a private Xvfb display, the game's own Wine prefix and
an ALSA null device (see [GAME_LINK.md](GAME_LINK.md)).

## Reproduce

    scripts/repo-python scripts/build-game.py
    scripts/repo-python scripts/build-game.py --no-build --reverse
    scripts/repo-python scripts/verify-game-pi.py
    scripts/repo-python scripts/verify-game-pi.py --game build/game/reordered/th20.exe
    for x in "resources/th20.exe original" "build/game/th20.exe built" \
             "build/game/reordered/th20.exe reordered"; do
        set -- $x
        scripts/repo-python scripts/run-game.py --exe $1 --name $2 \
            --seconds 430 --shots 43 --keys Return --trace
    done
    scripts/repo-python scripts/compare-game-traces.py original built reordered

## Scope and open points

- Coverage is the units' relocation fields, the referenced initialized
  objects and the attract-demo replay paths (Stage 1 gameplay under recorded
  input). Later stages, bosses, menus and saved-replay playback are not yet
  traced. Data referenced only by the two nonexact
  text renderers or by linked library code is not compared field by field.
- Identity for member views and aliases is established by the build's
  binding step, which derives names and offsets from original addresses.
  Rewriting those sources to use the container members directly would make
  the sources self-contained; several views differ from the member type, so
  each rewrite needs its own exact replay.
- The 12 to 14 template COMDATs compiled under different profiles are
  semantically the same template, but their selected copy changes with link
  order.
