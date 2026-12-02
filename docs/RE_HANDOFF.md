# TH20 reconstruction handoff

Both Yellow second-variant PlayerOption motion protocols are now accepted.
The latest Reimu2 batch adds a complete 652-byte callback and three 26-byte
initializers, totaling 730 authored bytes. All 224 affected units pass in
70 fresh providers; all 68 old runtime contributions are unchanged. Six
unaffected nonexact frontiers reuse valid receipts and their completed
native evidence. All native jobs are terminal. Use `gpt-6.1-sol:` commits.

Read [AGENTS.md](../AGENTS.md), inspect the entire live Git status and use
`scripts/repo-python`. Query only the attested `scripts/ghidra.py` project.
Keep native writes, MSVC and headless Ghidra serial and at reduced priority.

## Current evidence and next work

[Reimu2 motion evidence](PLAYER_OPTION_YELLOW_REIMU2_MOTION.md) records its
163 instructions, 44 independently bound relocations and the focused base
step /3000 with random term /1000. All three initializers preserve their
original concrete vtable slots and actual PlayerOption member pointers:
primary at +0x11C, secondary at +0x120. The complete callback is independently
matched before either Reimu initializer pointer is compared.

Evidence is `.analysis/gpt61-yellow-reimu-option-motion/`: attested owner,
native, initializer and xref queries; private source/headers; the exact header
hypothesis; `private-proof.log`, `canonical-proof.log`, `new-replay.log`,
`affected-replay.log` and `products-check.log`. Current canonical pairs are
Motion.obj and Initializers.obj under `build/gpt61-yellow-reimu-option-motion/`.
Completed duplicate preimages were removed after checking retained hashes.

Only PlayerStorage.hpp gained a member declaration. Its captured include
closure selected 220 old units / 68 providers; four new units added two
providers. All 68 old complete runtime contributions retain bytes and
relocation roles, without normalization. The six frontier receipts omit this
header. Reuse that evidence; do not repeat the preceding four-header scope
or cold-build unaffected frontiers.

The preceding [Marisa2 motion checkpoint](PLAYER_OPTION_YELLOW_MARISA2_MOTION.md)
is `db9f66cb`, pushed. It established +0xD4 as Angle, the 671-byte oriented
orbit and 33/70/94-byte geometry operations. Its complete 1,747-unit header
replay and six frontier rebuilds remain valid for unchanged inputs. The
old PlayerStorage ABI pair remains in that batch's private before directory.

The next [PlayerShot initialization frontier](PLAYER_SHOT_INITIALIZATION_FRONTIER.md)
now has a complete private 2,972-byte contribution: the 2,949-byte body,
three alignment bytes and its 20-byte switch table. All non-relocation bytes
agree. No public source, type or acceptance input has changed for this work;
its replay scope is zero. Preserve `.analysis/gpt61-player-shot-fire/inputs/`
and the private Initialize object/receipt under `build/gpt61-player-shot-fire/`.
Next compare the coherent DamageHandle return/storage hypothesis against the
existing Hit controller, DamageRegion, lookup and constructor providers;
check the setter's RET 12 contract and independently identify the callback
tables, especially the zero-only +0x48 selector. Do not accept the parent
from ordinary-byte agreement. Its actual 1,198-byte Shot update is `0x00504480`;
`0x00505A30` is the controller update. Reuse the attested firing-path evidence,
including `shot-and-scale.txt` under `.analysis/gpt61-yellow-reimu/`.

## Protected products

Preserve the Japanese TH20 v1.00a Steamless target, `resources/th20.exe`,
1,858,560 bytes, SHA-256
`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Its embedded title/replay label is 1.00c in the same locked file. Keep
`../game_exe/`, pinned shared tools, this game's Wine prefix and Ghidra
project. No playable whole build has been linked or runtime-validated.

Keep every manifest object/receipt pair and useful private native inputs.
Current six frontier pairs remain in `build/gpt61-yellow-reimu/`; current
Frame/Phase/Options and Marisa2 motion pairs retain their canonical locations.
The target and 1,278 unaffected canonical/frontier files retain their hashes;
all retained canonical/frontier hashes were also checked after duplicate
preimage removal. Claims stays header-only.

Generate progress from canonical ledgers with
`scripts/repo-python scripts/report-reconstruction-status.py --summary`.
