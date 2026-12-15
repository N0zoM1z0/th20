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
- **Semantic phase.** The policy is in
  [SEMANTIC_RECONSTRUCTION.md](SEMANTIC_RECONSTRUCTION.md), the subsystem
  navigation in [SEMANTIC_INDEX.md](SEMANTIC_INDEX.md) and every accepted
  batch in [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md). Both debt scanners
  report zero: this repository's
  (`scripts/repo-python scripts/report-semantic-debt.py`: offset-named
  members, offset or size suffixes, address names, view overlays,
  `Native*` names, raw offsets, absolute addresses and link-time aliases) and
  TH08's own `report-semantic-debt.py` run over `src/` (raw member access,
  absolute addresses, anonymous identifiers, opaque storage). The game link
  binds no name by address: every declared name has a definition.

All 3,815 units compare exact; the game links, is position independent and
replays the Lunatic all-clear with the original's state sequence.

## Next work

None is required for the semantic phase. Notes on evidence strength, for
anyone revisiting names:

- `unread_*`/`unused_*` names mean nothing in the reconstructed game reads
  the field; each proposal row says how that was checked (source uses, and
  for many fields a scan of the executable's instructions).
- A few protocol names rest on a single consumer (stone menu handles, the
  front tally group, the `ExtendedCommand` operand roles); their proposal
  rows record that.
- Two places keep the original's representation on purpose and say why in
  [SEMANTIC_INDEX.md](SEMANTIC_INDEX.md#representation-that-stays-as-it-is).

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
