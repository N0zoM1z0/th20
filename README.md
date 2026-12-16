# 東方錦上京 ～ Fossilized Wonders.

> [!NOTE]
> The reconstructed game builds from this repository's sources alone and runs
> on Windows with the data files of your own Japanese TH20 installation.
> [Play on Windows](#play-on-windows) covers the build, the install and an
> optional no-hit test launcher.

Agent workflow: follow the highest-priority requirements in [AGENTS.md](AGENTS.md). Use affected exact checks and searchable Markdown knowledge; ordinary notes do not require full CI or replay.

A function-by-function C++ reconstruction of the original Japanese **Touhou 20:
Fossilized Wonders** v1.00a executable (Steamless), rebuilt with MSVC
19.44.35211. A function counts as exact only when its complete comparison
extent (code bytes, tables, literal data and every relocation) cold-builds
byte-identical to the original. The sources use ZUN's own class names and
readable, evidence-backed names for fields, protocols and flags.

<!--
  Gameplay video placeholder. Replace VIDEO_ID (three places) and the caption,
  then remove this comment and the "coming soon" line below.

<p align="center">
  <a href="https://www.youtube.com/watch?v=VIDEO_ID">
    <img src="https://i.ytimg.com/vi/VIDEO_ID/maxresdefault.jpg" width="640" alt="Watch TH20 reconstruction gameplay on YouTube">
  </a>
</p>

[▶ Watch on YouTube](https://youtu.be/VIDEO_ID) · Character · Stages · Difficulty · Launcher
-->

▶ Gameplay video: coming soon.

<p align="center">
  <img
    src="resources/title-screen.png"
    width="640"
    alt="Original Japanese TH20 title screen">
</p>

<p align="center">
  <img src="resources/progress.svg" alt="TH20 exact source reconstruction progress">
</p>

## Play on Windows

Build in an Ubuntu 24.04 WSL 2 terminal and run the result directly on
Windows. The build does not read the original `th20.exe`: the game, its
startup dialogs and its manifest all come from this repository, and the icon
is a generated placeholder. You need the original only to play (its data
files) and for exact comparisons.

### 1. Prepare the Japanese game

Install the Japanese TH20 v1.00a. The commands below use
`C:\Games\TH20` as the example path. The rebuilt game reads two files from it:

| File | Used for |
| --- | --- |
| `th20.dat` | Game resources |
| `thbgm.dat` | Music |

### 2. Set up the build environment

Keep the clone inside the WSL filesystem (for example under `~/src`). If WSL
is new to your machine, install Ubuntu 24.04 from an administrator PowerShell
and restart if prompted
([Microsoft WSL setup](https://learn.microsoft.com/en-us/windows/wsl/install)):

```powershell
wsl --install -d Ubuntu-24.04
```

In Ubuntu, install Git, Python 3, Wine and the MSVC download helpers, then
clone this repository:

```bash
sudo apt update
sudo apt install git python3 python3-venv wine64 cabextract msitools curl
curl -LsSf https://astral.sh/uv/install.sh | sh    # uv, used by the bootstrap

mkdir -p ~/src
cd ~/src
git clone https://github.com/N0zoM1z0/th20.git
cd th20
```

Download the pinned toolchain: MSVC 19.44.35211 with Windows SDK
10.0.26100.0 (through [msvc-wine](https://github.com/mstorsjo/msvc-wine)), the
D3DX 9 headers and libraries, Ghidra, a JDK and the pinned Python packages.
Every download is checked against [config/tools.lock.toml](config/tools.lock.toml):

```bash
scripts/bootstrap-tools.sh
```

Then attach the Wine launcher with
[the one-time standalone Wine setup](docs/SHARED_TOOLS.md#wine-setup-for-a-standalone-build).

### 3. Build

```bash
TH20_COMPILER_SLOTS=6 scripts/repo-python scripts/build-game.py
```

This compiles every source with its recorded compiler profile and links
`build/game/th20.exe` and `build/game/th20.map`. `TH20_COMPILER_SLOTS` is the
number of parallel compiles; a first build of all 1,005 objects takes about
25 minutes with 13 and roughly twice that with 6. Later builds recompile only
changed sources. A fresh clone without the original executable was built
this way and then compared exact on all 3,815 units
([standalone build](docs/GAME_LINK.md#standalone-build)).

### 4. Install and start the game

Copy the game, the data files and the launchers into a writable Windows
folder. Adjust both paths to your installation:

```bash
scripts/repo-python scripts/package-windows.py \
    --dest /mnt/c/Games/th20-reconstruct --data /mnt/c/Games/TH20 \
    --commit "$(git rev-parse --short HEAD)"
```

Open the folder in Windows Explorer:

- Run **`th20-reconstructed.exe`** to play normally.
- Run **`run-no-hit-test.bat`** to play with hits ignored: no death, life or
  power loss. It starts the game and patches the player's hit handler in
  memory; the file on disk is not changed. The launcher accepts only the exact
  executable it was written for, so run `package-windows.py` again after every
  rebuild.

Scores, replays and settings go to the same user folder as the original game.

## Exact target

For exact comparisons, place your own copy of the Steamless executable at the
ignored path `resources/th20.exe`:

| Property | Required value |
| --- | --- |
| Version | Japanese 1.00a, user-selected Steamless variant |
| Embedded title/replay label | 1.00c; recorded separately from registry/package identification |
| Size | `1,858,560` bytes |
| SHA-256 | `a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897` |
| MD5 | `e7ccdbd2f319ba868ce386e484fff1d3` |
| Image base | `0x00400000` |
| Entry point | `0x005435E0` |

```bash
scripts/import-target.sh /path/to/th20.exe
scripts/repo-python scripts/verify-target.py
```

The Steam-original backup is retained locally as provenance evidence. Its
code differs from the comparison target. See [target provenance](docs/TARGET_PROVENANCE.md)
for the official Japanese release and the independent executable
identification. Game executables, assets, private databases, toolchains and
reference checkouts are never committed.

## Status and checks

- **Exact code:** 3,253 of 3,255 authored functions are exact (967,886
  bytes), and all 3,815 comparison units, including compiler and library
  support, pass cold comparison. The two open functions, the ASCII text
  renderer (0x0044B020) and the centered text caller (0x0044ADD0), share one
  SSE evaluation-order question ([backlog](docs/RE_OPEN_BOSS_BACKLOG.md)).
- **Whole game and position independence:** every source links into the
  playable game, and a reordered link behaves the same
  ([position independence](docs/POSITION_INDEPENDENCE.md)).
- **Runtime parity:** a full Lunatic all-clear replay gives the original's
  per-frame player state sequence ([replay testing](docs/REPLAY_TESTING.md)).
- **Readable source:** meets TH08's six semantic closures; guards in
  `scripts/final-check.py` keep it there ([handoff](docs/RE_HANDOFF.md#semantic-closures)).

Read-only checks and live ledger counts:

```bash
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/final-check.py      # semantic guards, also run by CI
scripts/repo-python scripts/ci.py --full        # public CI
```

Compare one unit with
`scripts/repo-python scripts/build.py --unit NAME` and
`scripts/repo-python scripts/compare-coff-function.py --unit NAME`; the
scope rules are in [the workflow](docs/RE_WORKFLOW.md).

## Documentation

Start with the [documentation index](docs/README.md). The main pages:

- [AGENTS.md](AGENTS.md): session, evidence and checkpoint rules.
- [Current handoff](docs/RE_HANDOFF.md): status, protected inputs and next work.
- [Project and engine guide](docs/PROJECT_GUIDE.md): the frame, the function chain, scripts, gameplay and replays.
- [Source map](docs/SOURCE_MAP.md) and [original source files](docs/ORIGINAL_SOURCE_FILES.md): where the code lives now and where ZUN's files were.
- [Semantic index](docs/SEMANTIC_INDEX.md), [policy](docs/SEMANTIC_RECONSTRUCTION.md) and [history](docs/SEMANTIC_HISTORY.md).
- [Original class and file names](docs/ORIGINAL_NAMES.md) and [architecture](docs/ARCHITECTURE.md).
- [Workflow](docs/RE_WORKFLOW.md), [oracles](docs/ORACLES.md) and [build and strict matching](docs/BUILD_MATCHING.md).
- [Whole-game link](docs/GAME_LINK.md), [position independence](docs/POSITION_INDEPENDENCE.md) and [replay testing](docs/REPLAY_TESTING.md).
- [Evidence index](docs/EVIDENCE_INDEX.md) for the per-function notes in [docs/evidence/](docs/evidence) and the [knowledge base](docs/KNOWLEDGE_BASE.md).
- [Tools](docs/TOOLS.md), [shared tools](docs/SHARED_TOOLS.md) and [Ghidra](docs/GHIDRA.md).
- [Reference review](docs/REFERENCE_REVIEW.md) of Oracatt/Touhou20.

## Contribute

This reconstruction was built with AI coding agents. There is still room to
improve it, and contributions and feedback are welcome:

- **Testing and bug reports.** Try different characters, stone setups,
  difficulties, Extra, practice, replays and the menus.
  [Report bugs](https://github.com/N0zoM1z0/th20/issues/new) with your commit,
  Windows version, reproduction steps and expected versus actual behavior
  (replays or screenshots help).
- **The last two functions.** Help close the SSE evaluation-order question of
  the ASCII text renderer and the centered text caller.
- **Semantics and readable code.** Name what is still numeric for lack of
  evidence (bullet sprite-type ranges, `BulletDrops` modes 2 and 3), or merge
  sources into ZUN's original files while keeping every unit exact.

## Credits

### Original game

**ZUN / 上海アリス幻樂団 (Team Shanghai Alice)** created Touhou Project and
the original *Fossilized Wonders* (TH20) game, characters, artwork and music
([Team Shanghai Alice](https://www16.big.or.jp/~zun/)). The original game files
and assets belong to their creator.

### Reconstruction, references and testing

- **N0zoM1z0** maintains the reconstruction and supplied the Japanese v1.00a
  installation, Windows playtesting and the Reimu Lunatic all-clear replay
  used for runtime comparison. AI coding agents assisted with source recovery,
  tooling and verification
  ([repository history](https://github.com/N0zoM1z0/th20/commits/main/)).
- **[Oracatt/Touhou20](https://github.com/Oracatt/Touhou20)** provided a
  reference reconstruction, source diagnostics and behavioral investigations
  that guided the independent, function-by-function review. No reference
  implementation was copied ([reference review](docs/REFERENCE_REVIEW.md)).
- **nmlgc and the ReC98 contributors** provided the position-independence
  definition used here ([ReC98](https://github.com/nmlgc/ReC98)).
- **TH08**, **TH095**, **TH10**, **TH09** and **TH04** supplied the
  semantic/readability playbook, the exact-oracle control plane, tracking
  conventions, replay testing and documentation templates
  ([TH08](https://github.com/N0zoM1z0/th08) ·
  [TH095](https://github.com/N0zoM1z0/th095) ·
  [TH09](https://github.com/N0zoM1z0/th09) ·
  [TH04](https://github.com/N0zoM1z0/th04)).
- **[thcrap / thcrap-tsa](https://github.com/thpatch/thcrap-tsa)** provided the
  executable registry used to identify the Japanese v1.00a variants.
- **[X.Org Xvfb](https://www.x.org/releases/current/doc/man/man1/Xvfb.1.xhtml)**
  provided the isolated display for headless Wine runs and replay captures.

### Toolchain

- **Microsoft** provided Visual C++ 19.44 (Visual Studio 2022 17.14), the
  Windows SDK 10.0.26100.0 and the D3DX 9 package
  ([Microsoft.DXSDK.D3DX](https://www.nuget.org/packages/Microsoft.DXSDK.D3DX))
  used by the Windows x86 build. **Martin Storsjö and the msvc-wine
  contributors** made the toolchain installable and runnable on Linux
  ([msvc-wine](https://github.com/mstorsjo/msvc-wine)), with the pinned
  manifest from [msvc-manifest-history](https://github.com/roblabla/msvc-manifest-history).
- **[Wine](https://www.winehq.org/)** runs the compiler, linker, resource
  compiler and headless game on Linux.
  **[Touhou Reconstruction Factory](https://github.com/N0zoM1z0/touhou-reconstruction-factory)**
  supplies the shared runtime launcher and keeps each game's Wine prefix and
  analyzer project isolated ([shared tools](docs/SHARED_TOOLS.md)).
- **[Ghidra](https://github.com/NationalSecurityAgency/ghidra)**,
  **[Eclipse Temurin](https://adoptium.net/temurin/)**,
  **[Capstone](https://www.capstone-engine.org/)**,
  **[pefile](https://github.com/erocarrera/pefile)**,
  **[Tree-sitter](https://tree-sitter.github.io/)**,
  **[reccmp](https://github.com/isledecomp/reccmp)**,
  **[objdiff](https://github.com/encounter/objdiff)** and
  **[Python](https://www.python.org/)** support binary analysis, disassembly,
  PE parsing, reference indexing, comparison and the build and verification
  tooling. **[uv](https://github.com/astral-sh/uv)** installs the pinned Python
  environment.

## License

[MIT](LICENSE) for this repository's original code, documentation and
TH095-derived control plane. It grants no rights to the original game, its
assets, downloaded tools or external reference material. Maintained prose and
commit messages are in English; official names and original target evidence
retain their original language.
