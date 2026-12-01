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

[Front stage-resource loading](FRONT_STAGE_LOADING_EXACT.md) adds seven complete
exact functions, totaling 642 bytes: the 370-byte loader, two 34-byte live-record
selectors and four stage-selection methods. `StageDefinition.cpp` also restores
all eight complete rows: 2,464 bytes and 156 non-null filename relocations.
Marker words remain separate named fields rather than an assumed script-group
association. Current-row and prefetched-message pointers use their actual
four-byte zero-filled storage. No dynamic initializer is introduced.

Card start and Front dialogue now share one typed current-row owner. The loader
preserves prefetched-first transfer, live selector ordering, both file failures,
append-only diagnostics, Timer/score updates and the two -1 sentinels. Its path
builder remains a declared shared-buffer interface. Primary record lookup uses
`contexts[0].player_record()` and the observed constant-index calculation.

The captured closure selects 414 old units in 68 providers. With the new units,
421/421 affected-only canonical comparisons pass from 71 fresh providers.
Sixty-six old COFF files retain complete contents apart from timestamps/literal
labels. Card retains every section and relocation role after renaming its
stage pointer. A single old-header HudGauge compile confirms unchanged runtime
sections and roles; section order and compiler bookkeeping differ. The fresh
Front dialogue/Phase candidates retain all 622/580 bytes and 30/37 roles; both
remain nonexact. Other recent frontier inputs are unchanged. The target and
1,166 unaffected canonical products retain their hashes. No native job is live.

Evidence is `.analysis/gpt61-front-stage-load/`: `stage-replay.log`,
`canonical-proof.log`, `products-check.log`, `frontier-recheck.log`,
`hud-before-build.log`, attested `native.c`/`native.asm` and captured selections.
Canonical Stage, Primary and Front objects, plus the latest dialogue and Phase
candidates, are in `build/gpt61-front-stage-load/`. Keep the private before-context
inputs while reviewing this checkpoint's COFF bookkeeping result.

Earlier [Item/Front creation](ITEM_FRONT_CREATION_EXACT.md),
[Progress selection](GAME_LOADING_PROGRESS_EXACT.md),
[live-record reset](GAME_LOADING_STATE_EXACT.md) and
[Game creation/deferred loading](GAME_CREATION_EXACT.md) evidence remains valid.
The 4,119-byte Game loading parent itself is still pending.

## Next agent

Continue Game's loading member at `0x004BAD40` (4,119 bytes). It remains an
undefined interface with no exact credit. Whole-parent evidence is
`.analysis/gpt61-game-creation/loading.c` and `load-return.asm`; preserve signed
zero/-1 results, callback result discard and every failure route to `0x004BBD18`.
Its final virtual +4 call is the already-proven `TaskInfo::enable` at `0x00421680`
on both success and failure, not destruction or cleanup.

Front's stage loader and complete stage storage are now maintained. Changes to
`StageDefinition.cpp` require both its canonical code replay and the full
2,464-byte table/156-relocation/static-storage proof in `prove_stage_load.py`.
Preserve every original pointer reload in the two migrated indexed readers.
Remaining loading dependencies include the 55-byte shared message-path builder,
primary Progress profile selection, remaining resource factories and transitions.

Primary-profile selector evidence is
`.analysis/gpt61-game-load-profile/profile.c`. Its live Session selectors are now
implemented. Factory/allocator evidence is in
`.analysis/gpt61-game-load-factories/{factories,allocations}.c`; use constructor
identity and allocation sizes rather than guessing owners. The 64-byte animation
prefetch producer at `0x004B5920` still has no maintained body. Front's three
frame methods remain declared interfaces. Stage-native observations and message
builder behavior are in [the layout note](STAGE_DEFINITION_NATIVE_LAYOUT.md).

Source/header changes need their complete captured closure. Replay only affected
sources with low-priority serialized jobs, and recheck known nonexact consumers
when their captured inputs change.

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
evidence and products above. Preserve `.analysis/gpt61-front-stage-load/` and
`build/gpt61-front-stage-load/`, including the latest dialogue/Phase candidates.
Preserve `.analysis/gpt61-game-load-profile/`,
`.analysis/gpt61-game-load-state/` and their `build/` products for Draw and earlier
completed state/profile evidence. Earlier creation evidence and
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
