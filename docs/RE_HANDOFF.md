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

[Game creation and deferred loading](GAME_CREATION_EXACT.md) is complete for its
bounded protocol: allocation 73, callback 17, creation 175 and Graphics launch
164 bytes. The void Worker instance shares the already-owned 176-byte function;
both complete 52-byte code/44-byte data EH graphs agree. Game now uses its
original class tag and public layout. Graphics callers share the actual
pointer-returning factory declaration; the callback discards the signed load
result without an incompatible function-pointer cast.

The captured header closure selects 197 old units in 86 providers. Four new
units give 201/201 passing fresh canonical comparisons in 88 providers. Of the
old providers, 64 retain complete COFF contents except timestamps. All 13
changed consumer EH graphs and complete Game/Graphics support paths pass.
Fresh VM and Draw candidates retain all 39,764/6,300 bytes and 719/235 relocation
roles. Other recent frontier inputs were unchanged and not rebuilt. The target
and 1,118 unaffected canonical products retain their hashes. The VM probe now
uses the class-kind symbol; its real-object check and stale-symbol rejection
control pass without another compile.

Evidence is in `.analysis/gpt61-game-creation/`: `creation-replay.log`,
`creation-canonical-proof.log`, `consumer-proof.log`, `game-proof.log`,
`graphics-proof.log`, `frontier-recheck.log`, `vm-probe-controls.log`,
`products-check.log` and the captured selections. No compiler, Ghidra or replay
job remains live. The user stopped autonomous reconstruction for handoff.

Documentation and artifact cleanup after this checkpoint change no native
inputs: replay scope is zero. Do not cold-replay the graph just to resume or
refresh this handoff. Inspect live Git state, then use the normal reconstruction
preflight when actually changing code or evidence. Derive overall progress from
the canonical ledgers, not historical batch totals.

## Next agent

Start with Game's loading member at `0x004BAD40` (4,119 bytes). It remains an
undefined interface with no exact credit. Current bounded evidence is
`.analysis/gpt61-game-creation/loading.c` and `load-return.asm`; older native
control-flow analysis is linked through [the Worker note](EXACT_WORKER_RECONSTRUCTION.md).
Preserve signed zero/-1 results, callback result discard and all routes through
failure `0x004BBD18`. Source/header changes need their complete captured closure;
replay only affected sources, with low-priority serial jobs.

Other questions are in [the backlog](RE_OPEN_BOSS_BACKLOG.md): Line/Infinite
rectangle angle lowering, shared list reset, general Draw, Particle, VM and
WeaponStone phase/progress. The two runtime-record pointer hypotheses under
`.analysis/gpt61-runtime-preclear/` remain unproven. Other stale providers are
listed in `.analysis/gpt61-laser-controller/remaining-stale-sources.txt`; inspect
their actual inputs individually rather than cold-replaying everything.

## Protected products

Preserve the target, supplied `../game_exe/`, pinned `.tools/`, this game's Wine
prefix, `ghidra-project/`, Factory runtime/cache and every canonical object and
receipt named in `config/match-units.toml`. Current creation evidence and
candidates are under `.analysis/gpt61-game-creation/` and
`build/gpt61-game-creation/`; the latter contains the latest VM and Draw
baselines. Popup drawing evidence and the Line, Infinite, Particle, phase and
progress baselines are under `.analysis/gpt61-popup-draw/` and
`build/gpt61-popup-draw/`. Keep `.analysis/gpt61-popup-runtime/`
allocation/update evidence and `.analysis/gpt61-game-final-retirement/`
lifetime proofs. Superseded noncanonical build objects have been removed;
historical command recipes can recreate their disposable outputs.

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
