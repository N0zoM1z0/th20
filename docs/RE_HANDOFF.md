# TH20 reconstruction handoff

The public native graph remains at `b83efc79`: beam hit, its interfaces and the
322-byte circle-intersection dependency are canonically accepted. Later
checkpoints retain independent initializer bindings and private owner proofs;
they change no public native input or acceptance ledger. No validation job is
running. Derive current progress from the canonical ledgers and status script.

Read [AGENTS.md](../AGENTS.md), inspect all Git status entries, and use
`scripts/repo-python`. Keep the `gpt-6.1-sol:` commit prefix and push stable
checkpoints. Compiler and attested `scripts/ghidra.py` jobs remain serial and
at reduced priority. Replay only affected units.

## Current initializer work

[Ten private helper/dependency matches](PLAYER_SHOT_INITIALIZATION_HELPERS.md)
reproduce 553 bytes, including an already folded 17-byte getter. The option
bridges call the dual-set selector at `0x005060A0`, not primary-only
Player::option at `0x005357C0`. The Shot animation file comes from Player +0x24,
not the primary animation-file getter at +0x1C. The typed +0x24 pointer and
constructor initialization conserve the complete existing Player provider
runtime. The PlayerRecord clamped getters write back before returning.

The latest private initializer matches 124/126 independently bound relocation
fields and 2,964/2,972 bytes, including its owned switch table and padding.
Exactly two four-byte fields remain unresolved: the zero-only callback table
at contribution +0x1B7 and independent origin at +0x21D. This is a diagnostic,
not complete exact acceptance. The beam origin binding depends on this
initializer and cannot prove its origin in return.

Keep `.analysis/gpt61-shot-initialize-helpers/inputs/`, the rejected binding
controls, native attestation logs and `initialize-proof.log`. Its current
Helpers-private.obj, Initialize-private.obj and Player-control.obj pairs are
under `build/gpt61-shot-initialize-helpers/`. The earlier migrated initializer
and its exact source/header differences remain under
`.analysis/gpt61-shot-callback-tables/` and its build directory.

## Next useful work

Publish the proven helpers and five private callbacks as a coherent shared
interface batch, checking existing consumers. Captured includes for
PlayerStorage.hpp, Player.hpp, PlayerRecord.hpp and DamageRegion.hpp select
719 old units in 156 providers before adding new units; rederive the scope if
inputs change. Public Player.cpp also needs the typed +0x24 constructor member
name. The complete private Player control provides conservation evidence.
The initializer itself still needs both unresolved data identities.

The [initializer frontier](PLAYER_SHOT_INITIALIZATION_FRONTIER.md) records the
independent initialize/update/hit bases at `0x00573178`, `0x00573200` and
`0x00573248`, plus unique float 995 at `0x005732CC`. Proven prefixes do not
establish complete array bounds. The current three-word group setter, hit
Vector2-pointer signature and bit-6 owner are retained in the migrated source.

Private callbacks at `0x00504160`, `0x00504180`, `0x00500270`, `0x00501BA0` and
`0x00501F30` reproduce 186 bytes. Preserve `.analysis/gpt61-hit-table/inputs/`,
`.analysis/gpt61-shot-callback-tables/inputs/` and their private object/receipt
pairs. The state-2 frame member retains two native zero-return branches.
This session has zero canonical replay units; only the private probes and
Player runtime control were built. Other open owners are in the
[backlog](RE_OPEN_BOSS_BACKLOG.md).

## Protected products

Keep Japanese TH20 v1.00a Steamless `resources/th20.exe`, 1,858,560 bytes,
SHA-256 `a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
Its embedded 1.00c label belongs to the same file. Preserve `../game_exe/`,
shared tools, this game's Wine prefix and Ghidra project. No playable whole
build has been linked or runtime-validated.

Keep all manifest object/receipt pairs, six `build/gpt61-yellow-reimu/` context
pairs, `build/gpt61-player-shot-fire/StateFrame.obj` and
`build/gpt61-beam-hit-list/Movement.obj`. Preserve the original isolated
`build/gpt61-player-shot-fire/Initialize-private.obj` and
`build/gpt61-shot-hit/Hit-private.obj`, Interfaces-private.obj and
Position-cpp20.obj with their source/include contexts. Other open Draw,
particle, Bullet argument-staging and SDK contexts remain retained. Private
inputs and products are ignored and are not pushed. Claims stays header-only.
