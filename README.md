# 東方錦上京 ～ Fossilized Wonders.

Agent workflow: follow the highest-priority requirements in [AGENTS.md](AGENTS.md). Use affected exact checks and searchable Markdown knowledge; ordinary notes do not require full CI or replay.

<p align="center">
  <img
    src="resources/title-screen.png"
    width="640"
    alt="Original Japanese TH20 title screen">
</p>

<p align="center">
  <img src="resources/progress.svg" alt="TH20 exact source reconstruction progress">
</p>

Source reconstruction of the original Japanese TH20 v1.00a **Steamless**
executable. Function-level exactness requires reproducible comparison against
one hash-attested target. The workflow follows [TH095](https://github.com/N0zoM1z0/th095),
with Ghidra and a separate modern MSVC environment for TH20.

> [!IMPORTANT]
> 3,253 of 3,255 authored functions are exact. The sources link into the whole
> game ([game link](docs/GAME_LINK.md)), the link is position independent
> ([PI](docs/POSITION_INDEPENDENCE.md)), and a full Lunatic all-clear replay
> runs frame by frame identically to the original
> ([replay testing](docs/REPLAY_TESTING.md)). The current phase makes the
> source readable ([semantic reconstruction](docs/SEMANTIC_RECONSTRUCTION.md));
> classes use ZUN's original names ([original names](docs/ORIGINAL_NAMES.md)).
> Origin review, source presence, exactness, linkage and runtime behavior are
> separate statuses.

## Exact target

Supply your own executable as `resources/th20.exe`:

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
for official Japanese release and independent executable identification.
Game executables, assets, private databases, toolchains and reference checkouts
are excluded from Git.

## Repository status

The progress graphic shows two independent measures: exact coverage of the
currently confirmed authored-byte set, and origin/boundary review across all
physical candidates. Review coverage is not a source or exact-match percentage.
Read live counts with:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

`scripts/build-game.py` links the whole game and `scripts/run-game.py` runs it
headless; see [the game link notes](docs/GAME_LINK.md) for scope and open points.
Use the [current handoff](docs/RE_HANDOFF.md) for the next action, the
[open backlog](docs/RE_OPEN_BOSS_BACKLOG.md) for all remaining authored functions, and
[the evidence index](docs/EVIDENCE_INDEX.md) for individual proofs.

| Area | Current state |
| --- | --- |
| Player | The [main frame](docs/evidence/PLAYER_MAIN3111_STRICT_EXACT.md), [movement](docs/evidence/PLAYER_MOVEMENT555_STRICT_EXACT.md), [death transition](docs/evidence/PLAYER_DEATH_STATE_RECONSTRUCTION.md) and [4,072-byte state-frame contribution](docs/evidence/PLAYER_STATE4043_NATIVE_FRONTIER.md#complete-ordinary-coff-resolution) are canonical exact. The [1,620-byte initializer](docs/evidence/PLAYER_RESOURCE_INITIALIZE.md) and its filename unwind are exact; the [native Player task lifetime](docs/evidence/PLAYER_TASK_LIFETIME.md) is also integrated. |
| PlayerShot | The [frame and bounds](docs/evidence/PLAYER_SHOT_FRAME_RECONSTRUCTION.md), [1,652B beam hit](docs/evidence/PLAYER_SHOT_BEAM_HIT_FRONTIER.md), [853B firing update](docs/evidence/PLAYER_SHOT_CONTROLLER_RECONSTRUCTION.md#the-853-byte-controller-update), [617B outer frame](docs/evidence/PLAYER_SHOT_CONTROLLER_FRAME.md), [record dispatch](docs/evidence/PLAYER_SHOT_RECORD_DISPATCH.md) and [acquisition](docs/evidence/PLAYER_SHOT_ACQUISITION.md) are canonical exact. The [2,949B initializer / 2,972B complete contribution](docs/evidence/PLAYER_SHOT_INITIALIZATION_FRONTIER.md) is exact. |
| Animation rendering | Many backends, geometry routines and the 3,180B quad-submit contribution are exact. The [5,993B Draw dispatcher](docs/evidence/ANIMATION_DRAW_BOSS_5993_COMPILER_CONTEXT.md) is exact, including the 6,316-byte contribution and 235 relocations. |
| Glyph and text | The [2,245B compositor](docs/evidence/GLYPH_MASK_COMPOSITE2245_STRICT_EXACT.md), [2,316B GDI contribution](docs/evidence/GLYPH_TEXT_CORE2227_STRICT_EXACT.md) and glyph queue support are exact. The [294-byte text submit](docs/evidence/ASCII_TEXT_SUBMIT294_CLEANUP_CONTROLS.md) is exact; the 578-byte ASCII renderer and 586-byte centered caller remain open. The [417B formatter uses narrow characters](docs/evidence/RENDERER_TEXT_NARROW_CRT_ABI.md). |
| Card | The [1,896-byte spell start](docs/evidence/CARD_START1896_STRICT_EXACT.md) and [602-byte finish](docs/evidence/CARD_FINISH_602_STRICT_EXACT.md) are exact. |
| Window and Graphics owner | WindowState [layout](docs/evidence/WINDOW_LAYOUT_RECONSTRUCTION.md), [window creation and procedure](docs/evidence/WINDOW_CREATION_PROCEDURE_RECONSTRUCTION.md), the Graphics (`game/mother.cpp`) [viewports](docs/evidence/GRAPHICS_VIEWPORT_LAYOUT_RECONSTRUCTION.md), [frame chain and passes](docs/evidence/GRAPHICS_FRAME_CHAIN_RECONSTRUCTION.md) and [scene transitions/shutdown](docs/evidence/GRAPHICS_SCENE_TRANSITIONS_RECONSTRUCTION.md) are exact. The 2,537B startup body and 836B configuration loader are exact (`main_startup` and `graphics_load_configuration`). |
| Laser | The four family vtables, typed creation/lifetimes and many command/collision paths have exact proofs. The [Line and Infinite rectangle counters](docs/evidence/LASER_LINEAR_RECTANGLE_HITS_FRONTIER.md#ordinary-coff-probes) match in ordinary canonical COFF. |
| Game, Front and score popups | [Game loading](docs/evidence/GAME_LOADING_EXACT.md), [frame entry points](docs/evidence/GAME_FRAME_EXACT.md), [stage startup](docs/evidence/GAME_STAGE_START_EXACT.md), Front [frame](docs/evidence/FRONT_FRAME_EXACT.md), [drawing](docs/evidence/FRONT_DRAW_EXACT.md), [enable](docs/evidence/FRONT_ENABLE_EXACT.md), and [popup initialization/drawing](docs/evidence/ITEM_REWARD_POPUP_DRAW_EXACT.md) have complete exact proofs. The [Ascii queue and grouped-score roots](docs/evidence/ASCII_SCORE_QUEUE_EXACT.md) are accepted; the [deeper SDK copy chain](docs/evidence/ASCII_SCORE_QUEUE_PRIVATE_FRONTIER.md) remains open. |
| WeaponStone | [Creation and destruction](docs/evidence/WEAPON_STONE_CREATION_LIFETIME_EXACT.md), [initialization](docs/evidence/WEAPON_STONE_INITIALIZATION_EXACT.md), [frame](docs/evidence/WEAPON_STONE_FRAME_EXACT.md), [mesh update](docs/evidence/WEAPON_STONE_PROGRESS_MESH_RECONSTRUCTION.md), configuration and both effect initializers have complete exact units. The [concrete factories and constructors](docs/evidence/ORIGIN_STONE_ALLOCATION_LIFETIME_REVIEW.md) have reviewed origins and boundaries; that review did not add exact-match credit. |
| Large dispatchers | [Enemy ECL](docs/evidence/ENEMY_41967_DISPATCH_STRICT_EXACT.md), [Bullet extended commands](docs/evidence/BULLET_12140_STRICT_EXACT.md), [Animation VM update](docs/evidence/ANIMATION_UPDATE_VM_RECONSTRUCTION.md) and the [Item frame update](docs/evidence/ITEM_INF_UPDATE_MAIN_RECONSTRUCTION.md) are exact. The [Enemy damage frame](docs/evidence/ENEMY_DAMAGE_FRAME_FRONTIER.md) and [dialogue stage conclusion](docs/evidence/DIALOGUE_STAGE_CONCLUSION.md) are also exact. The [Dialogue VM root](docs/evidence/DIALOGUE_EXECUTE_FRAME_FRONTIER.md) is also canonical local exact. |

Mapping, source presence, compilation, linkage, runtime behavior and exactness
are separate facts. Exact game-function credit is recorded in
[`config/matches.csv`](config/matches.csv); supporting compiler/library units
do not add authored credit.

## Build and verify

Documentation and artifact cleanup need diff/link checks and protected product
hashes, not native builds. For source or ABI changes, compare the actual affected
include closure, including complete extents and relocations.

When code or infrastructure changes warrant broader checks, public CI needs
Python 3.11+, with no original game or C++ compiler:

```bash
scripts/repo-python scripts/ci.py --full
```

Public CI checks syntax, private-artifact exclusion, source profiles, ledgers,
build configuration and synthetic exact-oracle cases. It runs without the game,
compiler, Ghidra or optional Python packages. The historical
portable C++ semantic suite has been retired; [retained tests](tests/README.md)
cover exact comparison and repository tools. Exact checkpoints require affected
native builds and complete strict replay. A specific unresolved behavior or ABI
question can use a temporary probe under `.analysis/`.

Private preflight for reconstruction changes is:

```bash
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
```

On a fresh private workspace, provision tools as described in
[Tools](docs/TOOLS.md), then run `scripts/repo-python scripts/ghidra.py import` once.
Every query re-attests the executable and complete mapped code section;
inventory refreshes never overwrite reviewed ledgers.
For source changes, derive the actual affected providers from captured include
closures and manifest dependencies. Build and replay only those units, with
individual unit commands or explicit `--source` filters. New exact acceptance
requires affected cold builds; see [build and matching](docs/BUILD_MATCHING.md).

## Reference review

[Oracatt/Touhou20](https://github.com/Oracatt/Touhou20) is pinned locally under
ignored `_reference/Touhou20`. Its target hash matches ours. Its v1.00c label
comes from embedded strings; our v1.00a identification follows the independent
hash registry and supplied package. Both observations are preserved in provenance.

The [review](docs/REFERENCE_REVIEW.md) records the repository-wide evidence audit,
module dispositions, stale reports and independently verified absorption.
Validated source diagnostics route further analysis; reference source, build
layout and completion claims are not imported wholesale.

The [function-by-function review](docs/REFERENCE_FUNCTION_REVIEW.md) is complete
for all 6,945 indexed implementations, including one parser omission recovered
during manual review. All 113 parser-gap files are manually reconciled. The
[final audit](docs/REFERENCE_SUPPORT_REVIEW.md) records coverage and evidence
limits; nonexact implementations remain documented for further reconstruction.

## Documentation

Start with the [documentation index](docs/README.md). The main pages:

- [Current handoff](docs/RE_HANDOFF.md)
- [Project and engine guide](docs/PROJECT_GUIDE.md)
- [Source map](docs/SOURCE_MAP.md) and [original source files](docs/ORIGINAL_SOURCE_FILES.md)
- [Semantic index](docs/SEMANTIC_INDEX.md), [policy](docs/SEMANTIC_RECONSTRUCTION.md) and [history](docs/SEMANTIC_HISTORY.md)
- [Original class and file names](docs/ORIGINAL_NAMES.md)
- [Architecture and target inventory](docs/ARCHITECTURE.md)
- [Reconstruction workflow](docs/RE_WORKFLOW.md), [oracles](docs/ORACLES.md) and [build and strict matching](docs/BUILD_MATCHING.md)
- [Whole-game link](docs/GAME_LINK.md), [position independence](docs/POSITION_INDEPENDENCE.md) and [replay testing](docs/REPLAY_TESTING.md)
- [Focused evidence index](docs/EVIDENCE_INDEX.md) for the per-function notes in [docs/evidence/](docs/evidence)
- [Verified knowledge base](docs/KNOWLEDGE_BASE.md)
- [Reference review](docs/REFERENCE_REVIEW.md)
- [Agent rules](AGENTS.md)

## Credits

- [Oracatt/Touhou20](https://github.com/Oracatt/Touhou20): reference
  reconstruction, source diagnostics and behavioral investigations that guide
  our independent, function-by-function review.
- [N0zoM1z0/th095](https://github.com/N0zoM1z0/th095): reconstruction workflow,
  exact-oracle control plane, tracking conventions and README/progress layout.

## License

[MIT](LICENSE) for this repository's original code and TH095-derived control
plane. It grants no rights to the original game, downloaded tools or external
reference material. Maintained prose and commit messages are in English;
official names and original target evidence retain their original language.
