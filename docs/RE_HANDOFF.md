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

[Game frame entry points and draw resets](GAME_FRAME_EXACT.md) closes the
complete 972-byte update, 52-byte draw and two 13-byte C callbacks. The frame
retains all 0/1/3 results, loading/freeze/demo transitions, signed scene deadline,
real saved Background release and counter/timer order. Draw retains the flag
branch omitted by the decompiler, even though both paths return 1.

The complete related protocol adds fifteen exact units: 1,633 bytes,
495 instruction heads and 77 independently bound relocations. Eight authored
functions add 1,280 exact bytes. Seven isolated accessors/wrappers retain unknown
origins. The complete empty PlayerRecord hook binds an existing folded head
without duplicate credit. Five methods in the existing AnimationPool reset
source now match, including the actual four-field write order.

Eight declaration headers select 607 old units in 172 providers;
**622/622 affected-only canonical comparisons pass from 174 fresh providers**.
A final correction preserves the stage-preparation method's 32-bit return;
its 56-unit, 17-provider Game-header subset passes again. All old providers
retain complete runtime sections and relocation roles. The fresh VM, Dialogue,
Phase and Draw candidates retain their previous bytes and roles and remain
nonexact. Line, Infinite, Particle and Progress have unchanged
captured closures and reuse their evidence. The complete Game loading/default
arrays and Stage table/static-storage proofs pass again. The target, 968
unaffected canonical products and eight unchanged frontier object/receipt files
retain their hashes. No native job is live.

Evidence is `.analysis/gpt61-game-frame/`: attested `frame.asm`,
`frame-interfaces.c`, `scene-request.c`, `reset.asm`, `frame-callees.c`,
`replay.log`, `interface-replay.log`, `canonical-proof.log`, `products-check.log`,
`runtime-differences.json`, `frontier-recheck.log`, `loading-proof.log`
and `stage-proof.log`. Canonical Frame/Reset objects and the four refreshed
frontier candidates are in `build/gpt61-game-frame/`. The private context,
`input-mode-attempts.md` and before-objects remain available. Replay only the
affected source providers and run `prove_frame.py --canonical` for
implementation changes; declaration changes require their captured closure.

Earlier [complete Game loading](GAME_LOADING_EXACT.md),
[Card creation](CARD_CREATION_EXACT.md),
[primary Progress selection](PROGRESS_PRIMARY_PROFILE_EXACT.md),
[Front stage loading](FRONT_STAGE_LOADING_EXACT.md),
[Item/Front creation](ITEM_FRONT_CREATION_EXACT.md),
[Progress integrity selection](GAME_LOADING_PROGRESS_EXACT.md),
[live-record reset](GAME_LOADING_STATE_EXACT.md) and
[Game creation/deferred launch](GAME_CREATION_EXACT.md) evidence remains valid.

## Next agent

Continue the Game owner with its first-frame initializer at `0x004BA940`
(1,013 bytes) and stage-frame preparation at `0x004BBF90` (656 bytes). Their
independent native bodies, together with Front advancement at `0x004B4490`
(666 bytes), are in `.analysis/gpt61-game-frame/frame-callees.c`. The complete
frame calls the initializer at timer zero and preparation at timer 30. Preserve
its native return, null and control-flow paths when implementing these bodies.
The 359-byte pause-screen transition at `0x004E5F30` is independently exported
in `frame-interfaces.c` and remains pending.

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
`.analysis/gpt61-game-frame/` and `build/gpt61-game-frame/`, including private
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
