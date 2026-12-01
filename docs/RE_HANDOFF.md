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

## Current work and verification

[Popup allocation and update](ITEM_REWARD_POPUP_RUNTIME_EXACT.md) is the current
bounded owner. Natural C++ matches the complete 73-byte allocation, 413-byte
update, 13-byte callback, 54-byte Context selection and 92-byte creator.
Original SmallScoreInf RTTI and allocator evidence require a public `class`
declaration; queue `+0x10` is an AnimationFile pointer. The two update loops
share the first array, traversing thirteen number records and five bonus-text
records. The allocator remains origin-review; the other four entries add
572 authored exact bytes.

The changed Context/queue headers and lifetime source select 543 old units
in 154 providers. Five new units select 548 comparisons in 155 providers.
All 548 fresh canonical comparisons pass. Of the old providers, 150 retain
complete COFF contents except timestamps; only Popup, Context, queue lookup
and Item reward helpers change. The two changed popup EH graphs, full lifetime
vtable/support graph, shared allocation helpers and actual 17-byte Context
getter also pass independent complete comparison. Six separately rebuilt
nonexact candidates retain all their bytes and relocation records. The target
and 978 unaffected canonical products retain their hashes.

Private proof and selections are in `.analysis/gpt61-popup-runtime/`:
`runtime-replay.log`, `runtime-canonical-proof.log`, `lifetime-proof.log`,
`consumer-proof.log`, `frontier-recheck.log`, `products-check.log`,
`affected-before.json` and `affected-sources.txt`. No heavy job remains live.

The preceding [Context/popup lifetime](CONTEXT_PLAYER_POPUP_LIFETIME_EXACT.md)
and [Stone controller lifetime](STONE_ENEMY_CONTROLLER_LIFETIME_EXACT.md)
remain independently proved. Other completed owner checkpoints are linked
through the evidence index; derive current progress from the ledgers.

## Next work

1. Complete popup initialization at `0x00510640` (200 bytes) and draw at
   `0x00510110` (1,326 bytes), then its draw callback. Existing attested listings
   and callee decompilation are in `.analysis/gpt61-popup-runtime/`. The runtime
   note records the actual priorities, sprite binder, distance alpha and
   variadic text arguments. Native `0x00510930` allocates StageClearInf, not
   this owner. Keep the creator's initialization callee distinct from exact
   acceptance of its own body.
2. Add the missing methods to actual Animation, AnimationFile and AsciiInf.
   For Ascii state, migrate the one Card Draw consumer and its three setters
   from NativeCardAsciiDrawView to the real owner rather than adding another
   borrowed view. Bind Context publication through its real `+0x1C` setter;
   the physical 13-byte store already has a canonical owner. Capture the union
   of affected include closures before editing, and replay only those sources.
3. Parked compiler questions remain in [the backlog](RE_OPEN_BOSS_BACKLOG.md):
   Line/Infinite rectangle angle lowering and the shared 42-byte list reset;
   Animation Draw (5,977 versus 5,993), Particle update (2,888 versus 2,884),
   VM update (39,764 versus 39,470), and WeaponStone phase/progress. The two
   ambiguous runtime-record pointer hypotheses remain private under
   `.analysis/gpt61-runtime-preclear/`; neither is established field evidence.
   Remaining stale providers outside this work are listed in
   `.analysis/gpt61-laser-controller/remaining-stale-sources.txt`; review their
   actual inputs individually.

## Protected products

Preserve the target, supplied `../game_exe/`, pinned `.tools/`, this game's Wine
prefix, `ghidra-project/`, Factory runtime/cache and every canonical object and
receipt named in `config/match-units.toml`. Current popup evidence and compiler
controls are under `.analysis/gpt61-popup-runtime/`; retain the existing
`.analysis/gpt61-game-final-retirement/` lifetime proofs and baseline frontier
objects under `build/gpt61-game-final-retirement/`.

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
