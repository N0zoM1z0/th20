# TH20 reconstruction handoff

The [target/wave initialization batch](PLAYER_SHOT_TARGET_INITIALIZATION.md)
is canonical: three game-owned roots add 627 exact bytes, and the 47-byte
Angle multiplication is exact with origin pending. Fresh locked builds and
complete canonical replay pass for the affected 1,458 units in 409 providers.
All previous runtime contributions and nine affected contexts are conserved.
Evidence is `.analysis/gpt61-target-wave-publication/`: `build.log`,
`replay.log`, `products-proof.log` and `accept.log`. Derive current progress
from the canonical ledgers. No compiler or replay job is running.

Closed publication preimages, one-off drivers and the superseded Angle control
have been removed after verification. Retained products keep their hashes.
This cleanup and documentation finish have zero additional replay scope.

Read [AGENTS.md](../AGENTS.md), inspect all Git status entries, and use
`scripts/repo-python`. Keep the `gpt-6.1-sol:` commit prefix and push stable
checkpoints. Compiler and attested Ghidra jobs remain serial and at reduced
priority. Replay only affected units.

## Current evidence and next work

Publish the [six length/spread initializers](PLAYER_SHOT_SPREAD_INITIALIZATION.md)
next. Their private proof covers 1,017 complete bytes, 292 native heads and
60 independent relocation fields. The two header changes select 298 old units
in 94 providers; with six new units the scope is 304 units / 95 providers,
plus StateFrame.obj and Movement.obj. Public native inputs and acceptance
remain unchanged in this investigation, with zero canonical replay. Keep the
private source, failed expression attempts and Spread-private.obj pair under
the matching `gpt61-shot-spread-initialize` analysis/build directories.

The [main initializer](PLAYER_SHOT_INITIALIZATION_FRONTIER.md) remains private.
Its latest private contribution still has exactly two unresolved four-byte
data fields: the zero-only callback table at +0x1B7 and independent origin at
+0x21D. The diagnostic agrees on 124/126 relocation fields and 2,964/2,972
bytes, including the owned switch table and padding. It is not canonical
acceptance. The beam origin binding depends on this initializer and cannot
prove its origin in return. Investigate these independent data identities;
complete callback-array bounds also remain open.

Independent initialize/update/hit bases are `0x00573178`, `0x00573200` and
`0x00573248`. The target/wave batch extends the compiled initialize prefix to
four entries / sixteen bytes without using the initializer operand. Preserve
`.analysis/gpt61-shot-target-initialize/inputs/`, its attested native exports,
`proof.log`, `prove.py` and the failed `SineFirst.cpp` expression, together
with `build/gpt61-shot-target-initialize/Initialize-private.obj` and its receipt.
The typed-prefix probes under `.analysis/gpt61-hit-table/` and
`.analysis/gpt61-shot-callback-tables/` retain their private pairs. Both were
refreshed and their complete runtime conserved in this publication.

Keep `.analysis/gpt61-shot-initialize-helpers/inputs/` and its current
Initialize-private.obj pair: that isolated context preserves the latest main
initializer hypothesis. Earlier initializer/ABI baselines remain intact.
The [helper owners](PLAYER_SHOT_INITIALIZATION_HELPERS.md) document the
canonical getter, setter and basic callback contracts.

Keep primary-only Player::option at `0x005357C0` separate from dual-set
shot_option at `0x005060A0`. The Shot animation file is Player +0x24; the primary
animation_file_ref remains +0x1C. The clamped PlayerRecord getters write back.
The state-2 frame callback preserves both native zero-return paths.
The new pattern getter reads controller +0x12580; shot_frame at +0x12400 stays
separate. The wave initializer reads SHT +0x24 as float amplitude and uses the
process player-0 pattern clock. Its Angle operator remains in Angle.cpp under
the existing `/GS- /fp:strict` profile.

The [original SHT evidence](PLAYER_SHOT_RESOURCE_SELECTORS.md) finds 856 records
in two hash-verified members. All unknown selectors are zero; the 43 selector-2
amplitudes are approximately three degrees. This does not identify the zero-only
table or prove complete array bounds. Preserve the small ignored extraction
context under `.analysis/gpt61-sht-selectors/`. Other open owners are in the
[backlog](RE_OPEN_BOSS_BACKLOG.md).

## Protected products

Keep Japanese TH20 v1.00a Steamless `resources/th20.exe`, 1,858,560 bytes,
SHA-256 `a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Its embedded 1.00c label belongs to the same file. Preserve `../game_exe/`,
shared tools, this game's Wine prefix and Ghidra project. No playable whole
build has been linked or runtime-validated.

Keep every manifest object/receipt pair, including the new
`build/gpt61-target-wave-publication/Initialize.obj` and updated canonical
`build/gpt61-player-state-canonical/Angle.obj`. Preserve all six
`build/gpt61-yellow-reimu/` context pairs,
`build/gpt61-player-shot-fire/StateFrame.obj` and
`build/gpt61-beam-hit-list/Movement.obj`. Keep the original isolated
`build/gpt61-player-shot-fire/Initialize-private.obj` and
`build/gpt61-shot-hit/Hit-private.obj`, Interfaces-private.obj and
Position-cpp20.obj with their source/include contexts. Other open Draw,
particle, Bullet argument-staging and SDK contexts remain retained. Private
inputs and products are ignored and are not pushed. Claims stays header-only.
