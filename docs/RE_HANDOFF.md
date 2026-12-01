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

[Complete Game loading](GAME_LOADING_EXACT.md) adds the full 4,119-byte exact
orchestrator at `0x004BAD40`. Its comparison owns 4,152 bytes, including the
alignment NOP and complete eight-entry switch table. All 1,064 instruction
heads, 363 independently bound relocations and fourteen orphan failure jumps
agree. Live record/configuration reads, resource decisions, waits, graphics/
worker transitions, virtual TaskInfo enable and signed zero/-1 results remain
intact. Three complete writable default arrays add 72 proven data bytes.

Five ordinary setters now bind the real Context/PlayerRecord fields to existing
folded heads without duplicate credit. New declarations preserve receiver/argument
ABIs, including the double-returning frame-time setters and unused ECL argument.
The existing typed Graphics draw hooks are cleared to null.

The captured declaration/implementation closure selects 850 old units in
257 providers; **851/851 affected-only canonical comparisons pass from 258 fresh
providers**. Of the old providers, 255 retain complete COFF contents apart from
timestamps/literal labels. The other two retain every old runtime section and
role, adding only the five verified setter bodies. All eight recent frontier
candidates retain their complete previous bytes and roles; they remain nonexact.
The complete Stage table/static-storage proof passes again. The target and
796 unaffected canonical products retain their hashes. No native job is live.

Evidence is `.analysis/gpt61-game-loading/`: `loading.asm`, native interface/
peer exports, `replay.log`, `canonical-proof.log`, `products-check.log`,
`runtime-differences.json`, `stage-proof.log` and `frontier-recheck.log`.
The canonical loading object and latest VM, Dialogue, Phase, Line, Infinite,
Particle, Progress and Draw candidates are in `build/gpt61-game-loading/`.
Private source/header contexts and the rejected setter-return probe remain
available. Loading implementation changes require source-filtered replay and
`prove_loading.py --canonical` for the full 72-byte data contribution and
folded bindings as well as the complete code/table. Header changes require
the captured consumer closure.

Earlier [Card creation](CARD_CREATION_EXACT.md),
[primary Progress selection](PROGRESS_PRIMARY_PROFILE_EXACT.md),
[Front stage loading](FRONT_STAGE_LOADING_EXACT.md),
[Item/Front creation](ITEM_FRONT_CREATION_EXACT.md),
[Progress integrity selection](GAME_LOADING_PROGRESS_EXACT.md),
[live-record reset](GAME_LOADING_STATE_EXACT.md) and
[Game creation/deferred launch](GAME_CREATION_EXACT.md) evidence remains valid.

## Next agent

Continue the Game owner with its frame member at `0x004BA4A0` (972 bytes),
draw member at `0x004BA870` (52 bytes), and the two 13-byte C callback bridges
at `0x004BD0B0` / `0x004BD3C0`. The exact loader registers these bridges at
priorities 19/2. Their native callback disassembly is in
`.analysis/gpt61-game-loading/interfaces.asm`; inspect complete member control
flow through the attested Ghidra workflow before implementing them.

The loader's remaining child interfaces are also concrete work. Whole native
callee/ABI evidence is `.analysis/gpt61-game-loading/interfaces-1.c` and
`interfaces.asm`, with factory/allocator evidence in
`.analysis/gpt61-game-load-factories/{factories,allocations}.c`. The earlier
`.analysis/gpt61-card-creation/game-loading-call-state.json` lists the 219
calls to 101 heads; it predates the newly maintained parent but its 21 missing
callee implementations remain pending. Preserve original allocation/null paths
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
`.analysis/gpt61-game-loading/` and `build/gpt61-game-loading/`, including the
private contexts, before-objects, canonical loading object and all eight latest
frontier candidates.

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
