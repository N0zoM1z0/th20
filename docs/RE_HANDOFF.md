# TH20 reconstruction handoff

The [beam-hit protocol](PLAYER_SHOT_BEAM_HIT_FRONTIER.md) now has a complete
private 1,652-byte match, all 416 reviewed instruction heads and 72 independently
bound relocations. Four controls add 168 bytes. Motion's existing 38-byte copy
head matches a position-value conversion; scalar EffectInfo publication is
preserved. Canonical publication and acceptance are pending.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and invoke
Python through `scripts/repo-python`. Use the current session's
`gpt-6.1-sol:` prefix and push stable checkpoints. Keep native writes, compiler
and Ghidra jobs serial and at reduced priority. Use only attested
`scripts/ghidra.py` analysis.

## Latest evidence and validation

Private evidence is `.analysis/gpt61-beam-hit-list/`: `phase-proof.log`,
`consumer-proof.log`, independent origin export/log, `phase-inputs/` and failed
controls. Active pairs are PhaseHit.obj, PhaseInterfaces.obj, TypedMotion.obj,
PhaseEnemy.obj and movement/probe objects under `build/gpt61-beam-hit-list/`.
The old 1,645-byte baseline and isolated inputs remain untouched.

The full Enemy caller provider retains complete runtime, including EH code and
metadata. The movement consumer retains all 143 runtime sections after only the
Motion symbol and private source-copy anonymous namespace hash substitutions.
Publication must verify the real source path without that namespace substitution.
The native graph is unchanged; this private-evidence checkpoint has canonical
replay scope zero. Previous canonical products and passing evidence remain valid.

## Next useful native work

Publish the beam hit and four controls. Change the existing Motion getter to
its value-conversion owner, update the movement consumer with explicit member
invocation, preserve the scalar publication API and signed SHT +0x2E. Keep effect
creation/publication together and clear position.z before motion.z. The generic
circle wrapper remains origin-pending; do not assign it authored credit.

Six shared headers select 1,535 old units in 509 captured providers; five new
entries in two providers give a replay scope of 1,540 units in 511 providers,
plus actual affected nonexact contexts and the changed movement consumer. Check
the complete old runtime under the single Motion owner rename and preserve all
unresolved private baselines until canonical acceptance.

The beam origin binding comes from the initializer's independent anchor-six
path at `0x005050AC`. That evidence cannot be reused to accept the initializer's
own field. The [2,949-byte initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
still needs independent callback-table/own-origin identities and migration from
its old uint64 setter hypothesis to the public three-word contract.

The [hit-member data neighborhood](PLAYER_SHOT_SECONDARY_HIT_RECONSTRUCTION.md)
also identifies `0x00504180` and `0x00504160`, provisionally 46 and 21 bytes,
for the next bounded callback review. Larger open owners remain in the
[backlog](RE_OPEN_BOSS_BACKLOG.md).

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
