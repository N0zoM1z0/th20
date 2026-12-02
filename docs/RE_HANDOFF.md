# TH20 reconstruction handoff

The [effect-hit protocol](PLAYER_SHOT_EFFECT_HIT_RECONSTRUCTION.md) is exact:
six roots add 693 bytes, including the 380-byte hit callback, 216-byte damage
completion and four Animation controls. All 208 native instruction heads and
43 independently bound relocations agree. Shot +0x114 now has the native signed
byte type; the empty notification hook reuses an existing physical head without
duplicate credit.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and invoke
Python through `scripts/repo-python`. Use the current session's
`gpt-6.1-sol:` commit prefix and push stable checkpoints. Keep native writes,
MSVC and headless Ghidra serial and at reduced priority. Use only the attested
`scripts/ghidra.py` project for analysis.

## Latest evidence and validation

Evidence is `.analysis/gpt61-shot-basic-hit/`: attested native listings,
`private-proof.log`, `complete-proof.log`, `canonical-proof.log`,
`scoped-replay.log` and `products-check.log`. Canonical pairs are Hit.obj,
Finish.obj and Controls.obj under `build/gpt61-shot-basic-hit/`, using C++20.
Existing provider profiles are unchanged.

Changed inputs are Animation.hpp, PlayerStorage.hpp and three new sources.
Their captured include closure selects 883 old units in 280 providers; six
new roots in three providers give 889 scoped comparisons in 283 fresh providers,
all passing. Complete runtime sections and relocation identities are conserved
for all 280 old providers and six affected nonexact contexts. All seven known
context/state-frame receipts remain valid. The target and 898 unaffected
canonical/frontier/private files preserve their hashes. Tracking validation
passes; progress is generated from the canonical ledgers.

Closed object preimages, copied inputs and superseded private pairs were removed
after acceptance. All 1,477 retained product files keep their hashes. Unique
native evidence and failed expression controls remain. Documentation and cleanup
have replay scope zero after this validated native checkpoint; reuse passing
evidence for unchanged executable inputs.

## Next useful native work

Review the adjacent hit callback at `0x00503AD0`, provisionally 158 bytes,
against its complete control flow and the recovered four-word hit contract.
The shared completion and color controls now provide canonical member identities.

The [2,949-byte live-shot initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
remains private, with a complete 2,972-byte contribution including its switch
table. Independently identify all four callback tables and the zero Vector3;
zero bytes alone cannot identify the +0x48 table. Migrate its old uint64 setter
hypothesis to the public three-word contract before publication.

The [1,652-byte beam-hit callback](PLAYER_SHOT_BEAM_HIT_FRONTIER.md) has a
1,645-byte private candidate. Position-temporary materialization and the
registration-call layout remain open. The public +0x4C size parameter is a
nullable const Vector2 pointer; retain the older private header in isolation.
Reuse the notification body in PlayerShotHitControls.cpp when migrating this
candidate. Neither remaining parent has exact credit. Larger open owners remain
in the [backlog](RE_OPEN_BOSS_BACKLOG.md).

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
