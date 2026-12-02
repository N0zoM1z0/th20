# TH20 reconstruction handoff

The [PlayerShot beam frame](PLAYER_SHOT_FOLLOW_BEAM_RECONSTRUCTION.md) is
accepted. Fifteen authored roots add 2,362 exact bytes, including the complete
1,534-byte frame and 255-byte sound cancellation. The generic 26-byte Motion
utility matches with origin under review. All 1,135 affected configured units
pass in 335 fresh providers, with complete runtime content conserved in all
332 old providers and all seven nonexact frontiers. Use `gpt-6.1-sol:` commits
and push stable checkpoints. All native jobs are terminal.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and invoke
Python through `scripts/repo-python`. Keep native writes, MSVC and headless
Ghidra serial and at reduced priority. Query only the attested
`scripts/ghidra.py` project.

## Current evidence and next work

Current evidence is `.analysis/gpt61-shot-frame/`: attested native/interface
queries, `inputs/`, `public-before/`, independent float-consumer and group
setter evidence, `control-flow.txt`, private/canonical proofs,
`affected-replay.log`, `new-replay.log` and `products-check.log`. Canonical
pairs are Frame.obj, Interfaces.obj and Sound.obj under
`build/gpt61-shot-frame/`. Five array aliases retain their physical owners.
The frame has 433 raw instructions, including ten jumps omitted by Ghidra's
listing, and resolves uniquely from its complete source and independent roles.

Validation covered the eight changed headers' captured include closure:
1,119 old units / 332 providers, plus sixteen new units / three providers.
All seven known nonexact context/state-frame pairs were rebuilt unchanged.
The target and 760 unaffected canonical/frontier/private files retain their
hashes. Reuse this evidence for unchanged inputs. Closed duplicate preimages
were removed after checking 1,453 retained product hashes; the source
hypotheses and useful native evidence remain.

Next reconstruct frame-table index 5 at `0x00502550`, provisionally 1,230
bytes. Its attested decompilation and bounded native export are
`frame-callback-502550.txt` and `frame-callback-502550.asm` in this batch.
`sibling-interfaces.txt` confirms that its remaining selector at `0x004FF6D0`
returns WeaponStoneInfo's phase word at +0x54.
It shares the accepted anchor/Angle/beam-growth/sound protocol, but copies
Motion position after adding the SHT offset, uses a 0.1 smoothing factor and
has different retirement predicates. Review complete control flow before
reusing the first frame source. Matching callback members also helps bind
arrays for the 2,949-byte live-shot initializer independently.

The [beam-hit callback](PLAYER_SHOT_BEAM_HIT_FRONTIER.md) remains private:
1,645 source bytes versus 1,652 native bytes. Its position temporary and
registration-call layout remain open. The 27-byte handle getter and 26-byte
DamageRegion length setter now have public canonical owners in this batch;
its public +0x4C size parameter is now a nullable const Vector2 pointer.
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
current private baselines under `build/gpt61-shot-hit/` and
`build/gpt61-shot-frame/`. Claims stays header-only. Generate progress from
canonical ledgers with
`scripts/repo-python scripts/report-reconstruction-status.py --summary`.
