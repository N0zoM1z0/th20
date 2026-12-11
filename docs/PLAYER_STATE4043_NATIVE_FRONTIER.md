# Player state frame: complete maintained source and binding frontier

The native function at `0x004F7430` is the Player state-frame owner. It
selects seven states and then updates common timers, presentation, shots and
feedback. The complete maintained C++ source reproduces all 3,256 ordinary
bytes of its 4,072B contribution, excluding 204 relocation fields. It is
**not accepted as exact**: complete independent relocation bindings remain
open. Source presence is recorded for
[`PlayerStateFrame4043.cpp`](../src/PlayerStateFrame4043.cpp).

The locked target is Japanese TH20 v1.00a Steamless, SHA-256
`a274b45fe6ec53511718bb328c2ff169a74e67f95d1b0c74d97d348b955a0897`.
All Ghidra queries used `scripts/ghidra.py`; their logs attest the target,
database bytes and complete text hash. The proposed name
`Player::update_state_frame` describes the recovered role.

## Native ownership and complete range

The ECX receiver uses Player's state at +0x10, Animation at +0x28, position
at +0x614, timers at +0x644/+0x654/+0x2050/+0x2060, options/history,
shot controller at +0x22B4 and Context at +0x14858. It calls the independently
exact [3,111B main frame](PLAYER_MAIN3111_STRICT_EXACT.md) and
[555B movement](PLAYER_MOVEMENT555_STRICT_EXACT.md). Its caller is the
separate 13B cdecl callback at `0x004FEDA0`. These Player-specific state,
input, damage and item protocols establish authored origin independently
of Ghidra's initial function classification.

| Owned region | Native extent |
| --- | --- |
| Complete code, 1,028 instructions | `0x004F7430..0x004F83FA`, 4,043B |
| One emitted NOP | `0x004F83FB`, 1B |
| Seven absolute switch pointers | `0x004F83FC..0x004F8417`, 28B |
| Complete contribution | **4,072B** |

The body contains 151 direct calls, 73 internal direct branches and 46
HIGHLOW fields. The table adds seven HIGHLOW fields. Every branch and table
entry reaches an instruction head inside the body. Eight following INT3
bytes separate it from the distinct function at `0x004F8420`.

Body SHA-256:
`8e85390503c6bfadf650d6c45cfbf00bd857ccd6c07186ae52332a09286c3df9`.
Complete contribution SHA-256:
`dd0c05c0cff466d2ab0656f35b8a75ebd38f6a650b5c0ed917f390f62e1b0a26`.

The table's cases 0..6 enter at `0x004F7523`, `0x004F7824`, `0x004F79F5`,
`0x004F7F24`, `0x004F7920`, `0x004F7FB1` and `0x004F7492` respectively.

## Recovered state behavior

- State 6 resets the age and assigns the initial float and fixed positions.
- State 0 slides the Player into the playfield, refreshes history, cancels
  nearby bullets/lasers and creates a damage circle. At frame 60 it enters
  normal operation during the same update.
- State 1 checks the game flag, BombController and replay-pressed mask 4,
  then calls the normal main frame. Controller lookups remain separate.
- State 4 provides the timed bomb opportunity before entering state 2;
  a successful bomb resets the Player to state 1 with age 60.
- State 2 applies the option-dependent power loss, creates seven item drops,
  rebuilds options and performs the frame-30 life/respawn transition.
- State 3 preserves the otherwise unused comparisons at frames 4 and 30
  around the frame-15 laser cancellation.
- State 5 applies direction-based movement with a decreasing scale and
  returns to state 1 at frame 40.

The common tail decrements protection timers, selects the Animation +0x4A1
color mode, clears extra motion, updates animation/expansion interpolation,
advances two timers, updates shots and feedback, and returns one. The color
field is `flags.bits_09.color_mode`; the earlier private raw-byte hypothesis
used the wrong +0x499 field and was corrected before the matching candidate.

## Compiler findings

