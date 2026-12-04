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

Continue the single large `Animation::update` function at `0x0042B5D0`; do not
switch to another function until this one is exact. The current evidence and
focused compiler probe are in
[Animation::update VM reconstruction](ANIMATION_UPDATE_VM_RECONSTRUCTION.md)
and `scripts/probe-animation-update39470.py`.

Opcode 0x24 now stores its two writable `float_argument` pointers in native
operand-1 then operand-0 order before calling `polar_components`; its 327B/75
head/5-call block aligns 73/75 normalized heads. The opcode-2/3 function-owned
instruction streams match. Opcode 0x33 uses the
NaN-safe complemented comparison predicate to preserve the true/false skip
destinations; it is 862B/200 heads/17 calls versus 859B/200/17 native (3B
remain; instruction-head count matches). Opcode 0x5C's ten operand selectors use native helper-fallthrough /
JE-to-raw polarity; its first tangent component is assigned through a direct
conditional expression, and the end Vector3 constructor/setter share a real
scope. The 1348B/281-head/21-call block matches native branch profile
(10-JE/1-JNE/12-JMP), all five call-boundary NOP ordinals, and 122/281
normalized instruction heads.

The 0x54, 0x66, and 0x6B branches materialize native vector_50/vector_68/
vector_58 owner pointers, use helper-fallthrough/JE-to-raw selectors, and scope
the final interpolation call. All three blocks now match 402B/89 heads/5 calls
with their native post-call NOPs. Opcode 0x4F encloses its end Vector3 constructor/setter in a natural scope and
now matches 707B/153/13 native with all five call-boundary NOPs. Opcode 0x52
uses native helper-fallthrough/JE-to-raw operand selectors, distinct mode/start
receivers and two scoped setter NOPs; it matches 668B/141/12 native.
The five discarded child-spawn branches 0x72-0x76 now materialize their
separate parent Animation pointers and each match native block extent/head/call
counts (146B/34/3). Opcode 0x7A preserves its separate parent pointer in the
EffectInfo spawn call and matches 150B/36/3. Opcodes 0x78 and 0x7C also match
(444B/97/8 for 0x78); 0x77 reuses one parent/child pointer (427B/89/6
versus 421B/89/6), while 0x7C passes `this` directly (415B/87/6 versus
421B/89/6).
Its four conditional branches use native JE polarity; six call targets retain
native order, but block-relative offsets still differ. The two float helper
branches use volatile operand lvalues to preserve the native MSVC `/Od`
stack-argument reservation order. For 0x78, `local_114` first holds `this` as the parent
pointer and is then reused for the resolved child pointer.
Opcode 0x53 materializes its interpolation_1b4 duration owner before
operand conversion; its block is 512B/114 heads/13 calls versus 513B/114/13
native. Opcode 0x69 materializes seven interpolation_8c owners, uses direct
Motion* receivers for both conditional start setters, and passes both ordered
conditional polar operands directly; its 619B/134-head/13-call block is
630B/136/13 native with no extra constructor-call NOP (68/136 normalized heads). Opcode 0x50 passes three conditional integer operands directly into the
Color3 constructor in native MSVC argument order; its 452B/108/7-call block
matches native extent, heads and call sites, with both constructor-call NOPs
removed. Opcode 0x55 uses the same ordered conditional Color3 arguments for the
secondary RGB channel and also matches 452B/108/7 with both constructor-call
NOPs removed. Opcode 0x9E stores its second converted integer directly into
`base.variables.field_00`; the 209B/46/3 block has no allocation-call NOP. Opcode 0x9F similarly stores the converted float directly in
`base.variables.field_10`; its 141B/28/2 block is exact and has no allocation-
call NOP. Opcode 0x25 uses direct conditional radius locals and matches
463B/94/8 with no constructor-call NOP, removing the final extra call-NOP.
Opcode
0x63 retains six interpolation receiver-pointer lifetimes and two float-zero
SSE temporaries; five genuine setter scopes reproduce all six call-boundary
NOPs, giving 435B/97 heads/9 calls versus 461B/99/9 native. Opcode 0x64
likewise preserves all six call-boundary NOPs and has 435B/97/9 versus
461B/99/9 native; both pass their converted end scalar directly and use direct
float-zero setter temporaries.

Current whole-function candidate: **40,184B contribution** (39,544B code +
640B switch table), **8,558 heads**, frame `0x808` versus native `0x804`,
505/505 call-target order, 214 DIR32 relocations, and **14/505** physical call
sites matching with **38,248B** aggregate offset distance. Relative to the
4434f0a7 baseline, the combined case63/64 direct scalar lifetimes, case69
receiver reuse, case77/7C spawn lifetimes, 0x50/0x55 Color3 argument
recoveries, and 0x9E/0x9F/0x25 direct operand stores reduce the contribution
by 84 bytes, shrink the frame by 20 bytes, and improve aggregate call-site
distance by 23,926 bytes. The Boss remains NONEXACT.
Opcode 0x52 now matches 668B/141/12 exactly, including both native
call-boundary NOPs from natural C++ scopes. Opcode 0x5C matches 1348B/281/21
with all five native call-boundary NOP ordinals. Opcodes 0x54/0x6B/0x66 now
match 402B/89/5 each, including their final-call NOPs. The whole-function
census contains all **72/72** native call-boundary NOP ordinals and zero
candidate-only call-NOPs. Continue within `Animation::update` with the
remaining non-NOP code, stack-frame and relocation frontiers, the 0x77 handle
slot, and stack-slot reuse. Do not run an unrelated full cold replay. New
commits use the prefix `gpt-web: ...`.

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
