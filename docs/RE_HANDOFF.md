# TH20 reconstruction handoff

The current [beam-hit callback investigation](PLAYER_SHOT_BEAM_HIT_FRONTIER.md)
has a complete natural private implementation for `0x00503450` (1,652 native
bytes). Its baseline is 1,645 bytes / 72 relocations. Eight private interface
controls match complete contributions, but this parent remains nonexact.
Public native source and the canonical graph are unchanged in this checkpoint;
replay scope is zero. The previous controller initialization/dispatch batch
remains accepted. All native jobs are terminal. Use `gpt-6.1-sol:` commits
and push stable checkpoints.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and invoke
Python through `scripts/repo-python`. Keep native writes, MSVC and headless
Ghidra serial and at reduced priority. Query only the attested
`scripts/ghidra.py` project.

## Current evidence and next work

Current evidence is `.analysis/gpt61-shot-hit/`: complete `inputs/Hit.cpp` and
Interfaces.cpp; valid Hit-private.obj and Interfaces-private.obj receipts
under `build/gpt61-shot-hit/`; `control-proof.log`, `ordinary-diff.log`, exact
ABI/source hypothesis diffs, and attested interface/geometry/caller queries.
The 416-instruction native export and original decompilation are in
`.analysis/gpt61-shot-controller/hit-callback-503450.*`.

Reconcile the Motion position-copy temporary and EffectInfo registration
protocol before changing shared headers. The baseline passes the returned
Vector3 pointer in EAX; the target takes its stack address. The native also
has a NOP after registration. A const snapshot and class-valued publication
control reproduces the 416 instruction operations in order but has different
stack homes and 1,664 bytes. Keep this as an unverified ABI hypothesis.
C++14/C++20 position probes produce identical 32-byte bodies; the full C++17
candidate fails on the actual Worker's std::jthread. Reuse these controls.

The nullable two-float size pointer is corroborated by both geometry paths
and the independent query caller at `0x004C0480`. The public +0x4C integer
parameter is still provisional. This callback provides another consumer of
zero Vector3 `0x00573278`, passed to animation position interpolation.
The largest next frame callback is table index 4 at `0x00501F50`, provisionally
1,534 bytes. Its attested decompilation is `frame-callback-501f50.txt` in the
current evidence directory. Reconstructing callback members also helps bind
the initializer's tables independently.

The [2,949-byte live-shot initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
and [853-byte controller update](PLAYER_SHOT_CONTROLLER_RECONSTRUCTION.md)
remain private. Their current object/receipt pairs are respectively
`build/gpt61-player-shot-fire/Initialize-private.obj` and
`build/gpt61-shot-controller/Update-private.obj`; preserve their private source
and recorded failed attempts. The initializer still needs independent table
identities and the RET 12 group setter's other callers. The controller's
856-byte baseline still differs in jump layout. Neither receives exact credit.

## Protected products

Preserve Japanese TH20 v1.00a Steamless `resources/th20.exe`, 1,858,560 bytes,
SHA-256 `a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Its embedded title/replay label is 1.00c in the same file. Keep `../game_exe/`,
shared tools, this game's Wine prefix and Ghidra project. No playable whole
build has been linked or runtime-validated.

Keep all manifest object/receipt pairs. The accepted controller pairs are
Initialize.obj and Dispatch.obj under `build/gpt61-shot-controller/`.
Six nonexact context pairs remain under `build/gpt61-yellow-reimu/`; the
current maintained nonexact state-frame pair is
`build/gpt61-player-shot-fire/StateFrame.obj` and its receipt. Claims stays
header-only. Generate progress from the canonical ledgers with
`scripts/repo-python scripts/report-reconstruction-status.py --summary`.
