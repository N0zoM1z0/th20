# TH20 reconstruction handoff

The [Shot controller initialization and weapon dispatch batch](PLAYER_SHOT_CONTROLLER_RECONSTRUCTION.md)
is accepted. Eight authored heads add 785 exact bytes, including the complete
333-byte pool initialization and 198-byte virtual dispatch. The pool end
accessor matches with origin under review. All 301 affected configured units
pass in 89 fresh providers; complete old/new runtime content is conserved.
All native jobs are terminal.
Use `gpt-6.1-sol:` commits and push stable checkpoints.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and invoke
Python through `scripts/repo-python`. Keep native writes, MSVC and headless
Ghidra serial and at reduced priority. Query only the attested
`scripts/ghidra.py` project.

## Current evidence and next work

Evidence is `.analysis/gpt61-shot-controller/`: attested initialization and
dispatch interfaces, private `inputs/`, `public-before/`,
`header-hypothesis.diff`, private/canonical proofs, `new-replay.log`,
`affected-replay.log` and `products-check.log`. Canonical pairs are
Initialize.obj and Dispatch.obj under `build/gpt61-shot-controller/`.
Shared aliases keep their established physical owners.

Replay was limited to the three declaration headers' captured include
closure: 292 old units / 87 providers plus nine new units / two providers.
Only the maintained Player state-frame frontier required rebuilding; it
retains its complete runtime. The six animation/laser context frontiers have
unchanged closures and valid receipts. Reuse this passing evidence for
unchanged inputs. The [Shot frame and corner predicate](PLAYER_SHOT_FRAME_RECONSTRUCTION.md)
remain accepted.
Closed product preimages were removed after retained hash checks; the source
hypotheses remain.

Next reconstruct the 1,652-byte hit callback at `0x00503450`, index 2 in the
reviewed hit table. Its attested decompilation is `hit-callback-503450.txt`
in this batch's evidence directory. The bounded native export is
`hit-callback-503450.asm`, containing 416 instructions and RET 16. Check full
control flow, helper identities and the
actual second argument: it is tested for null and dereferenced as two floats,
so the earlier integer label from the opaque bridge needs a nullable Vector2
pointer review. The observed stack consumption remains 16 bytes. This body
also passes the initializer's zero Vector3 at `0x00573278` to an animation
movement operation, providing another consumer to investigate.

The [2,949-byte live-shot initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
remains private. Its complete 2,972-byte contribution agrees outside 126
relocation fields. Independently identify the callback arrays and zero-vector
role, and review other callers of the RET 12 group setter before publishing
that signature. Its private receipt remains valid: it has no dependency on
this batch's changed public headers. Preserve its source and object/receipt.

The adjacent 853-byte controller update remains private. The restored natural
candidate `inputs/Update.cpp` and fresh Update-private.obj/receipt are 856
bytes with 39 relocations. Its unresolved difference is jump layout around
`0x00505B6C`, including an unreachable target short jump that Ghidra's inferred
body omits. A negative-guard source is preserved separately; its 854-byte
layout is also nonexact. Reuse the recorded failed source/profile controls
before further compiler-context experiments.

## Protected products

Preserve Japanese TH20 v1.00a Steamless `resources/th20.exe`, 1,858,560 bytes,
SHA-256 `a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Its embedded title/replay label is 1.00c in the same file. Keep `../game_exe/`,
shared tools, this game's Wine prefix and Ghidra project. No playable whole
build has been linked or runtime-validated.

Keep all manifest object/receipt pairs. Six context pairs remain under
`build/gpt61-yellow-reimu/`; the current maintained nonexact state-frame pair
is `build/gpt61-player-shot-fire/StateFrame.obj` and its receipt. The target
and 1,250 unaffected canonical/frontier files retain their hashes. Claims
stays header-only. Generate progress from the canonical ledgers with
`scripts/repo-python scripts/report-reconstruction-status.py --summary`.
