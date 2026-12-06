# TH20 reconstruction handoff

The [exact ledger owner promotion](EXACT_OWNER_LEDGER_PROMOTION.md) credited
584 configured units that already replayed exactly but still had `unknown`
owners. About 130 exact units are still waiting on origin review (`review`
disposition); when a later origin batch classifies a body as `authored`, promote it
by the same rule. Units whose origin is `exclude` (library/CRT) are never credited.

Origin/boundary review passed 80% of the full physical candidate ledger at
`cd1d054f`. That milestone did not change the native build graph or exact
acceptance. The [evidence index](EVIDENCE_INDEX.md) links the reviewed batches,
including [stream extraction](ORIGIN_STL_STREAM_EXTRACTION_REVIEW.md),
[Windows input and PNG capture](ORIGIN_WINDOWS_IMAGE_AND_INPUT_REVIEW.md),
[filesystem paths and errors](ORIGIN_FILESYSTEM_PATH_CONSUMERS_REVIEW.md), and
[ECL cache and callback-list storage](ORIGIN_ECL_CONTAINER_NESTING_REVIEW.md).
Mixed physical aliases still belong in `review`.

Read [AGENTS.md](../AGENTS.md) before changing source or acceptance. Derive current
counts from the ledgers rather than historical notes:

```sh
git status --short --branch
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

`config/function-origins.csv` tracks physical origin and boundary decisions;
`config/match-units.toml` and `config/matches.csv` track exact comparisons and
credit. Source presence, origin and exactness are separate. There is no playable
whole-game build. Use the commit prefix requested for the new session.

## Active focus — Animation::update VM Boss

Do not switch away from `Animation::update` at 0x0042B5D0 until the
native-type migration is accepted. The maintained source remains NONEXACT,
but the proposed natural C++ migration has passed the real canonical
comparator at the original source path: 39,470/39,470 coverage bytes,
40,752/40,752 complete contribution bytes (including the generated tables),
all 721 relocations. The real Timer copy-assignment overload at 0x429280
also passes its original 29-byte body. See
[Animation VM reconstruction](ANIMATION_UPDATE_VM_RECONSTRUCTION.md).

Two pending patches under scripts/ contain the precise source/type migration
and the complete canonical unit manifest (including the Timer symbol rename).
The authored VM credit row is deliberately not yet added. AnimationBinding's
raw template-copy contract has been prepared in the maintained source.

The captured changed-header closure has 494 existing objects / 1,745 units.
Original-path staging currently covers 354 providers / 1,598 units, plus
the complete VM unit; 140 providers / 147 units remain. The private native-type
VM replay also passed its full 40,752-byte contribution and 721 relocations.
The maintained source still awaits final closure installation. Do not run unrelated
whole-graph replay. Stage individual affected providers at their original
source and object paths:

```sh
scripts/repo-python scripts/stage-animation-update-native-types.py --list
scripts/repo-python scripts/stage-animation-update-native-types.py --source Interpolation.cpp
```

Use a timeout appropriate to the number of units in the selected provider.
Completed actual compiler objects and receipts are preserved under
`.analysis/native-vm-migration-staging/validated/` at their original
relative paths; original maintained inputs and objects are restored
after each stage. If interrupted, inspect the actual worktree and use
`--recover` for a stage with saved active backups, without resetting
unrelated changes. The earlier private-path lambda mismatch is resolved
by using the real source path. A portion of the pre-migration receipts
already reference older Animation.hpp hashes; the new staged receipts
must be verified against the final migrated inputs rather than relying on
those old receipts. Once all affected providers pass, install the proposed
sources and actual staged artifacts, strictly recheck receipts and
complete canonical units, and only then credit the Boss. Commit prefix:
`gpt-web: ...`.

## Where to resume

- **Title menu:** [TitleInf members](TITLE_INF_RECONSTRUCTION.md) starts with a
  status table. All title draws, both dispatchers and twelve update substates are
  exact. Five update substates remain (score entry, replay list, player data,
  replay save, achievements), each with its unresolved callees listed. Most open
  callees are small leaves or folded bodies; declare them in their owner's header and
  bind them by address. Batch header changes that reach large include closures
  (`Session.hpp` ~90 objects, `AnimationHandle.hpp`/`Timer.hpp` ~500, `Graphics.hpp`
  and `Worker.hpp` ~1,100) into one replay.
- **Sprite effect classes:** [EffectMenuWindowInf](EFFECT_MENU_WINDOW_RECONSTRUCTION.md)
  and ShortLine3 are matched, except ShortLine3's allocation. MSVC emits its
  `__autoclassinit2` only for a `class` type with a direct pointer member, which
  ShortLine3's known layout lacks. The other classes (LineStone,
  Pyramid, ScreenSwitch, ShortLine 1/2, StoneGaugeLine) follow the same
  factory/allocation/vtable pattern.
- **Player state frame:** The [4,072-byte contribution](PLAYER_STATE4043_NATIVE_FRONTIER.md)
  is source-present but not exact. The Shot call at `0x004F83D5` and death call at
  `0x004F794D` have independent callee proofs. Bind the remaining data and call
  identities or pick another complete owner from the [exact backlog](RE_OPEN_BOSS_BACKLOG.md).
- **Shot initializer:** The [private comparison](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
  binds 124 of 126 fields and matches 2,964 of 2,972 bytes. The zero-only callback
  table at `+0x1B7` and origin at `+0x21D` are unresolved. The two readonly producers
  agree in extent but disagree on the offset of the zero-only symbol. Seek an
  independent native table bound; neither the existing producers nor the dependent
  beam-origin proof can settle it. Do not change `Vector3` for this hypothesis.
- **Origin follow-up:** Start from typed native receivers in
  [Enemy/ECL](ORIGIN_ENEMY_ECL_OWNER_REVIEW.md) or [Player/item](ORIGIN_PLAYER_ITEM_COMBAT_REVIEW.md),
  or from the reviewed stream and filesystem owners. Check the complete original
  body and linked scopes before accepting another entry.

The latest checkpoints are the title series (CLAUDE/BIG-01 and TITLE-07 to
TITLE-14). The earlier [Player death transition](PLAYER_DEATH_STATE_RECONSTRUCTION.md)
(`src/PlayerDeathProtocol.cpp`) keeps its scoped replay evidence in
`.analysis/gpt61-player-death-publication/`. The folded notification EH graph keeps
its existing `LaserController::draw` owner.

## Preserve the private workspace

Keep the locked `resources/th20.exe` (Japanese v1.00a Steamless, with an embedded
1.00c label), supplied `../game_exe/`, the attested Ghidra project, and this game's
Wine prefix and isolated Java settings. See [target provenance](TARGET_PROVENANCE.md)
and [shared tools](SHARED_TOOLS.md). Reuse the existing workspace; a handoff is not
a reason to reimport the target or rebuild the unchanged exact graph.

Preserve current manifest objects and receipts, including
`build/gpt61-player-death-publication/Protocol.obj`. Private evidence does not ship
with the Git checkout. Keep the paired source/object contexts for the open Shot,
Movement, StateFrame, Yellow-Reimu, Draw, particle, Bullet and SDK questions. The
[Shot frontier](PLAYER_SHOT_INITIALIZATION_FRONTIER.md) links the readonly producers
and acquisition contexts; retain `build/gpt61-player-shot-fire/Initialize-private.obj`
and the `Hit-private.obj`, `Interfaces-private.obj` and `Position-cpp20.obj` controls
under `build/gpt61-shot-hit/`. Keep the frozen `.analysis/gpt61-player-death/` inputs
and its private protocol controls. Distinguish reusable byte/relocation proof scripts
from one-off publication drivers before pruning either.

Leave `config/claims.csv` header-only. Serialize native jobs at reduced priority;
a cold replay costs about 8 s per object, and a running replay holds the compiler
gate, so probes wait behind it. Before a long replay, grep `target_address` for an
existing owner at each new unit's address. Then replay the edited source alone
(`replay-exact-units.py --source src/<File>.cpp`) before the full stale set.
Structural-exact output hides wrong call targets between same-shaped overloads, and
a replay stops at its first failure.

The latest checkpoint (CLAUDE/TITLE-14) changed `Session.hpp`, `ItemResourceOwners.hpp`
and `TitleInf.hpp`; all 108 stale sources (574 units) were cold-built and replayed
and passed. Earlier checkpoint scopes are recorded in their own documents. Keep the
canonical directories `build/claude-canonical/`,
`build/claude-menuwindow-canonical/`, `build/claude-title-canonical/`,
`build/claude-big-canonical/` and `build/claude-replay-canonical/`.
