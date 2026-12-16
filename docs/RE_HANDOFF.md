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

- **Representation.** No overlay view, raw offset, absolute address,
  offset-named member or address-named identifier is left: both this
  repository's `report-semantic-debt.py` (including filler bit-fields and
  offset-named types) and TH08's scanner run over `src/` report zero. Four places keep the original's representation and say why
  ([index](SEMANTIC_INDEX.md#representation-that-stays-as-it-is)).
- **Consumer.** Names come from cited producers and consumers
  ([proposals](semantic-name-proposals/)). Every `unread_*`/`unused_*` name
  is checked against the sources by `scripts/semantic/check_unread_names.py`;
  four contradicted names were renamed. Values no code sets say so in their
  evidence. A few names rest on a single consumer (stone menu handles, the
  front tally group, the `ExtendedCommand` operand roles); their rows record
  it.
- **Protocol.** 1,573 values in 121 value domains (script opcodes and
  variables, render modes, scene, sound, display and input ids, game flow,
  function-chain priorities, ANM file slots, menu, sprite and object states)
  and 246 bits in 43 flag domains (object, script, input and instruction
  selector flags) are named in seven `*Protocol.hpp` headers. Dispatchers,
  state transitions, flag masks and literal call arguments use them; flag
  views name every used bit and pad the rest anonymously. Seven index or
  random-pick switches and a few boolean, index or unsettled fields stay
  numeric with a recorded reason ([index](SEMANTIC_INDEX.md#protocol-domains)).
- **Ownership.** Each function has one source owner in
  `config/match-units.toml`; the whole-game link binds every declared name
  to a definition (no member view, no alias) and stays position independent.
- **Oracle.** All units exact after a full rebuild; PI unchanged (five
  baseline initialized-data differences); Lunatic replay equal (see
  [REPLAY_TESTING.md](REPLAY_TESTING.md)); a headless smoke run reaches the
  title and player select.
- **Memory.** This page, the index, the history and the proposal tables
  record the result. `scripts/final-check.py` guards it: the debt report
  fails on any finding, `apply_protocols.py --check` fails on a numeric
  protocol value, flag mask or call argument or an unclassified numeric
  switch, `name_d3d_states.py --check` fails on a numeric Direct3D state,
  and the unread-name check fails on a read.

## Next work

None is required for the semantic phase. Open questions that new evidence
could settle: the meaning of `BulletDrops` modes 2 and 3 and of the laser
`state = 3` written by `cancel_self`, and whether `player_state::clearing_lasers`
is reachable.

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
