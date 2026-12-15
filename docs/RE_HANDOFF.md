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
  batch in [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md). The debt report is at
  zero in every source category, as in TH08:

      scripts/repo-python scripts/report-semantic-debt.py

  | Category | Uses |
  | --- | ---: |
  | Offset-named members (`field_7c`, `local_d8`, `unread_04`) | 0 |
  | Other offset or size suffixes (`timer_12400`, `draw_mesh_2425`) | 0 |
  | Address-suffixed names | 0 |
  | View overlays and `Native*`/`native_*` names | 0 |
  | Raw byte offsets | 0 |
  | Link-time aliases | 57 |

  The remaining aliases are the original linker's identical-code folding
  (lambda helpers, `std::forward` instantiations that this compiler treats
  as intrinsics, equal getters, the folded draw preparation pairs) and
  compiler literals sharing an address with a named constant. Each is
  listed in `build/game/bindings.json` after a link.

All 3,815 units compare exact; the game links, is position independent and
replays the Lunatic all-clear identically.

## Next work

The semantic phase meets the TH08 bar. Useful follow-ups, none blocking:

1. Names marked `unread_*`/`unused_*` state that nothing in the game reads
   the field; a runtime watch could still find a writer-only role.
2. Several protocol names rest on one consumer (the stone menu handles, the
   front tally group, `ExtendedCommand` operands); their proposal rows say
   so.
3. `GlyphTaskListAccess::push_back` and `CARD_SCRIPT_ENTRY` keep the
   original's representation (see the index); a later compiler/STL match
   could replace them.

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
