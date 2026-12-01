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

[Card creation](CARD_CREATION_EXACT.md) closes the complete 92-byte factory
and 73-byte allocation member. The 121-byte initialization body now belongs
to the actual Card; its two 13-byte C callbacks use the queue's `void*`
signature. Those three existing bodies retain their prior credit.

Native RTTI identifies a class (`.?AVCardInf@@`). With the locked compiler,
`struct Card` emitted only 60 allocation bytes; the corrected class with
public members naturally emits the original 73 bytes, including preclear.
Context/text-payload forward declarations and mangled Card pointer roles
move together. Full owner storage and layout are unchanged.

The expanded captured scope selects 593 old units in 163 providers;
**595/595 affected-only canonical comparisons pass from 164 fresh providers**.
Of the old providers, 155 retain complete COFF contents apart from timestamps
and literal-label numbers. The other eight retain all runtime sections and
roles except the expected one-byte Card type-descriptor class-category change.
All seven affected recent frontier candidates retain their previous complete
bytes and roles; they remain nonexact. Draw inputs are unchanged. The full
Stage table/static-storage proof passes again. The target and 982 unaffected
canonical products retain their hashes. No native job is live.

Evidence is `.analysis/gpt61-card-creation/`: `native.asm`, `replay.log`,
`canonical-proof.log`, `products-check.log`, `runtime-differences.json`,
`stage-proof.log`, `frontier-recheck.log` and both private compiler contexts.
The canonical factory/allocation object and latest VM, Dialogue, Phase, Line,
Infinite, Particle and Progress candidates are in `build/gpt61-card-creation/`.
The original 60-byte allocation probe remains private and receives no credit.

Earlier [primary Progress selection](PROGRESS_PRIMARY_PROFILE_EXACT.md),
[Front stage loading](FRONT_STAGE_LOADING_EXACT.md),
[Item/Front creation](ITEM_FRONT_CREATION_EXACT.md),
[Progress integrity selection](GAME_LOADING_PROGRESS_EXACT.md),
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

The complete direct-call inventory is
`.analysis/gpt61-card-creation/game-loading-call-state.json`: 219 calls to 101
heads, with 21 heads still lacking maintained source after Card creation.
Use the complete parent and this inventory to construct a natural whole-body candidate and reconcile the
remaining call signatures against actual owner evidence.

Front's stage loader and complete stage storage are now maintained. Changes to
`StageDefinition.cpp` require both its canonical code replay and the full
2,464-byte table/156-relocation/static-storage proof in `prove_stage_load.py`.
Preserve every original pointer reload in the two migrated indexed readers.
Remaining loading dependencies include the 55-byte shared message-path builder,
resource factories and transitions. The message buffer at `0x005C4C20` has only
three direct references, all inside that helper; its independent relocation
anchor remains open.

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
receipt named in `config/match-units.toml`. Preserve
`.analysis/gpt61-card-creation/` and `build/gpt61-card-creation/`, including both
compiler contexts, before-objects and the seven latest frontier candidates.
The Draw baseline remains `build/gpt61-game-load-profile/Draw-context.obj`.

Keep `.analysis/gpt61-front-stage-load/` and `build/gpt61-front-stage-load/`
for complete Stage data/static-storage proofs; `.analysis/gpt61-progress-primary/`
and `build/gpt61-progress-primary/` for the Progress owner transfers;
`.analysis/gpt61-game-load-profile/`, `.analysis/gpt61-game-load-state/` and their
`build/` products for completed profile/state evidence; and
`.analysis/gpt61-game-creation/`, `build/gpt61-game-creation/` for Game loading
and creation evidence. Keep `.analysis/gpt61-popup-draw/`,
`build/gpt61-popup-draw/`, `.analysis/gpt61-popup-runtime/` and
`.analysis/gpt61-game-final-retirement/` for popup/native lifetime proofs.
Completed evidence locations belong in their focused notes and the evidence
index, rather than a second cumulative checkpoint inventory here.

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
