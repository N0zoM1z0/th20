# TH20 reconstruction handoff

The [delayed cancellation strip](PLAYER_SHOT_CANCELLATION_STRIP_RECONSTRUCTION.md)
at `0x00502F70` now has a complete private 711-byte match with 36 independent
relocations. Its 39-byte Motion frozen setter also agrees. Public source and
exact acceptance remain pending; continue from `.analysis/gpt61-shot-strip/`.
No public native inputs have changed at this checkpoint, so replay scope is zero.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and invoke
Python through `scripts/repo-python`. Use the current session's
`gpt-6.1-sol:` commit prefix and push stable checkpoints. Keep native writes,
MSVC and headless Ghidra serial and at reduced priority. Use only the attested
`scripts/ghidra.py` project for analysis.

## Latest evidence and validation

Evidence is `.analysis/gpt61-shot-sweep/`: attested native queries, isolated
`inputs/`, `public-before/`, private/canonical proof logs, Timer and particle
role controls, scoped replay logs and `products-check.log`. Canonical pairs
are Frame.obj and Controls.obj under `build/gpt61-shot-sweep/`.

The 33-byte integer conversion at `0x004297A0` is `Timer::add(int)`. The
26-byte forwarding operator at `0x0045C300` shares PlayerFeedback's existing
physical head. The particle group now owns Timer directly; its redundant
aggregate adapter is removed. Direct getter comparison and real transition
expression boundaries reproduce the sweep's load order and NOP placement.
The Timer provider retains its original `/GS-` profile.

Four headers and Timer/Storage/particle sources affected 1,554 old units in
457 providers; five new units use two providers. Fresh scoped replay passes
all 1,559 units in 459 providers. Complete old runtime is conserved under the
reviewed Timer role correction and identical adapter removal. All seven known
context/state-frame providers were rebuilt unchanged and retain valid receipts.
The target and 560 unaffected product files retain their hashes.

The handoff cleanup changes documentation and generated progress only, with
replay scope zero. Closed object preimages and resolved private probes were
removed after checking retained hashes. Source hypotheses, unique native
queries, proof logs and unresolved compiler contexts remain. Reuse passing
evidence for unchanged inputs.

## Next useful native work

The [2,949-byte live-shot initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
remains private, with a complete 2,972-byte contribution including its switch
table. Independently identify all four callback tables and the zero Vector3;
zero bytes alone cannot identify the +0x48 table. Migrate its old uint64 setter
hypothesis to the public three-word contract before publication. The accepted
follow/phase/homing/sweep callbacks provide independent member identities.

The [1,652-byte beam-hit callback](PLAYER_SHOT_BEAM_HIT_FRONTIER.md) has a
1,645-byte private candidate. Position-temporary materialization and the
registration-call layout remain open. The public +0x4C size parameter is a
nullable const Vector2 pointer; retain the older private header in isolation.
The [853-byte controller update](PLAYER_SHOT_CONTROLLER_RECONSTRUCTION.md)
has a 856-byte private baseline with an unresolved jump-layout difference.
None of these three parents has exact credit.

Publish the proved strip callback, frozen setter and signed SHT +0x40 field.
Its captured shared-header closure is 520 old units in 144 providers; inspect
`frontiers.json` and `other-contexts.json` before validation. Other large open owners are listed in the
[backlog](RE_OPEN_BOSS_BACKLOG.md). Generate live progress from the canonical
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
- `build/gpt61-shot-controller/Update-private.obj`;
- `build/gpt61-shot-hit/Hit-private.obj`, Interfaces-private.obj and Position-cpp20.obj.

Other open Draw, particle, Bullet argument-staging and SDK copy-chain contexts
remain retained. Closed follow/phase/homing/sweep private object duplicates
are superseded by their canonical providers. `config/claims.csv` stays
header-only.
