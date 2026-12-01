# Game loading state and live-record reset

Game loading resets the existing PlayerTable and PlayerRecord values through
their native setters. It does not reconstruct or clear these objects. The
complete 91-byte table reset clears only `field_210` and `field_208`, then
resets both 240-byte records with their respective indices. The complete
422-byte record reset preserves the native order of 40 calls, including the
mutating `clamped_field_d4()` query before `set_field_cc_clamped()`.

The reset retains the score, character/configuration words, several progress
fields and natural alignment gaps. Score clearing is a separate loading call.
The native fresh-game branch calls the same table reset twice: the process
PlayerTable query and Session `+0x88` identify the same object. A future loading
body must preserve both calls and their intervening operations.

`src/SessionLoadState.cpp` also supplies the complete load-state accessors on
the established Session and PlayerTable owners:

| Native address | Operation | Complete bytes |
| --- | --- | ---: |
| `0x004BBDE0` | Reset one live PlayerRecord | 422 |
| `0x004BBD80` | Reset the live PlayerTable | 91 |
| `0x004BE2B0` | Assign the 64-bit PlayerRecord score | 27 |
| `0x004BE270` | Zero-extend and assign primary score | 55 |
| `0x004B8290` | Query primary score through PlayerTable | 41 |
| `0x004B8960` / `0x004B8030` | Set/query Session `field_60` | 28 / 20 |
| `0x004B8940` | Set Session `field_68` | 22 |
| `0x004BD820` | Test Session `field_70 != 0` | 42 |
| `0x004BD940` / `0x004BDD90` | Clear Session flag 3 / set flag 2 | 26 / 39 |
| `0x004BE1E0` / `0x004BE1B0` | Set table mode / Session forwarder | 25 / 39 |
| `0x004BDB30` / `0x004BDB00` | Set continue count / Session forwarder | 78 / 39 |
| `0x004BDB80` / `0x004B8830` | Set table `field_1ec` / `field_1f0` | 78 each |
| `0x004BE3F0` / `0x004BE3C0` | Set table `field_1f8` / Session forwarder | 78 / 39 |
| `0x004BDCF0` / `0x004BDCD0` | Set table lower / upper bound | 25 each |
| `0x004BD570` | Query the lower bound | 20 |
| `0x004BDFD0` | Scale and bound table `field_214` | 117 |

The Session primary-score argument is unsigned **32-bit**, despite forwarding
to a 64-bit record setter. Native `XOR EDX,EDX`, two outgoing words and `RET 4`
establish zero extension. An initial 64-bit argument produced 56 bytes and the
wrong stack cleanup; the maintained declaration produces all 55 original bytes.

The scaled setter multiplies a float by `100.0f`, truncates to a signed word,
then tests the upper bound before the lower bound. Its two bounds are separate
table fields, not a `std::clamp` precondition: inverted bounds must retain the
original branch order. The other table setters use the existing signed clamp
at `0x00471170`, with limits 0..9, 0..999 or 0..999999999 as appropriate.

## Evidence and verification

The locked target is Japanese TH20 v1.00a Steamless, SHA-256
`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
The profile is MSVC 19.44.35211, `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc`.

Attested Ghidra exports are `.analysis/gpt61-game-load-state/state.asm`,
`state.c` and `reset.c`. The private `prove_state.py` checks every instruction
head, complete control flow, complete COFF contribution, PE HIGHLOW field and
canonical relocation role for all 23 functions, totaling 1,454 bytes. Existing
canonical owners independently establish setter, clamp and score-query call
anchors. The new reset receiver and call anchors follow the native table stride,
Session subobject and direct calls; no compared target field is solved to
obtain a relocation destination.

The two changed headers select 386 old units in 66 providers. With the 23 new
units, fresh affected-only builds pass **409/409 canonical comparisons from
67 providers**. Of the old COFF files, 49 retain their complete contents except
timestamps; the other 17 change only internal `$SG` string-literal labels by
41. Restoring those label numbers in memory reproduces each saved whole-object
hash, with all code, data and relocation records intact. All 33 consumer EH
graphs also pass complete independent comparison.

Only the recent WeaponStone Phase candidate includes these changed headers.
Its fresh 580-byte candidate and 37 relocation roles are unchanged. The other
recent frontier inputs are unchanged. The three emitted clamp contributions
retain their complete 38/105/47 bytes and relocation records against the fresh
existing PlayerRecord provider. The target and 1,162 unaffected canonical
products retain their hashes.

Logs under `.analysis/gpt61-game-load-state/` are `state-replay.log`,
`canonical-proof.log`, `consumer-proof.log`, `products-check.log` and
`phase-proof.log`. The initial Phase checker compared literal symbol numbers;
the follow-up uses the literal contents, preserving every other relocation
attribute, and checks the already-built object without another compile.

The 4,119-byte Game loading member at `0x004BAD40` remains pending. The next
interfaces include stage-row selection, Progress profile queries, typed
resource factories and completion/failure transitions. Its existing failure
routes through `0x004BBD18` and signed zero/-1 returns remain authoritative.
