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

[Front displayed-score advance and publication](FRONT_SCORE_ADVANCE_EXACT.md)
closes the complete 666-byte method at `0x004B4490`: 186 heads and 29 independent
relocation fields. It preserves the initial low-word display casts, later signed
narrowing, genuine 64-bit Session getter ABIs, repeated live observations, step
bounds and the original bit-3 set/check sequence. Four complete counter/flag
helpers retain unknown origins. Five new units contain 813 bytes; only the
666-byte game-specific parent adds authored credit.

The existing result HUD method now belongs to FrontInf and reads its actual
handle arrays, front file and fields. All twelve existing units in four migrated
providers retain their complete code, extents and destinations, including the
full 1,552-byte result body/alignment/table contribution. No duplicate credit
is added for the owner transfer or folded index.

Three declaration headers and four implementation files select 390 old units
in 77 providers. **395/395 affected-only comparisons pass from 78 fresh
providers**. Every old runtime section and role is preserved after the verified
Front method/global/index aliases. Dialogue and Phase retain their previous
complete candidate bytes/roles and remain nonexact; six unchanged recent
candidates reuse their evidence. The complete loading/default-array and Stage
table/static-storage proofs pass again. The native HUD verifier's full body/
table smoke and obsolete-symbol rejection pass. The target, 1,164 unaffected
canonical products and twelve unchanged frontier object/receipt files retain
their hashes. No native job is live.

Evidence is `.analysis/gpt61-front-score/`: attested `advance.asm`,
`interfaces.c`, `continue.c`, `replay.log`, `canonical-proof.log`,
`products-check.log`, `runtime-differences.json`, `frontier-recheck.log`,
`loading-proof.log`, `stage-proof.log` and `hud-verifier.log`. Canonical Advance
and fresh Dialogue/Phase objects are in `build/gpt61-front-score/`. Private
contexts and before-objects remain available. Replay affected source providers
and run `prove_advance.py --canonical` for implementation changes; declaration
changes require the captured closure. The result method retains its complete
1,552-byte unit and native verifier.

Earlier [Game startup](GAME_STAGE_START_EXACT.md), [Game frame entry points](GAME_FRAME_EXACT.md),
[complete Game loading](GAME_LOADING_EXACT.md), [Card creation](CARD_CREATION_EXACT.md),
[primary Progress selection](PROGRESS_PRIMARY_PROFILE_EXACT.md) and
[Front stage loading](FRONT_STAGE_LOADING_EXACT.md) retain their evidence.

## Next agent

Continue Front's main frame member at `0x004B2C90` (provisional 6,073 bytes).
The exact Front creator registers its bridge; the score helper it calls from
the Game frame is now implemented separately. Inspect complete native control
flow, tables and callee ABIs through the attested Ghidra frontend before
implementing the main frame. Its two draw members are `0x004B5790` (52 bytes)
and `0x004B4730` (provisional 4,179 bytes).

Front's result fields are now typed on the real owner. The remaining start/
clear animation views use the `+0x88` pair; review those producers and types
before migrating that separate interface. The pause transition at `0x004E5F30`
(359 bytes) is exported in `.analysis/gpt61-game-frame/frame-interfaces.c`.
Bullet reset at `0x00483AD0` (592 bytes) is in
`.analysis/gpt61-game-start/interfaces.c` and remains pending; its receiver and
void result are declared on BulletController only.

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
`.analysis/gpt61-front-score/` and `build/gpt61-front-score/`, including private
contexts, before-objects, canonical Advance and refreshed Dialogue/Phase
products. Preserve `.analysis/gpt61-game-start/` and `build/gpt61-game-start/`, including the private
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
