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

[Primary Progress profile selection](PROGRESS_PRIMARY_PROFILE_EXACT.md) adds
one complete 55-byte exact function at `0x0050FC50`, preserving live
character-before-kind selection and the returned profile pointer. Card start,
finish and draw use the real `ProgressSaveManager`; dialogue voice marking
uses its metadata reference. The process slot at `0x005C6108` now has one typed
four-byte zero-filled definition. The existing fallback and metadata leaves
move to this owner without new credit, and the borrowed archive/free-function
interfaces are removed.

The captured scope selects 66 old units in 19 providers; **67/67 affected-only
canonical comparisons pass from 19 fresh providers**. All old runtime sections
and relocation roles remain after the verified additions, fallback transfer and
duplicate metadata removal. Linker directive token multisets and SafeSEH handler
identities agree despite order/index changes. The target and 1,270 unaffected
canonical products retain their hashes. The only affected recent nonexact
frontier, Front dialogue, retains all 622 bytes and 30 roles. No native job is live.

Evidence is `.analysis/gpt61-progress-primary/`: `replay.log`,
`canonical-proof.log`, `products-check.log`, `runtime-differences.json`,
`dialogue-check.log` and attested `native.asm`. The selection object remains
`build/gpt61-game-load-profile/Selection.obj`; the latest dialogue candidate is
`build/gpt61-progress-primary/Dialogue-context.obj`.

Earlier [Front stage-resource loading](FRONT_STAGE_LOADING_EXACT.md) restores
all eight complete stage rows, the 370-byte loader, live Session selectors and
stage-selection methods. Its 2,464-byte table, 156 filename relocations and
static-storage proof remain valid. [Item/Front creation](ITEM_FRONT_CREATION_EXACT.md),
[Progress selection](GAME_LOADING_PROGRESS_EXACT.md),
[live-record reset](GAME_LOADING_STATE_EXACT.md) and
[Game creation/deferred loading](GAME_CREATION_EXACT.md) evidence also remains
valid. The 4,119-byte Game loading parent itself is still pending.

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
resource factories and transitions.

Primary-profile and live Session selectors are now implemented.
Factory/allocator evidence is in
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
`build/gpt61-front-stage-load/`, including the Phase candidate.
Preserve `.analysis/gpt61-progress-primary/`
and `build/gpt61-progress-primary/`, including the latest dialogue candidate and
the before-objects used to check the owner transfers.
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
