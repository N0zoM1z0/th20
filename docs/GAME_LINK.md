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
are compiled with the common game profile into `build/game/extra/`. The
link uses the static CRT (`libcmt`, `libcpmt`, `libvcruntime`, `libucrt`) as
the original `WinMainCRTStartup` entry does, plus the SDK, D3DX and WMI import
libraries. The current link has no warnings.

The resources come from [resources/th20.rc](../resources/th20.rc): the
Japanese and English resolution dialogs 203 and 204, their empty
`AFX_DIALOG_LAYOUT` records, the icon group `IDI_ICON3` and the application
manifest ([resources/th20.manifest](../resources/th20.manifest)), compiled by
the SDK's `rc.exe` and linked with `/MANIFEST:NO`. Without the dialogs
`DialogBox` fails and the startup path differs from the original. The icon
image is a generated placeholder (one 32x32, 24-bit image, the target's
container shape); the original artwork is not copied. When
`resources/th20.exe` is present the build checks that every other resource
equals the target's byte for byte; the build itself never reads the target.

`src/GameDataDefinitions.cpp` defines the data that sources declared but no
source defined: shared `.rdata` constants and strings, initialized `.data`
tables (archive cipher parameters, glyph pixel formats, menu and name tables)
and zero-initialized `.bss` globals. Values are the original initial
contents, and the definitions stay in native address order so adjacent tables
keep their contiguous layout. The eight name tables that the original
indexes across (`player_names` is read past its own extent) are pinned in
ordered `.data$th20names_*` sections; see
[position independence](POSITION_INDEPENDENCE.md).

## Standalone build

The build needs only this repository, the pinned toolchain and Wine. On
2026-12-16 a fresh clone at another path, with no `resources/th20.exe` and no
build products, compiled all 1,005 objects and linked the game (about 18
minutes with `TH20_COMPILER_SLOTS=13`). With the target then linked in for
comparison only, all 3,815 units compared exact there; the nine shot
allocator units, whose object the game link does not use, are built with
`build.py --unit`.

MSVC derives anonymous-namespace and lambda names (`?A0x193176d0`,
`<lambda_42f6...>`) from the source file's absolute path. In a checkout at
another path these names differ from `config/match-units.toml`; the comparator
accepts them when they differ only in those hashes and the hashes correspond
one to one within a unit. The link binds such names through same-address
aliases (20 in the fresh clone, none in the canonical checkout), which does
not change the code.

## Binding declared views

Many sources address one native object through differently named and typed
views. `build-game.py` binds them at link time from the address evidence in
`config/match-units.toml` and records the result in `build/game/bindings.json`:

- A name with no definition that shares its native address with a defined
  symbol becomes `/ALTERNATENAME:name=definition` (158 names at the first link,
  105 after the semantic batches, including
  folded getters, register views and literal-pool constants).
- A name inside `window_state`, `process_sound` or `process_graphics` would
  be a member view: the link copy of each referencing object retargets its
  DIR32 relocations to the container and adds the member offset to the
  in-place addend. The first link needed 22 such views; the semantic batches
  in [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md) replaced all of them with
  direct member access, so the binding step now finds none.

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
