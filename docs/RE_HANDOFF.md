# TH20 reconstruction handoff

The [secondary-hit protocol](PLAYER_SHOT_SECONDARY_HIT_RECONSTRUCTION.md) now
has ten complete private matches totaling 1,809 bytes: five hit callbacks and
five DamageRegion controls. All 536 instruction heads and 106 independently
bound relocations agree under C++20. The existing 51-byte scale-range wrapper
also matches with its actual Animation receiver. Public acceptance is pending.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and invoke
Python through `scripts/repo-python`. Use the current session's
`gpt-6.1-sol:` commit prefix and push stable checkpoints. Keep native writes,
MSVC and headless Ghidra serial and at reduced priority. Use only the attested
`scripts/ghidra.py` project for analysis.

## Latest evidence and validation

Current private evidence is `.analysis/gpt61-shot-secondary-hit/`: native
listings, `private-proof.log`, `complete-proof.log`, `inputs/` and failed
expression controls. Preserve Basic-private.obj, Effects-private.obj,
Explosions-private.obj and Interfaces-private.obj with their receipts under
`build/gpt61-shot-secondary-hit/` until publication.

The native graph is unchanged, so this private-evidence checkpoint has canonical
replay scope zero. The preceding [effect-hit batch](PLAYER_SHOT_EFFECT_HIT_RECONSTRUCTION.md)
remains accepted, with its canonical products and passing evidence retained.
The proposed shared-header and owner changes select 936 old units in 289
captured providers; ten new units in four providers give a publication scope
of 946 units in 293 providers, plus actual affected nonexact contexts.

## Next useful native work

Publish the five hits and five DamageRegion controls together. Correct SHT
+0x68 to its observed radius-growth float while preserving the 0x78 record.
Move the existing primary-scale wrapper to Animation::interpolate_scale_range,
remove the borrowed receiver declaration/body and update its VM caller. Give
this owner correction no new physical credit. Compare the VM's complete
runtime after the independently proven symbol rename.

Preserve the two explosion paths' different Motion-copy owners and retirement
order, both controller lookups and early exits. Direct list arguments close
the growing visual hit's native 0x3C frame in C++20; explicit Vector2 temporary
expressions retain an extra six bytes. All five hit entries retain RET 16.

The [2,949-byte initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md) still
needs independent callback-table and zero-Vector3 identities, and migration
from its old uint64 setter hypothesis to the public three-word contract.
The [1,652-byte beam-hit callback](PLAYER_SHOT_BEAM_HIT_FRONTIER.md) retains a
1,645-byte private candidate with position-temporary and registration-call
differences. Its old private header stays isolated; reuse the canonical
notification hook when migrating it. Neither parent has exact credit. Larger
open owners remain in the [backlog](RE_OPEN_BOSS_BACKLOG.md).

## Protected products

Preserve Japanese TH20 v1.00a Steamless `resources/th20.exe`, 1,858,560 bytes,
SHA-256 `a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Its embedded title/replay label is 1.00c in the same file. Keep `../game_exe/`,
shared tools, this game's Wine prefix and Ghidra project. No playable whole
build has been linked or runtime-validated.

Keep every manifest object/receipt pair, the six nonexact context pairs in
`build/gpt61-yellow-reimu/`, and the current nonexact StateFrame.obj pair in
`build/gpt61-player-shot-fire/`. Retain these unresolved Shot baselines with
their receipts and private source/include contexts:

- `build/gpt61-player-shot-fire/Initialize-private.obj`;
- `build/gpt61-shot-hit/Hit-private.obj`, Interfaces-private.obj and Position-cpp20.obj.

Other open Draw, particle, Bullet argument-staging and SDK copy-chain contexts
remain retained. Closed follow/phase/homing/sweep/cancellation and Controller
private object duplicates are superseded by their canonical providers.
`config/claims.csv` stays header-only.
