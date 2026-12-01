# TH20 reconstruction — current handoff

Read [AGENTS.md](../AGENTS.md), then the focused owner note in
[the evidence index](EVIDENCE_INDEX.md). Inspect staged, unstaged and untracked
work before continuing. Use the session's requested commit prefix,
`scripts/repo-python`, and low-priority serialized native jobs (`nice -n 15`).
Ghidra queries go through `scripts/ghidra.py`; do not use REA or IDA.

## Target and live status

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256:

`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`

The embedded title/replay label is 1.00c in this same file. See
[target provenance](TARGET_PROVENANCE.md). No playable build has been linked
or runtime-validated. Read current counts from the ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Current checkpoint

[Game first-frame and delayed stage start](GAME_STAGE_START_EXACT.md) closes
`0x004BA940` (1,013 bytes) and `0x004BBF90` (656 bytes). Loading failure,
saved/current Background fades, delayed activation, original null paths,
84-byte EnemySpawn, virtual TaskInfo dispatch, voice selection and handle
cleanup retain their native order and returns.

The eight new complete units contain 1,889 bytes, 554 heads and 114 independent
relocation fields. Six authored functions add 1,869 exact bytes. The two task
getters retain unknown origins; folded index/assignment support has no duplicate
credit. The existing 53-byte worker cleanup now belongs directly to Graphics,
with its definition and four source consumers migrated together.

Five declaration headers and five implementation files select 364 old units in
149 providers. **372/372 affected-only comparisons pass from 150 fresh
providers**. Final Bullet declaration cleanup replays only its 133-unit,
53-provider header subset. All old runtime sections and roles are retained after the one
Graphics symbol migration in five providers. The VM, Dialogue and Draw
candidates retain their previous full bytes/roles and remain nonexact. Five
other recent candidates reuse unchanged closures. Game loading/default-data
proof passes again; the unchanged Stage provider and table/static-storage proof
retain prior evidence. The target, 1,018 unaffected canonical products and ten
unchanged frontier object/receipt files retain their hashes. The renamed worker
verifier's whole native smoke and obsolete-symbol rejection pass. No native job
is live.

Evidence is `.analysis/gpt61-game-start/`: `start.asm`, native interface and
Background allocation/base exports, `main-string-xrefs.txt`, `replay.log`,
`bullet-replay.log`,
`canonical-proof.log`, `products-check.log`, `runtime-differences.json`,
`frontier-recheck.log`, `loading-proof.log` and `worker-verifier.log`.
The canonical Start object and refreshed VM/Dialogue/Draw candidates are in
`build/gpt61-game-start/`. Private contexts and before-objects remain available.
Replay only affected source providers and run `prove_start.py --canonical` for
implementation changes; declaration changes require their captured closure.

Earlier [Game frame entry points](GAME_FRAME_EXACT.md),
[complete Game loading](GAME_LOADING_EXACT.md), [Card creation](CARD_CREATION_EXACT.md),
[primary Progress selection](PROGRESS_PRIMARY_PROFILE_EXACT.md) and
[Front stage loading](FRONT_STAGE_LOADING_EXACT.md) retain their evidence.

## Next agent

Continue with Front advancement at `0x004B4490` (666 bytes), called by the
now-exact Game frame before its final flag checks. Its complete decompilation is
`.analysis/gpt61-game-frame/frame-callees.c`. Inspect complete native control
flow and interfaces through the attested Ghidra frontend before implementing it.
Session current-score/field-60 getters are already proven 64-bit interfaces;
review Front's narrower/sign-extending uses against native instructions before
choosing its arithmetic expressions. The pause transition at `0x004E5F30`
(359 bytes) is independently exported in
`frame-interfaces.c` there. Bullet reset at `0x00483AD0` (592 bytes), called by
both new startup methods, is in `.analysis/gpt61-game-start/interfaces.c` and
remains pending; its maintained receiver and void result are now declared.

The Background factory/allocation/base exports establish the `0x336C` owner
and actual TaskInfo base. They also expose future creation/lifetime work at
`0x00477880`, `0x00471280` and `0x00471480`. Keep the current owner layout and
its preclear/EH evidence until those complete protocols are reconstructed.

