# TH20 reconstruction handoff

The [PlayerShot homing protocol](PLAYER_SHOT_HOMING_RECONSTRUCTION.md) is
accepted. The complete 887-byte callback, 386-byte nearest-target search and
two target filters add 1,395 authored exact bytes. The 17-byte Motion getter
matches with origin under review. All 516 affected units pass in 143 fresh
providers. Complete runtime is conserved under ten reviewed Enemy ID relocation
roles and the getter return identity. Use `gpt-6.1-sol:` commits and push stable
checkpoints. All native jobs are terminal.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and invoke
Python through `scripts/repo-python`. Keep native writes, MSVC and headless
Ghidra serial and at reduced priority. Query only the attested
`scripts/ghidra.py` project.

## Current evidence and next work

Current evidence is `.analysis/gpt61-shot-homing/`: attested native/interface
queries, isolated `inputs/`, `before-enemy-types/`, `public-before/`,
private/canonical proofs, `type-controls.log`, `type-role-changes.json`,
`affected-replay.log`, `new-replay.log` and `products-check.log`. Canonical
pairs are Homing.obj, Nearest.obj and Controls.obj under
`build/gpt61-shot-homing/`. The callback has 236 raw instructions, including
four jumps omitted by Ghidra, and all 50 relocations agree. Its Timer predicate
is less-than-60; after that threshold the valid-target speed path has no cap.

EnemyState's own/parent IDs, EnemySpawn +0x50 and the Enemy getter now use
EnemyHandle consistently. Eight full private provider controls and canonical
replay preserve all code bytes under ten constructor/assignment/read/return
role corrections. The separate state ID at +0x188 stays Identifier32.

Validation covered six changed headers and the getter definition: 511 old
units / 140 providers, plus five new units / three providers. Infinite/Line/VM
context and Player state-frame were rebuilt unchanged. All seven known
context/state-frame receipts remain valid. The target and 1,186 unaffected
canonical/frontier/private files retain their hashes. Reuse passing evidence
for unchanged inputs. Closed object preimages and completed type controls were
removed after checking 1,481 retained hashes; source hypotheses remain.

Next resolve the adjacent 844-byte callback at `0x00501BE0`. Its complete
private candidate is 846 bytes. Native exports, isolated source and the
Selection diff are in this batch. Review the ordered Y/X float comparisons,
call-site NOPs and the second-Timer forwarding bridge at `0x00505FA0`.
The proposed integer Timer forwarding method yields 37 bytes against the
native 29; a void-return form does not fix it. Keep the unverified Timer and
flag interfaces private until their complete source/ABI is established.
Preserve Selection-private.obj and Interfaces-private.obj with their receipts.
The 711-byte frame at `0x00502F70` is another bounded callback-table target
if this ABI question needs further independent evidence.

The [beam-hit callback](PLAYER_SHOT_BEAM_HIT_FRONTIER.md) remains private:
1,645 source bytes versus 1,652 native bytes. Its position temporary and
registration-call layout remain open. The handle getter and DamageRegion
length setter have public canonical owners; the public +0x4C size parameter
is a nullable const Vector2 pointer. Its older private header stays isolated.

The [2,949-byte live-shot initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
and [853-byte controller update](PLAYER_SHOT_CONTROLLER_RECONSTRUCTION.md)
remain private. Preserve `build/gpt61-player-shot-fire/Initialize-private.obj`
and `build/gpt61-shot-controller/Update-private.obj` with their receipts. The
initializer needs independent callback-table identities and migration from
its private uint64 setter hypothesis to the public three-word contract.
The controller's 856-byte baseline differs in jump layout. Neither has exact
credit. The accepted follow/phase/homing callbacks supply more independent
member identities for the initializer's tables.

## Protected products

Preserve Japanese TH20 v1.00a Steamless `resources/th20.exe`, 1,858,560 bytes,
SHA-256 `a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Its embedded title/replay label is 1.00c in the same file. Keep `../game_exe/`,
shared tools, this game's Wine prefix and Ghidra project. No playable whole
build has been linked or runtime-validated.

Keep all manifest object/receipt pairs. Six nonexact context pairs remain
under `build/gpt61-yellow-reimu/`; the current nonexact state-frame pair is
`build/gpt61-player-shot-fire/StateFrame.obj` and its receipt. Keep current
private baselines under `build/gpt61-shot-hit/`, `build/gpt61-shot-frame/`,
`build/gpt61-shot-phase/` and `build/gpt61-shot-homing/`. Claims stays
header-only. Generate progress from canonical ledgers with
`scripts/repo-python scripts/report-reconstruction-status.py --summary`.
