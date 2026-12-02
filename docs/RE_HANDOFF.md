# TH20 reconstruction handoff

The [PlayerShot phase beam](PLAYER_SHOT_PHASE_BEAM_RECONSTRUCTION.md) is
accepted. The complete 1,230-byte frame and 17-byte phase getter add 1,247
authored exact bytes. All 316 affected configured units pass in 93 fresh
providers. Complete runtime is conserved under one reviewed constructor
relocation role correction; all seven known nonexact frontier receipts remain
valid. Use `gpt-6.1-sol:` commits and push stable checkpoints. All native jobs
are terminal.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and invoke
Python through `scripts/repo-python`. Keep native writes, MSVC and headless
Ghidra serial and at reduced priority. Query only the attested
`scripts/ghidra.py` project.

## Current evidence and next work

Current evidence is `.analysis/gpt61-shot-phase/`: isolated `inputs/`,
`public-before/`, private/canonical proofs, `target-type-proof.log`, attested
neighbor queries, `affected-replay.log`, `new-replay.log` and
`products-check.log`. Canonical pairs are Frame.obj and Phase.obj under
`build/gpt61-shot-phase/`. Original frame/getter queries remain under
`.analysis/gpt61-shot-frame/`. The frame has 353 raw instructions, including
five jumps omitted by Ghidra's listing, and all 64 relocations agree.

Validation covered the two changed headers' captured include closure:
314 old units / 91 providers, plus two new units / two providers. Only Player
state-frame required a frontier rebuild; its complete runtime is unchanged.
The target and 1,268 unaffected canonical/frontier/private files retain their
hashes. Reuse this evidence for unchanged inputs. Closed duplicate product
preimages were removed after checking 1,463 retained hashes; source hypotheses
and useful native evidence remain.

Shot +0xA0 is now an EnemyHandle, corroborated by both neighboring frame
callbacks. The complete Storage provider changes only Shot constructor
relocation +0x9E from AnimationHandle to EnemyHandle; both constructors share
physical head `0x00425CC0`. The animation-handle call at +0x22 is unchanged.
The historical header and private control are retained.

Next reconstruct the 887-byte homing callback at `0x00501820`, then the
844-byte target-selection callback at `0x00501BE0`. Their attested
decompilations are `neighbor-frames.txt` in this batch. Review native control
flow and the EnemyController acquisition protocol, Motion speed getter and
Angle steering. The second callback also needs its real four-bit Shot flag
field and intrusive-list EH graph. Matching these complete callbacks supplies
independent table identities for the 2,949-byte live-shot initializer.

The [beam-hit callback](PLAYER_SHOT_BEAM_HIT_FRONTIER.md) remains private:
1,645 source bytes versus 1,652 native bytes. Its position temporary and
registration-call layout remain open. The 27-byte handle getter and 26-byte
DamageRegion length setter have public canonical owners;
its public +0x4C size parameter is a nullable const Vector2 pointer.
Its older private header hypothesis remains isolated and receives no credit.

The [2,949-byte live-shot initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
and [853-byte controller update](PLAYER_SHOT_CONTROLLER_RECONSTRUCTION.md)
remain private. Preserve their current source and object/receipt pairs:
`build/gpt61-player-shot-fire/Initialize-private.obj` and
`build/gpt61-shot-controller/Update-private.obj`. The initializer still needs
independent table identities and migration from its private uint64 setter
hypothesis to the public three-word contract. The controller's 856-byte
baseline still differs in jump layout. Neither receives exact credit.

## Protected products

Preserve Japanese TH20 v1.00a Steamless `resources/th20.exe`, 1,858,560 bytes,
SHA-256 `a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Its embedded title/replay label is 1.00c in the same file. Keep `../game_exe/`,
shared tools, this game's Wine prefix and Ghidra project. No playable whole
build has been linked or runtime-validated.

Keep all manifest object/receipt pairs. Six nonexact context pairs remain
under `build/gpt61-yellow-reimu/`; the current maintained nonexact state-frame
pair is `build/gpt61-player-shot-fire/StateFrame.obj` and its receipt. Keep
current private baselines under `build/gpt61-shot-hit/`,
`build/gpt61-shot-frame/` and `build/gpt61-shot-phase/`. Claims stays header-only.
Generate progress from canonical ledgers with
`scripts/repo-python scripts/report-reconstruction-status.py --summary`.
