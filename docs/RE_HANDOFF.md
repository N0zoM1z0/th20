# TH20 reconstruction handoff

The [growing-beam callback](PLAYER_SHOT_GROWING_BEAM_RECONSTRUCTION.md)
at `0x00502DB0` is accepted: 447 bytes and 28 independently bound relocations.
Its 47-byte Animation X-scale setter is accepted too, adding 494 authored
exact bytes. C++14 argument sequencing and braced Vector2 materialization
close the parent without changing shared Motion/Vector ABIs. All validation
jobs are terminal.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and invoke
Python through `scripts/repo-python`. Use the current session's
`gpt-6.1-sol:` commit prefix and push stable checkpoints. Keep native writes,
MSVC and headless Ghidra serial and at reduced priority. Use only the attested
`scripts/ghidra.py` project for analysis.

## Latest evidence and validation

Evidence is `.analysis/gpt61-shot-growing-beam/`: native listings,
`private-proof.log`, `canonical-proof.log`, `scoped-replay.log` and
`products-check.log`. Canonical pairs are Frame.obj and Animation.obj under
`build/gpt61-shot-growing-beam/`. The callback uses C++14 and the setter uses
C++20; old provider profiles remain unchanged. Minimal actual-interface
argument probes reproduce the C++14/C++20 52/73-byte staging difference.

Replay scope is the PlayerStorage declaration closure and two new providers:
274 units in 85 fresh providers, all passing. All 83 old providers retain
complete runtime sections and relocation identities. StateFrame is the only
affected nonexact context and is rebuilt unchanged. All seven known context/
state-frame receipts remain valid. The target and 1,298 unaffected canonical/
frontier/private files retain their hashes.

Closed parent/profile probe objects, copied headers and old object preimages
were removed after checking retained hashes. Canonical products, unique native
queries, proof logs and the small argument-sequencing probe source remain. Reuse passing evidence for unchanged executable inputs. Documentation
and artifact cleanup after validation have replay scope zero.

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

For another bounded hit callback, inspect `0x005032D0` (380 provisional bytes).
Its RET 16 contract is already corroborated in the initializer/forwarding
investigation; retain the public position-reference, nullable size-pointer
and two-float protocol while reviewing complete control flow. Larger open
owners remain in the [backlog](RE_OPEN_BOSS_BACKLOG.md).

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