The maintained candidate uses locked MSVC 19.44.35211 x86 with
`/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
The useful progression was:

| Private source/control | Code / instructions | Complete contribution |
| --- | ---: | ---: |
| Initial complete state implementation | 4,163B / 1,038 | 4,192B |
| Corrected branches and real color bitfield | 4,148B / 1,041 | 4,176B |
| Literal float call arguments | 4,036B / 1,027 | 4,064B |
| `/sdl`, direct world assignment and explicit state transitions | 4,026B / 1,028 | 4,056B |
| Braced position assignments and corrected case-4 break scope | **4,043B / 1,028** | **4,072B** |

External float variables introduced argument spills across nested getter
calls. Using the genuine literals 640, 120, 80, 32, 16, 4 and 3 removes those
spills. `/sdl` restores the native receiver home at `[ebp-0x20]` and the
0x188 frame. Braced Vector3/IntPoint assignments recover the original
constructor temporary locations and direct field copies. Explicit transitions
preserve the state-0/state-4 jumps; placing the case-4 `break` outside its
`else` also recovers the native unreachable jump target.

The final audit matches all 1,028 mnemonic ordinals, 73 branch destinations,
344 frame operands, 202 ordinary immediates and every ordinary register
operand. All 151 calls remain; 121 use existing canonical anchors and 30 use
newly inferred member interfaces. C++17 did not change the earlier spill
candidate. Forcing C++17 library features into C++14 failed to compile and
was rejected. Reuse the retained controls.

## Independent binding frontier and next work

The reviewed interfaces are now in nine maintained headers. Fourteen helper
definitions match complete native extents; thirteen introduce new physical
units, while the 22B state setter shares an existing canonical head. The
power-consumption method returns a full integer, correcting Ghidra's bool
inference. Feedback update returns void, while shot-controller update returns
an integer. See [the exact helper and ABI evidence](PLAYER_STATE_NATIVE_ACCESSORS_STRICT_EXACT.md).
Two calls now have independent callee proofs: the
[outer ShotController frame](PLAYER_SHOT_CONTROLLER_FRAME.md) at native site
`0x004F83D5` and the [death transition](PLAYER_DEATH_STATE_RECONSTRUCTION.md) at
`0x004F794D`. The maintained caller uses shots.update_frame() and
enter_death_state(). Its complete 4,072-byte context conserves runtime under
the earlier single Shot symbol correction; all ordinary bytes and relocation
sites still agree. Other parent bindings remain open, so it remains nonexact.

Existing canonical bindings cover many constants through aliases. Bounded
attested cross-reference queries provide other consumers for the 512, 64,
80 and 120 floats and the screen-transition global. The zero Vector3 at
`0x00572664` has only one known reference, in this same root. Its twelve zero
bytes corroborate the value but do not independently resolve its address for
this comparison. Do not populate a canonical destination from that field.
This anchor is the next evidence question.

The nine changed declaration headers affect **1,146 existing exact units from
313 source providers**, derived from captured include closures. Their bounded
source-filtered replay passed 1,146/1,146 with fresh objects under
`build/gpt61-player-state-canonical/`; thirteen new helper units add one
provider. The complete public parent compiles into the same directory and
retains all ordinary bytes and relocation roles of the private candidate.
It has no canonical unit and receives no exact credit.

Private evidence is in `.analysis/player-state4043-session/`: attested
`decompile.txt`, `callees.txt`, `owner-callbacks.txt` and query logs;
`native-extent-proof.txt`; `boundary-audit.py/json/txt`; `data-xrefs.txt`;
`header-hypotheses.diff`; and the complete maintained-style candidate in
`private/PlayerStateFrame4043.cpp`. The maintained parent object/receipt is in
`build/gpt61-player-state-canonical/`;
the corrected-ABI private parent is retained in `build/gpt61-player-state-abi/`.
Earlier compiled trial batteries were retired; the private source hypotheses
and current open-binding evidence remain.
The reviewed return-ABI controls, public comparisons, affected closure and
old-product hashes are retained in `.analysis/player-state4043-abi/`.

## Shared constant owners and direct-call closure

The maintained state frame now uses the existing 512, 30, 64, pi, 28, 480
and 128 float owners, a natural 1.01f comparison, and the real shared
3.5, 40 and 224 float definitions. The 224 ribbon bias uses the same
owner as its other original consumers. The dedicated zero-motion
Vector3 has real constant-initialized storage; its sole original
reference still needs independent anchoring for canonical replay.
The current complete 4,072-byte COFF contribution matches all 3,256
ordinary bytes and 200 of 204 independently bound relocation fields.
The remaining roles are the two Bomb start calls, the dialogue
transition and the zero-motion constant. PlayerFeedback now has
maintained nonexact source, so its independent member body is mapped.

## Complete ordinary COFF resolution

The remaining call bindings are now independently established: the two
BombController activation calls use the newly matched 199-byte owner,
the dialogue command at 0x004B98F5 identifies the same 0x004E5BD0
transition, and the feedback member has its own maintained reconstruction.
The 30.0f viewport value shares the independently referenced native float.

The previously open single-use zero-motion object has a separate native
data-boundary proof. The independently referenced 400.0f object occupies
0x00572660..0x00572663; the next complete-object-locator pointer at
0x00572670 resolves to the RTTI type descriptor for std::bad_cast.
The intervening complete 12-byte read-only, relocation-free record is
zero. Attested Ghidra xrefs confirm its one address-taking use, and the
independently exact Player::set_extra_motion copies the entire Vector3.
The source defines distinct constant-initialized storage rather than
merging it with unrelated zero vectors. No candidate relocation field
was solved to establish this boundary.

The complete locked-compiler replay now passes 4,043/4,043 body bytes,
4,072/4,072 complete bytes and all 204 relocation fields (151 REL32,
53 DIR32, including eight internal switch roles). The actual 13-byte
FunctionChain bridge also matches. This supersedes the nonexact
binding frontier above. The dialogue-transition definition and full
linked/runtime execution remain open.
