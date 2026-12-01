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

[ItemInf and FrontInf creation](ITEM_FRONT_CREATION_EXACT.md) adds six complete
exact game functions, totaling 401 bytes: the 92-byte Item factory, 78-byte
Front factory, 192-byte Front initializer and three 13-byte frame bridges.
The genuine typed allocators compare all 73/135 bytes but retain unreviewed
origins. Both shared preclear/release paths and the complete Front allocation
EH graph (23-byte cleanup, 29-byte handler, 44-byte metadata) agree.

Item checks allocation before initialization; Front does not. Front waits for
animation readiness, loads slot-5 fronttr.anm, calls its stage-resource loader
and registers disabled priorities 42/58/52. Its resource diagnostic uses the
append-only logger, preserving the separate log error flag.

The captured HudGauge header closure selects 55 old units in 11 providers.
Including the new units, 63/63 affected-only canonical comparisons pass from
13 fresh providers. All old COFF contents agree apart from timestamps/literal
label numbers. Recent nonexact frontier inputs are unchanged. The target and
1,276 unaffected canonical products retain their hashes. No native job remains
live.

Evidence is `.analysis/gpt61-game-load-factories/`: `creation-replay.log`,
`canonical-proof.log`, `products-check.log`, `creation.asm`, the bounded
factory/allocation/Front decompilations and readiness xrefs. Canonical objects
are `build/gpt61-game-load-factories/{Front,Item}.obj`.

Earlier [Progress selection](GAME_LOADING_PROGRESS_EXACT.md),
[live-record reset](GAME_LOADING_STATE_EXACT.md) and
[Game creation/deferred loading](GAME_CREATION_EXACT.md) checkpoints retain
valid evidence. They close the previously identified state, score, profile,
integrity, Game factory and Worker launch dependencies. The 4,119-byte loading
parent itself is still pending.

## Next agent

Continue Game's loading member at `0x004BAD40` (4,119 bytes). It remains an
undefined interface with no exact credit. Current whole-parent evidence is
`.analysis/gpt61-game-creation/loading.c` and `load-return.asm`; preserve signed
zero/-1 results, callback result discard and every failure route to `0x004BBD18`.

The immediate Front dependency is `load_stage_resources` at `0x004B5960`
(370 bytes), retained as `front-reset.c` in the current evidence directory.
It consumes the current 308-byte stage row at `0x005C6110`, the two-by-eight
message-file table, prefetched message bytes and live primary-record profile
selectors. [Native stage-row evidence](STAGE_DEFINITION_NATIVE_LAYOUT.md)
reconciles the full eight-row extent, filename/voice fields, Card/Front script
stride and the unchecked advance/restore paths. The group-marker association
and complete maintained type remain pending; migrate both byte-pointer
consumers to one canonical owner when resolving them. The 55-byte message-path
helper uses an actual shared 260-byte buffer, not an identity path function.
This follow-up analysis changes no native inputs: replay scope is zero.
The separate 64-byte animation-prefetch producer at `0x004B5920`
sets readiness only after successful loading; `prefetch.c` and `ready-xrefs.txt`
retain that protocol. Front's three frame bodies remain declared interfaces.

Primary-profile selector evidence remains in
`.analysis/gpt61-game-load-profile/profile.c`. Other loading factories are
bounded in the new `factories.c` and `allocations.c`; use their constructor
identity and allocation sizes rather than guessing owners from addresses.
Source/header changes need their complete captured closure; replay only
affected sources with low-priority serial jobs.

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
evidence and products above. Preserve `.analysis/gpt61-game-load-profile/`,
`.analysis/gpt61-game-load-state/` and their `build/` products for the latest
Draw and Phase baselines. Earlier creation evidence and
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
