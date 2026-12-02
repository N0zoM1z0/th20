# TH20 reconstruction handoff

The [motion callback frontier](PLAYER_SHOT_MOTION_CALLBACK_FRONTIER.md) now
contains six complete private matches totaling 1,024 bytes and 54 independently
bound relocations. Public source and canonical acceptance are pending. The
independent 165-byte parameter initializer still needs its float-18 anchor.
No public native graph changed this checkpoint; replay scope is zero.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and invoke
Python through `scripts/repo-python`. Use the current session's
`gpt-6.1-sol:` commit prefix and push stable checkpoints. Keep native writes,
MSVC and headless Ghidra serial and at reduced priority. Use only the attested
`scripts/ghidra.py` project for analysis.

## Latest evidence and validation

Current private evidence is `.analysis/gpt61-shot-retirement/`: attested
listings, complete/private proof logs, parameter consumers, storage control
and the captured future header closure. Preserve its `inputs/` and both
Frames-private.obj / Storage-control.obj pairs with their receipts. All jobs
are terminal. Six callbacks agree completely; the extra initializer has a
separate unresolved relocation and receives no exact credit.

Before publication, review Shot +0xB8 storage and split the pending initializer
out of Frames.cpp. The current PlayerStorage.hpp closure is 265 old units in
82 providers; six new roots would use one more provider. Reuse earlier proof
for unchanged inputs and derive nonexact consumers from captured includes.


Evidence is `.analysis/gpt61-shot-strip/`: attested native listings, private
and canonical proof logs, `scoped-replay.log` and `products-check.log`.
Canonical pairs are Strip.obj and Freeze.obj under `build/gpt61-shot-strip/`.
The callback identifies the signed SHT +0x40 cancellation frame, native Motion
bit-5 setter, overlapping movement/cancellation endpoint and rectangle modes.

Replay scope is the three-header closure and two new sources: 522 units in
146 fresh providers, all passing. All 144 old providers retain complete runtime
content. Four affected nonexact contexts were rebuilt unchanged; all seven
known context/state-frame receipts remain valid. The target and 1,164
unaffected canonical/frontier/private files retain their hashes.

The Controller follow-up evidence is `.analysis/gpt61-shot-controller-frame/`;
its canonical pair is `build/gpt61-shot-controller/Update.obj`. No shared header
changed. Complete 853-byte canonical replay and runtime comparison pass, the
target and all 1,440 old canonical object/receipt files retain their hashes,
and all seven known context/state-frame receipts remain valid.

Closed strip object preimages, private product duplicates and isolated include
copies were removed after checking retained hashes. Unique native queries,
proof logs and failed-attempt findings remain. Reuse passing evidence for
unchanged inputs. Documentation and cleanup after validation have replay scope
zero.

## Next useful native work

The [2,949-byte live-shot initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
remains private, with a complete 2,972-byte contribution including its switch
table. Independently identify all four callback tables and the zero Vector3;
zero bytes alone cannot identify the +0x48 table. Migrate its old uint64 setter
hypothesis to the public three-word contract before publication. The accepted
follow/phase/homing/sweep/cancellation callbacks provide independent member
identities.

The [1,652-byte beam-hit callback](PLAYER_SHOT_BEAM_HIT_FRONTIER.md) has a
1,645-byte private candidate. Position-temporary materialization and the
registration-call layout remain open. The public +0x4C size parameter is a
nullable const Vector2 pointer; retain the older private header in isolation.
Neither remaining parent has exact credit.

The six bounded motion callbacks, including `0x00503240`, are now ready for
publication after the parameter-storage review. Resolve the separate initializer
constant through another consumer or data owner; do not solve its compared field.
Other large open owners are listed in the [backlog](RE_OPEN_BOSS_BACKLOG.md). Generate live progress from the canonical
ledgers with `scripts/repo-python scripts/report-reconstruction-status.py --summary`.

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
