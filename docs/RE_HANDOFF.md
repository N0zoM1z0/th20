# TH20 reconstruction handoff

The [record-driven initialization batch](PLAYER_SHOT_RECORD_INITIALIZATION.md)
is canonical, adding five authored roots / 1,115 exact bytes. Two compiler
entries, the whole 13/39/44-byte EH graph and the folded no-op also pass, with
no duplicate credit. Fresh builds and complete canonical replay pass 320/320
affected units in 97 providers. All previous runtime contributions and both
affected contexts are conserved. Evidence is
`.analysis/gpt61-shot-record-publication/`: `build.log`, `replay.log`,
`canonical-graph-proof.log`, `products-proof.log` and `accept.log`. Derive current
progress from the canonical ledgers. No compiler or replay job is running.

Closed publication preimages and one-off drivers have been removed after
verification. Retained products keep their hashes. Cleanup and final
documentation edits have zero additional replay scope.

Read [AGENTS.md](../AGENTS.md), inspect all Git status entries, and use
`scripts/repo-python`. Keep the `gpt-6.1-sol:` commit prefix and push stable
checkpoints. Compiler and attested Ghidra jobs remain serial and at reduced
priority. Replay only affected units.

## Current evidence and next work

The [random-angle initialization batch](PLAYER_SHOT_ANGLE_INITIALIZATION.md)
now has a complete private proof: 495 bytes across three Shot callbacks and
one RNG helper, with 127 instruction heads and 30 independent relocations.
The eighteen-entry typed prefix independently proves entries 16/17. Publish
this bounded batch next, using captured PlayerStorage.hpp/GameRandom.hpp
closures and complete runtime conservation. Private proof does not add exact
credit. Keep `.analysis/gpt61-shot-angle-initialize/` and its Angles-private.obj
pair. The RNG denominator retains its native subtraction by pi.

Keep the record-driven private source and Record-private.obj pair under the
matching `gpt61-shot-record-initialize` directories. The vertical callback
consumes a random draw for every improving signed Y difference. The Option
callback's three operations stay in one comma-return sequence. Changes to its
canonical source also require the full 44-byte EH metadata proof and no-op
control alongside unit replay.

Keep the horizontal/sweep private source, failed comparison
forms and both object/receipt pairs under the matching
`gpt61-shot-horizontal-initialize` directories: its compiled data prefix remains
independent evidence. Iteration must end before return zero in the horizontal
callback; retaining the cursor through return changes the frame. Future changes
to that canonical source need the whole 44-byte metadata proof alongside replay.

Keep the length/spread private source,
failed expression attempts and Spread-private.obj pair under the matching
`gpt61-shot-spread-initialize` analysis/build directories: its two typed
sequences provide independent table evidence. The record +0x68 union retains
both hit-radius-growth and launch-spread interpretations. The nearest-random
member must keep position getters nested in direction_xy's arguments to
preserve the native interleaved RNG evaluation order.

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
`build/gpt61-shot-record-publication/Record.obj`,
`build/gpt61-shot-horizontal-publication/Horizontal.obj`,
`build/gpt61-shot-spread-publication/Spread.obj`,
`build/gpt61-target-wave-publication/Initialize.obj` and canonical
`build/gpt61-player-state-canonical/Angle.obj`. Preserve all six
`build/gpt61-yellow-reimu/` context pairs,
`build/gpt61-player-shot-fire/StateFrame.obj` and
`build/gpt61-beam-hit-list/Movement.obj`. Keep the original isolated
`build/gpt61-player-shot-fire/Initialize-private.obj` and
`build/gpt61-shot-hit/Hit-private.obj`, Interfaces-private.obj and
Position-cpp20.obj with their source/include contexts. Other open Draw,
particle, Bullet argument-staging and SDK contexts remain retained. Private
inputs and products are ignored and are not pushed. Claims stays header-only.
