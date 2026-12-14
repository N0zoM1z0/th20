# Whole-game link and headless runtime smoke

The reconstructed sources link into a runnable `build/game/th20.exe` with the
pinned MSVC 19.44 toolchain. On 2026-12-14 the rebuilt executable started
headless under Wine, passed the resolution dialog and title screen, loaded
Stage 1 and ran gameplay to the Game Over menu, in the same sequence and on
the same screens as the original target in the same environment. This is a
runtime result for this repository; it carries no exact credit and is not a
Factory acceptance.

## Build

    scripts/repo-python scripts/build-game.py            # rebuild stale objects, then link
    scripts/repo-python scripts/build-game.py --no-build # relink existing objects

Each `src/` source with match units contributes its canonical object; stale
objects are rebuilt through `build.py --unit`. The few sources without units
are compiled with the common game profile into `build/game/extra/`. Three
diagnostic variants are excluded (`BulletDrawRotationCxx14.cpp`,
`BulletRunExtendedCommandsCxx14.cpp`, `StageResourceObjectDraw.for.cpp`). The
link uses the static CRT (`libcmt`, `libcpmt`, `libvcruntime`, `libucrt`) as
the original `WinMainCRTStartup` entry does, plus the SDK, D3DX and WMI import
libraries. The current link has no warnings.

The original's resources (startup dialogs 203 and 204, the icon group
`IDI_ICON3`, the application manifest and two dialog layout records) are
written from the locked target into `th20.res` at link time and linked with
`/MANIFEST:NO`. Without them `DialogBox` fails, the resolution dialog never
appears and the startup path differs from the original. The resource bytes
are original data, like `th20.dat`, and are not committed.

`src/GameDataDefinitions.cpp` defines the data that sources declared but no
source defined: shared `.rdata` constants and strings, initialized `.data`
tables (archive cipher parameters, glyph pixel formats, menu and name tables)
and zero-initialized `.bss` globals. Values are the original initial
contents, and the definitions stay in native address order so adjacent tables
keep their contiguous layout. The eight name tables that the original
indexes across (`player_names` is read past its own extent) are pinned in
ordered `.data$th20names_*` sections; see
[position independence](POSITION_INDEPENDENCE.md).

## Binding declared views

Many sources address one native object through differently named and typed
views. `build-game.py` binds them at link time from the address evidence in
`config/match-units.toml` and records the result in `build/game/bindings.json`:

- A name with no definition that shares its native address with a defined
  symbol becomes `/ALTERNATENAME:name=definition` (158 names, including
  folded getters, register views and literal-pool constants).
- A name inside `window_state`, `process_sound` or `process_graphics` is a
  member view. The link copy of each referencing object retargets its DIR32
  relocations to the container and adds the member offset to the in-place
  addend (22 views, 137 fields, in 39 objects). Canonical objects are never
  changed, so exact comparisons are unaffected. Some of these views were also
  separately defined (`shared_text_animation_file`, `music_volume`,
  `effect_volume`, `wave_file_base_offset`, `option_music_attenuation_5c0014`,
  `native_loading_flag_5b8858`); their references now reach the container.

Replacing the views with direct member access in the sources would remove the
binding step, but several views differ from the member type (signed versus
unsigned, a bit-field struct read as a word), so each change needs its own
exact replay.

The link also exposed three source issues, now fixed: the native WinMain was
named `th20::game_main` (now the global `WinMain`, unit `main_startup` still
exact), `PlayerRecord::field_0c_value` was defined twice, and
`EnemyQueuedSelection.cpp` instantiated the `shared_ptr<EtamaArgInf>` move
assignment that `ShotSharedPtrMoveLegacy.cpp` explicitly specializes.

## Headless run

    scripts/repo-python scripts/run-game.py --seconds 90 --shots 6 \
        --keys Return,sleep:8,z,sleep:2,z,sleep:2,z,sleep:2,z,sleep:2,z
    scripts/repo-python scripts/run-game.py --exe resources/th20.exe --name original ...

The game runs on a private Xvfb display with `DISPLAY`/`WAYLAND_DISPLAY`
cleared, in the game's own runtime prefix `.tools/wine-runtime`, from
`build/game/run/<name>/` with links to `../game_exe/th20.dat` and
`thbgm.dat`. Screenshots are written there. Audio must still have a device:
with every Wine audio driver disabled, both the original and the rebuild stay
on the stage loading screen. The script therefore keeps only `winealsa.drv`
and points `ALSA_CONFIG_PATH` at a config whose default PCM is the ALSA null
plugin, which discards all samples.

With input (`down:z` holds the shot button; `down:Left`/`up:Left` move),
the rebuilt game scored 25,900 instead of 9,260 without input and showed hit
counters, so shooting and movement reach the game. A 150-second run did not
crash.

`scripts/build-game.py --reverse` links the same objects in reverse order
into `build/game/reordered/`. [POSITION_INDEPENDENCE.md](POSITION_INDEPENDENCE.md)
records the reference, storage and replay checks for both links.

## Open points

- Play was scripted and undodged, so every run ends at Game Over; later
  stages, bosses, replays, menus beyond the first path and the two nonexact
  text renderers are not yet exercised.
- Function layout, data addresses and therefore the image differ from the
  original; byte identity of the whole image is not a goal of this build.
