# TH20 reconstruction handoff

Start with [AGENTS.md](../AGENTS.md), this page and the live ledgers in
`config/`. Work happens on branch `semantic-readable`; `main` holds the exact
reconstruction, the whole-game link, position independence and replay
acceptance.

## Current state

- **Exactness.** 3,253 of 3,255 authored functions are canonical exact
  (967,886 of 969,050 bytes). The two open bodies are the 578-byte ASCII
  renderer (0x0044B020) and the 586-byte centered text caller (0x0044ADD0).
  Both hit the same SSE evaluation-order question. The user chose to leave
  them; see [the backlog](RE_OPEN_BOSS_BACKLOG.md).
- **Whole game.** `scripts/build-game.py` links all sources into a playable
  executable ([GAME_LINK.md](GAME_LINK.md)). The link is position independent
  ([POSITION_INDEPENDENCE.md](POSITION_INDEPENDENCE.md)), and a full Lunatic
  all-clear replay matches the original frame by frame
  ([REPLAY_TESTING.md](REPLAY_TESTING.md)).
- **Semantic phase.** Complete against TH08's six closures
  (TH08 `SEMANTIC_PLAYBOOK.md`, "Define completion as several closures").
  The policy is in [SEMANTIC_RECONSTRUCTION.md](SEMANTIC_RECONSTRUCTION.md),
  navigation and the protocol domains in [SEMANTIC_INDEX.md](SEMANTIC_INDEX.md),
  and every accepted batch in [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md).

All 3,815 units compare exact; the game links, is position independent and
replays the Lunatic all-clear with the original's state sequence.

## Semantic closures

Checked by hand against TH08's six closures on 2026-12-16; the audit and
its fixes are in [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md#audit-against-th08s-closures--2026-12-16).

- **Representation.** No overlay view, raw offset, absolute address,
  offset-named member, address-named identifier or index-numbered member is
  left: `report-semantic-debt.py` (now also `numbered-member`) and TH08's
  scanner report zero over `src/`. Comments name fields instead of byte
  offsets. A few places keep the original's representation and say why
  ([index](SEMANTIC_INDEX.md#representation-that-stays-as-it-is)).
- **Consumer.** Names come from cited producers and consumers
  ([proposals](semantic-name-proposals)); `check_unread_names.py` checks
  every `unread_*`/`unused_*` name. Float constants are named for their
  meaning where every use shares one (`playfield_height`, `unset_value`).
  A few names rest on a single consumer (stone menu handles, the front tally
  group, the `ExtendedCommand` operand roles); their rows record it.
- **Protocol.** 120 value domains and 43 flag domains in seven
  `*Protocol.hpp` headers cover opcodes, variables, modes, states, ids,
  priorities, file slots and flag bits; dispatchers, transitions, masks,
  call arguments and function-chain results (`chain_action`) use them. File
  tags are `four_cc` constants and Win32/Direct3D values use SDK names.
  Script-local numbers stay numeric with the reason recorded
  ([index](SEMANTIC_INDEX.md#values-that-stay-numeric)).
- **Ownership.** Each function has one build owner in
  `config/match-units.toml`; the whole-game link binds every name to a
  definition and is position independent. The emission owner, ZUN's original
  source file, is mapped from the allocation labels in
  [ORIGINAL_SOURCE_FILES.md](ORIGINAL_SOURCE_FILES.md); the sources are not
  merged into those files (see that page).
- **Oracle.** All 3,815 units exact after a full rebuild; PI unchanged
  (five baseline initialized-data differences); the Lunatic replay gives the
  original's state sequence ([REPLAY_TESTING.md](REPLAY_TESTING.md)).
- **Memory.** [PROJECT_GUIDE.md](PROJECT_GUIDE.md), [SOURCE_MAP.md](SOURCE_MAP.md),
  the semantic index and history and the proposal tables hold the result;
  [README.md](README.md) indexes the pages and the matching-era notes are in
  [evidence/](evidence). `scripts/final-check.py` guards the surface: the
  debt report, `apply_protocols.py --check` (protocol values, masks, call
  arguments, unclassified switches), `name_d3d_states.py --check`,
  `check_chain_returns.py` (numeric function-chain results) and the
  unread-name check.

## Next work

None is required for the semantic phase. Optional follow-ups:

- Name the bullet sprite-type ranges that pick a cancel spark, from the
  sprite table of `bullet.anm`.
- Merge the per-function sources into ZUN's original files
  ([ORIGINAL_SOURCE_FILES.md](ORIGINAL_SOURCE_FILES.md)); each merged object
  needs an exact replay, because string-literal and COMDAT order change.
- Replace the per-file input-view macros (`TITLE_INPUT`, `ENDING_INPUT`, ...)
  and their 20 expanded copies with one shared helper; the selector and view
  index differ in a few copies (`(4 & 1)` with view 2), so keep both
  arguments.

Open questions that new evidence could settle: the meaning of `BulletDrops`
modes 2 and 3 and of the laser `state = 3` written by `cancel_self`, and
whether `player_state::clearing_lasers` is reachable.

## How to verify a semantic batch

Renames of widely used names change decorated names across the graph.
Recompiling the stale objects and comparing every unit is the affected scope,
and is fast with parallel compiles:

    JOBS=12 scripts/semantic/verify_graph.sh TAG
    scripts/repo-python scripts/validate-tracking.py --require-target
    scripts/repo-python scripts/run-game.py --name built --seconds 40 --shots 2 \
        --keys Return,sleep:8,z,sleep:2,z,sleep:2,z
    scripts/repo-python scripts/final-check.py

`verify_graph.sh` rebuilds stale objects (receipt-tracked headers), links the
game, compares all units and runs the PI verifier. If a renamed decorated
name differs only in back-references, `scripts/semantic/sync_names.py`
copies the compiler's spelling into the manifest; targets and addends never
change. See [TOOLS.md](TOOLS.md#parallel-builds) for compiler slots
(`TH20_COMPILER_SLOTS`).

## Operating rules

- Inspect staged, unstaged and untracked changes first.
- The target is the Japanese 1.00a Steamless executable, SHA-256
  `a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
  Embedded strings say 1.00c; preserve both observations.
- Use the pinned MSVC 19.44.35211 x86 compiler with per-unit profiles, and
  the attested [Ghidra workflow](GHIDRA.md).
- Keep game runs headless: private Xvfb, no sound device.
- Do not touch other repositories' Wine prefixes or wineservers.
- Never deduplicate `#include` lines. The Stone sources include the same
  `.inc` several times under different macros.
- Commit each validated batch with the prefix the user requests.

## Protected local inputs

Preserve the executable, supplied game files, Ghidra project, compiler/SDK,
game-specific Wine/Java state, canonical objects and receipts, and
`build/game/replay` (the replay acceptance captures). Old private output
paths cited by dated evidence documents may be gone. Reproduce a probe from
its source, recorded profile and Git provenance; a missing artifact is not a
new mismatch.
