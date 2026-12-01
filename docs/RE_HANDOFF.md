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

[Game loading state and live-record reset](GAME_LOADING_STATE_EXACT.md) adds
23 complete exact functions in `src/SessionLoadState.cpp`, totaling 1,454 bytes.
The 422-byte PlayerRecord reset preserves 40 ordered calls; the 91-byte table
reset clears two words and resets both records. Session state interfaces retain
32-to-64-bit score zero extension, independent flag updates and the scaled
setter's upper-before-lower bound order. These are loading dependencies; the
4,119-byte parent itself is still pending.

The captured Session/PlayerRecord header closure selects 386 old units in
66 providers. With the new units, 409/409 affected-only canonical comparisons
pass from 67 fresh providers. All old COFF contents agree after accounting for
timestamps and the 17 providers' internal string-literal symbol renumbering;
all 33 consumer EH graphs pass complete comparison. The fresh Phase candidate
retains all 580 bytes and 37 relocation roles. Other recent frontier inputs
are unchanged. The target and 1,162 unaffected canonical products retain their
hashes. No compiler, Ghidra or replay job remains live.

Evidence is `.analysis/gpt61-game-load-state/{state-replay,canonical-proof,
consumer-proof,products-check,phase-proof}.log`, with attested `state.asm`,
`state.c` and `reset.c`. Canonical State and the latest Phase candidate are in
`build/gpt61-game-load-state/`. Earlier
[Game creation and deferred loading](GAME_CREATION_EXACT.md) evidence remains
valid for the allocation, callback, factory, Graphics launch and shared Worker.

## Next agent

Start with Game's loading member at `0x004BAD40` (4,119 bytes). It remains an
undefined interface with no exact credit. Current bounded evidence is
`.analysis/gpt61-game-creation/loading.c` and `load-return.asm`; older native
control-flow analysis is linked through [the Worker note](EXACT_WORKER_RECONSTRUCTION.md).
Preserve signed zero/-1 results, callback result discard and all routes through
failure `0x004BBD18`. The live-record reset and Session state interfaces are now
closed; see the new loading-state note for retained fields, repeated table reset
calls and the unsigned 32-bit primary-score argument. Next resolve the stage-row
selection, Progress profile interfaces and typed resource factories. Source/header changes need their complete captured closure;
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
receipt named in `config/match-units.toml`. Preserve the current loading-state
evidence and products above. Earlier creation evidence and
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
