# TH20 reconstruction handoff

The [growing-beam callback](PLAYER_SHOT_GROWING_BEAM_RECONSTRUCTION.md)
at `0x00502DB0` now has complete private 447-byte proof, with 28 independent
relocations. C++14 sequencing and braced Vector2 materialization resolve the
C++20 argument-staging gap without changing shared ABIs. The 47-byte scale
setter also agrees. Public publication and canonical acceptance are pending.
At this private-evidence checkpoint, canonical replay scope is zero.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and invoke
Python through `scripts/repo-python`. Use the current session's
`gpt-6.1-sol:` commit prefix and push stable checkpoints. Keep native writes,
MSVC and headless Ghidra serial and at reduced priority. Use only the attested
`scripts/ghidra.py` project for analysis.

## Latest evidence and validation

Current private evidence is `.analysis/gpt61-shot-growing-beam/`: native
listings, actual-interface argument probes and `private-proof.log`. Preserve
`inputs/`, Frame-cpp14.obj, Frame-modern.obj, Argument14.obj and Argument20.obj
with their receipts until publication. The parent uses a C++14 profile and the
setter the existing C++20 profile. Do not migrate the shared Motion getter or
normalization contract: those private controls did not close the mismatch.


Evidence is `.analysis/gpt61-shot-retirement/`: attested listings,
`grouped-complete-proof.log`, `canonical-proof.log`, `scoped-replay.log` and
`products-check.log`. The canonical callback pair is Frames.obj under
`build/gpt61-shot-retirement/`. The existing canonical PlayerStorage provider
retains its complete runtime under the grouped parameter declaration.

Replay scope is PlayerStorage.hpp, its constructor source and one new source:
272 units in 83 fresh providers, all passing. All 82 old providers retain
complete runtime sections and relocation identities. StateFrame is the only
affected nonexact context and is rebuilt unchanged. All seven known context/
state-frame receipts remain valid. The target and 1,298 unaffected canonical/
frontier/private files retain their hashes.

Closed motion object preimages, private product duplicates and isolated include
contexts were removed after checking retained hashes. Canonical providers,
unique native queries, successful proof logs and the failed split/grouped
finding remain. Reuse passing evidence for
unchanged executable inputs. Subsequent documentation and artifact cleanup
have replay scope zero.

## Next useful native work

The [2,949-byte live-shot initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
remains private, with a complete 2,972-byte contribution including its switch
table. Independently identify all four callback tables and the zero Vector3;
zero bytes alone cannot identify the +0x48 table. Migrate its old uint64 setter
hypothesis to the public three-word contract before publication. The accepted
follow/phase/homing/sweep/cancellation and motion callbacks provide independent
member identities.

The [1,652-byte beam-hit callback](PLAYER_SHOT_BEAM_HIT_FRONTIER.md) has a
1,645-byte private candidate. Position-temporary materialization and the
registration-call layout remain open. The public +0x4C size parameter is a
nullable const Vector2 pointer; retain the older private header in isolation.
Neither remaining parent has exact credit.

Publish the growing-beam callback and configure its existing scale setter.
PlayerStorage.hpp currently has 272 old units in 83 providers. The two new
providers would give 274 scoped comparisons in 85 providers, plus the
include-affected nonexact context. Derive the closure from current receipts.
Other large open owners remain in the [backlog](RE_OPEN_BOSS_BACKLOG.md).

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
