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

## Completed focus — Animation::update VM Boss

`Animation::update` at `0x0042B5D0` is now EXACT and the native-type
migration is installed. The complete function contribution strictly
compares 39,470/39,470 coverage bytes and 40,752/40,752 bytes including
all 721 relocations. `Timer::operator=(const Timer&)` is exact at 29/29
bytes. The final changed-header closure passed 1,746/1,746 strict units
with 495/495 fresh receipts; a second strict run passed 1,747/1,747 units
across the same 495 objects. The 8-leaf verifier passed 305/305 bytes.

The source/configuration migration is committed at `d5d812f3`:
`gpt-web: install exact native Animation VM reconstruction`. The draw-Boss
parent also passed its 5,993-byte canonical comparison and native CFG audit.
No whole-project cold replay was run.

`AnimationPoolOwner::draw` at `0x00443880` is also exact: 5,993/5,993
function bytes, 6,316/6,316 complete contribution bytes and 235 relocations
under `/Od /Ob1`. Four natural `__forceinline` width adapters preserve the
native XMM1 reloads; the native 49+31 switch CFG and 123 call roles pass.

Do not repeat the VM migration staging. Its retained staged objects and
receipts are under `.analysis/native-vm-migration-staging/validated/`, and
the pre-install backup is under `.analysis/native-vm-migration-install-backup/`.
The current focus is `th20::Bullet::run_extended_commands()` at
`0x0047DCF0` (12,140 native bytes), in
`src/BulletRunExtendedCommands.cpp`. All 34 primary opcodes have natural C++
handlers; the fresh MSVC 19.44 `/Od /Ob0` candidate preserves 210/210 original
E8 target roles, all 53 switch-table alias relationships, 34/34 primary opcode
coverage, and 38/38 in-body DIR32 relocations. The parent remains NONEXACT at
12,162/12,140 bytes and 2,495/2,490 instruction heads; frame `0x53C` versus
native `0x534`.

The native zero-opcode terminator and integer-word semantics for opcodes 8,
11, 16, 26 and 30 are restored. Opcode 9 follows native raw-operand and
argument-staging order in both high-bit and low-bit paths. Opcode 10 restores
the conditional `cancel_script = -1` update before `cancel(0)`. Opcode 27 uses
nested C++ subtype dispatch with native Type-0/default and Type-1 completion
paths; cancel paths destroy their scoped parameter objects before continuing.
Opcode 24 explicitly writes the two zero-valued spawn fields after health.
Opcode 25 has its own `field_38` increment and loop continuation. Opcode 29
matches the native `xorps` / `COMISS` / `JBE` compare sequence. Opcode 23
snapshots the position words before `at(12)` through aggregate assignment.

Recent compiler-directed control-flow work restored three call-bounded regions:
Opcode 30/26 case-local break trampolines make regions 95 and 97 exact
(27/123 and 24/112); moving the no-op/default labels 5/14/28/default before
Opcode 23 and giving Opcode 33 its own break makes region 201 exact (25/113).
Opcode 13's named allocator lifetime matches native region 117 (4/8), and its
scoped owner/parameters plus loop continuation make region 131 exact (11/54).
Its short-circuit cancel expression restores cleanup-entry region 129 (2/10)
while preserving conditional cancellation. Using the original nonzero value
as the comma-expression result shrinks the parent to 12,161/12,140 bytes
(2,494/2,490 heads) and removes the 19 prior one-byte branch-distance shifts.

Only four call-bounded regions remain nonexact:

| Region | Native | Candidate | Focus |
|---:|---:|---:|---|
| 86 | 7/39 | 9/50 | Opcode 6 default X store |
| 87 | 10/54 | 12/66 | Opcode 6 default Y store |
| 88 | 7/35 | 7/34 | Opcode 6 following field store |
| 89 | 9/48 | 9/47 | Opcode 6 following field store |

Opcode 6 remains the main compiler problem: C++20 built-in assignment evaluates
the RHS before the LHS, while native code calls `at(4)` before loading the
screen constants. Block-scoped references preserve that order but spill and
reload the returned pointer. Pointer-returning `at()` changes the decorated
COFF target and fails the native call-role verifier, so the API must remain a
reference. Continue with compiler-behavior and lifetime experiments focused on
this parent; do not run a whole-project cold replay or move to another function
before it is exact.

A new minimal C++20 control uses an inline `Vector3` member backed by `std::atomic_ref<float>::store` to reproduce the native default-store window under `/Ob1`. The full `/Ob1` parent still loses required call roles, so this is a compiler lead rather than a promoted solution; see [the focused compiler experiments](BULLET_12140_COMPILER_EXPERIMENTS.md). The focused audit is
`scripts/verify-bullet-command-candidate-roles.py`.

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
