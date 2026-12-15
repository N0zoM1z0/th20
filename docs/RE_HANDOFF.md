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
  [SEMANTIC_RECONSTRUCTION.md](SEMANTIC_RECONSTRUCTION.md) and every accepted
  batch in [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md). Done so far:
  - all 22 link-time member views and almost all `Native*View` overlay types
    are folded into their real owners;
  - classes and several methods use ZUN's original names from RTTI and
    allocation labels ([ORIGINAL_NAMES.md](ORIGINAL_NAMES.md));
  - pooled float constants are literals where the bytes allow;
  - 245 address suffixes were dropped.

Live numbers:

    scripts/repo-python scripts/report-reconstruction-status.py --summary
    scripts/repo-python scripts/report-semantic-debt.py

At this handoff (commit `5288bd79`), the debt report shows:

| Category | Uses | Distinct |
| --- | ---: | ---: |
| Offset-named members | 5,992 | 469 |
| Address-suffixed names | 1,310 | 167 |
| View overlays | 52 | 10 |
| Constant byte offsets | 132 | 71 |
| Link-time aliases | 105 | 105 |

All 3,815 units compare exact.

## Next work, in order

1. **Finish the member-naming batch.** Six read-only reviews proposed about
   900 evidence-backed names for offset-named members and offset-named
   accessors. They cover the player, enemy/ECL, animation, laser/HUD,
   system and text/progress classes. Each row cites a producer or consumer;
   see [docs/semantic-name-proposals/](semantic-name-proposals/). A first
   application is saved locally as `.analysis/semantic-names-wip/` (the
   applied patch, the class-scoped list and the remaining compile errors).
   It was not committed, because about 100 errors remain:
   - derived classes use base members implicitly (the laser families' `speed`
     and `field_74`);
   - Stone `.inc` macro bodies.

   Re-run `scripts/semantic/apply_names.py` on the TSVs, then
   `scripts/semantic/fix_member_errors.py build/semantic/scoped-renames.tsv`.
   Extend the fixer to resolve the owner through base classes, then apply
   `build/semantic/deferred.tsv` (`LaserDataInf::field_7c` becomes `speed`
   only after the old `speed` became `width`).
2. **Constant byte offsets** (`reinterpret_cast<std::uint8_t*>(this)+0x...`),
   now mostly inside SprtCtrlInf, AflDIB and CardInf methods.
   `scripts/semantic/member_offsets.py HEADER CLASS` prints compiler member
   offsets, which map each cast to a named member.
3. **Remaining address-suffixed names** whose base collides (`draw_shape_43xxxx`,
   `restart_state_41db40..41dbc0`, `update_44dfb0`) and the `native_*` pooled
   constants that must stay named. A constant the original loaded from memory
   is a named value; give it a value name.
4. **Protocols.** Scene ids (`Graphics::field_b08/b0c/b10`, set through
   `request_scene` and `set_next_scene`), ECL opcodes and variable ids,
   GraphicsFlags bits 4/7/8/10/11/13.
5. **Link-time aliases.** These are mostly ICF-folded getters, which become
   methods on the real owner (see the window and matrix getters in the
   history), and literal-pool constants.
6. A `SEMANTIC_INDEX.md` subsystem navigation page in the TH08 style, once the
   names settle.

The glyph task queue view (`NativeGlyphQueueView`) wraps the `std::pmr::list`
at 0x005B66E0. Its submit body calls `std::_Unfancy`, which `push_back` does
not, so the original wrapper type is still open.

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
