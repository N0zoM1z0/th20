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

[Popup initialization and drawing](ITEM_REWARD_POPUP_DRAW_EXACT.md) completes
the registered path alongside the preceding allocation/update and lifetime
checkpoints. Ten authored functions add 2,141 exact bytes: initialization,
draw, callback and seven rendering helpers. Both nodes register disabled and
are activated by owner enable. Digits use the existing 97-byte quad renderer;
Ascii state uses the actual owner, shared with Card Draw. Context publication
uses its existing 22-byte setter fold. Its former 13-byte handoff label was
wrong; no canonical extent or credit changed.

The captured header closure selects 1,039 old units in 321 sources; ten new
units give 1,049/1,049 fresh canonical comparisons in 322 providers. Of the old
providers, 264 retain complete COFF contents except timestamps. All 54 changed
consumer EH graphs, full Game/Graphics/Popup support paths, three migrated Ascii
setters and Card Draw pass complete independent comparison. The Card verifier
passes actual manifest outputs and rejects foreign-owner/byte-change controls.
Nine nonexact frontiers retain their complete bytes and relocation roles,
including the general draw's full 6,300-byte code/table contribution. Text
render/submit reused already rebuilt objects; seven other probes were compiled
separately. The target and 646 unaffected products retain their hashes.

Evidence is in `.analysis/gpt61-popup-draw/`: `draw-replay.log`,
`draw-canonical-proof.log`, `consumer-proof.log`, `game-proof.log`,
`graphics-proof.log`, `lifetime-proof.log`, `card-verifier-controls.log`,
`frontier-recheck.log`, `products-check.log` and the captured selections/hashes.
No heavy job remains live. Derive overall progress from the ledgers.

## Next work

1. Continue Game creation at `0x004BEC70` and its remaining owner dependencies,
   or another bounded parent from [the backlog](RE_OPEN_BOSS_BACKLOG.md).
   Popup's allocation, initialization, update, drawing and release now have
   coherent typed sources and full comparisons. Extra bonus-record producers
   and whole executable linkage remain separate work.
2. Parked compiler questions: Line/Infinite rectangle angle lowering and the
   shared 42-byte list reset; Animation Draw, Particle update, VM update and
   WeaponStone phase/progress. Two ambiguous runtime-record pointer hypotheses
   remain private under `.analysis/gpt61-runtime-preclear/`; neither establishes
   field identity. Other stale providers are listed in
   `.analysis/gpt61-laser-controller/remaining-stale-sources.txt`; inspect their
   actual inputs individually.

## Protected products

Preserve the target, supplied `../game_exe/`, pinned `.tools/`, this game's Wine
prefix, `ghidra-project/`, Factory runtime/cache and every canonical object and
receipt named in `config/match-units.toml`. Current popup drawing evidence is under `.analysis/gpt61-popup-draw/`;
keep `.analysis/gpt61-popup-runtime/` allocation/update evidence; retain the existing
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
