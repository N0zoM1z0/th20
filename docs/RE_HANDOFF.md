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

[Game loading Progress selection](GAME_LOADING_PROGRESS_EXACT.md) adds five
complete exact functions in `src/ProgressSelection.cpp`, totaling 478 bytes.
Profile lookup preserves signed bounds and null results. Configuration selection
uses two real metadata tables at +128/+148, takes recursive lock 20 and checks
integrity before reading the mode-selected value. Integrity failure requests
window exit status -2, leaves metadata intact and still returns zero.
Both complete 52-byte EH code/44-byte data graphs and the shared 19-byte actual
metadata accessor agree.

The Progress/Window header closure selects 147 old units in 43 providers.
Including the new functions, 152/152 affected-only canonical comparisons pass
from 44 fresh providers. All old COFF contents agree after accounting for
timestamps and internal string-literal label numbers, including both original
metadata/snapshot constructors. The fresh Draw candidate retains all 6,300
bytes and 235 relocation roles. Other recent frontier inputs are unchanged.
The target and 1,210 unaffected canonical products retain their hashes.
No compiler, Ghidra or replay job remains live.

Evidence is `.analysis/gpt61-game-load-profile/`: `profile-replay.log`,
`canonical-proof.log`, `products-check.log`, `draw-recheck.log`, attested
`profile.asm` and the focused decompilations. Canonical Selection and the latest
Draw candidate are in `build/gpt61-game-load-profile/`.

The preceding [live-record reset checkpoint](GAME_LOADING_STATE_EXACT.md)
remains valid: 23 complete exact Session/PlayerTable/PlayerRecord dependencies,
with 40 ordered reset calls, score zero extension and upper-before-lower bound
ordering. Its evidence is `.analysis/gpt61-game-load-state/`; its canonical
State and latest Phase candidate are in `build/gpt61-game-load-state/`.
[Game creation and deferred loading](GAME_CREATION_EXACT.md) retains the exact
allocation, callback, factory, Graphics launch and shared Worker protocol.
The 4,119-byte loading parent remains pending.

## Next agent

Start with Game's loading member at `0x004BAD40` (4,119 bytes). It remains an
undefined interface with no exact credit. Current bounded evidence is
`.analysis/gpt61-game-creation/loading.c` and `load-return.asm`; older native
control-flow analysis is linked through [the Worker note](EXACT_WORKER_RECONSTRUCTION.md).
Preserve signed zero/-1 results, callback result discard and all routes through
failure `0x004BBD18`. The live-record reset and Session state interfaces are now
closed; see the new loading-state note for retained fields, repeated table reset
calls and the unsigned 32-bit primary-score argument. Next resolve the stage-row
selection, primary-profile selection through the live PlayerRecord and typed
resource factories. Bounded profile/primary-selector evidence is now in
`.analysis/gpt61-game-load-profile/profile.c`. Source/header changes need their
complete captured closure;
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
`build/gpt61-game-creation/`; the latter retains the latest VM baseline.
The latest Draw baseline is now in `build/gpt61-game-load-profile/`. Popup drawing evidence and the Line, Infinite, Particle, phase and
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
