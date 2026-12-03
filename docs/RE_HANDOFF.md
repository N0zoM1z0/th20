# TH20 reconstruction handoff

The [exact ledger owner promotion](EXACT_OWNER_LEDGER_PROMOTION.md) credited
584 configured units that already replayed exactly but still had `unknown`
owners. Another 141 exact units are waiting on origin review; when a later origin
batch classifies a body as `authored`, promote it by the same rule.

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

## Where to resume

- **Title menu:** [TitleInf members](TITLE_INF_RECONSTRUCTION.md) lists the
  shared callees the 20 title substates still need. Cursor, Session and the
  small InputInf/StoneMenu/ProgressSave accessors form the next shared-header batch.
  Then pick substates with the fewest remaining unknown callees.
- **Sprite effect classes:** [EffectMenuWindowInf](EFFECT_MENU_WINDOW_RECONSTRUCTION.md)
  is the first complete class. Its `configure` waits on an Animation `+0x4A4`
  setter in `Animation.hpp`. ShortLine3's layout and draw loop are mapped there;
  its draw waits on one `Timer.hpp` method. Batch both header additions. The other
  classes (LineStone, Pyramid, ScreenSwitch, ShortLine 1/2, StoneGaugeLine) follow
  the same factory/allocation/vtable pattern.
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

The latest canonical source checkpoint is the
[Player death transition](PLAYER_DEATH_STATE_RECONSTRUCTION.md), in
`src/PlayerDeathProtocol.cpp`. The scoped replay and preserved-product evidence
are in `.analysis/gpt61-player-death-publication/`. The folded notification EH
graph keeps its existing `LaserController::draw` owner.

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

Leave `config/claims.csv` header-only. Serialize native jobs at reduced priority.
The ledger promotion changed no source or object. Its replay scope was the 584
promoted units plus the 141 review units, each compared with
`compare-coff-function.py --unit`. The EffectMenuWindowInf checkpoint changed
`EffectParameters.hpp`. Its 40 stale sources (180 units) were cold-built and
replayed in full; all passed. Keep `build/claude-menuwindow-canonical/`.
The shared accessor batch (CLAUDE/TITLE-02) changed Cursor, Session, TextLine,
InputInf, ProgressSaveManager and ItemResourceOwners headers. Its 134 stale
sources (638 units) were cold-built and replayed; all passed. `TitleInf.cpp`
was replayed again after typing its four Cursors. CLAUDE/TITLE-03 changed
`ProgressProfile.hpp` and `ProgressSaveManager.hpp`. Its 20 stale sources (87 units)
were cold-built and replayed; all passed.