The loader's remaining child interfaces are also concrete work. Whole native
callee/ABI evidence is `.analysis/gpt61-game-loading/interfaces-1.c` and
`interfaces.asm`, with factory/allocator evidence in
`.analysis/gpt61-game-load-factories/{factories,allocations}.c`. The earlier
`.analysis/gpt61-card-creation/game-loading-call-state.json` lists the 219
calls to 101 heads; it predates the maintained parent. Check individual callee
entries against the live ledgers before selecting work. Preserve allocation/null paths
and infer owners from their constructors rather than equal allocation sizes.

Front's maintained loader and complete stage storage retain their evidence.
Changes to `StageDefinition.cpp` require its canonical code replay and full
2,464-byte table/156-relocation/static-storage proof in `prove_stage_load.py`.
The 55-byte message-path builder still needs an independent anchor for its
`0x005C4C20` buffer: all three direct references lie inside that helper. The
64-byte animation prefetch producer at `0x004B5920` and Front's three frame
methods also remain pending.

Other questions are in [the backlog](RE_OPEN_BOSS_BACKLOG.md): Line/Infinite
rectangle angle lowering, shared list reset, general Draw, Particle, VM and
WeaponStone phase/progress. The two runtime-record pointer hypotheses under
`.analysis/gpt61-runtime-preclear/` remain unproven. Other stale providers are
listed in `.analysis/gpt61-laser-controller/remaining-stale-sources.txt`; inspect
their actual inputs individually rather than cold-replaying everything.

## Protected products

Preserve the target, supplied `../game_exe/`, pinned `.tools/`, this game's Wine
prefix, `ghidra-project/`, Factory runtime/cache and every canonical object and
receipt named in `config/match-units.toml`. Preserve
`.analysis/gpt61-game-start/` and `build/gpt61-game-start/`, including the private
contexts, before-objects, canonical Start product and three refreshed frontier
candidates. Preserve `.analysis/gpt61-game-frame/` and
`build/gpt61-game-frame/`, including private
contexts, before-objects, canonical Frame/Reset products and the four refreshed
frontier candidates. Preserve `.analysis/gpt61-game-loading/` and
`build/gpt61-game-loading/`, including private contexts, before-objects, the
canonical loading object and the eight preceding frontier candidates.

Keep `.analysis/gpt61-card-creation/` and `build/gpt61-card-creation/` for the
class-key/preclear investigation; `.analysis/gpt61-front-stage-load/` and its
`build/` products for complete Stage data/static-storage proofs;
`.analysis/gpt61-progress-primary/` and its `build/` products for the Progress
owner transfers; and `.analysis/gpt61-game-load-profile/`,
`.analysis/gpt61-game-load-state/`, `.analysis/gpt61-game-creation/` and their
`build/` products for completed profile/state/creation evidence.
Keep `.analysis/gpt61-popup-draw/`, `build/gpt61-popup-draw/`,
`.analysis/gpt61-popup-runtime/` and `.analysis/gpt61-game-final-retirement/`
for popup/native lifetime proofs. Completed evidence locations belong in their
focused notes and the evidence index rather than a cumulative checkpoint log.

Keep useful unresolved native evidence: `.analysis/player-state4043-{session,abi}/`,
`build/gpt61-player-state-abi/`, `.analysis/gpt61-runtime-preclear/`,
`.analysis/gpt61-linear-rectangle/`, `build/gpt61-linear-rectangle/`,
`.analysis/origin-boundary/runtime-542a0f/`, `.analysis/draw-boss-session/`,
`.analysis/gptweb-particle2884-owner-lifetime/` and its C2 trace/VCTIP products.
Preserve the associated compiler contexts while those questions remain open.
Completed evidence locations belong in their focused notes and the evidence
index, rather than a second cumulative checkpoint inventory here.

Keep tool-consumed `.analysis/{architecture,inventory,reference-functions,reference-review,progress,factory-runtime,bootstrap}`,
`ghidra.lock`, enemy opcode audit JSONs and `stage-resource-vm-cpu-compare.json`.
See [the workflow guide](RE_WORKFLOW.md) for retention and scoped validation.
Use `scripts/prune-generated-artifacts.py` in dry-run mode before cleanup.
