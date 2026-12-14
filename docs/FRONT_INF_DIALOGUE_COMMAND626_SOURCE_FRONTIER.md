# FrontInf dialogue command — 626B native boss (exact)

The original `FrontInf::set_dialogue_command` at `0x004B9740` is the 626-byte
boss reached by Enemy ECL opcode 518. Its maintained implementation is
`src/FrontInfDialogueCommand626.cpp` and is ordinary C++ against the real
`FrontInf`, `Dialogue`, `Card`, `Graphics`, and `SoundInf` owners.

## Recovered branches

- `-1` / `-3`: select one of the two native voice-table entries, preserve the
  `Session::field_70_is_two` and `GameController::restart` duplicate-track gate,
  append `.wav`, compare the actual `SoundInf+0x2444` queued name, then enqueue
  the voice, set its stage flag and spawn the corresponding FrontInf message
  animation.
- `-2`: call `card(0)`, test the native card end flag and route to the original
  screen-transition or GameController transition path.
- Other commands: release the existing Dialogue through the native
  ECX-receiver/stack-argument ABI, clear the FrontInf pointer, read the script
  offset from `message_bytes + command*8 + 4`, allocate the new Dialogue and
  publish the command into its first state field.

The pinned MSVC candidate matches all 623 emitted bytes after replaying
all 30 anchored relocations against the native projection. The voice call
ends in its own scope, and the message-table operand is added to the
integer buffer address before converting to a script pointer.

The complete native body also executes a three-byte `WAIT/FNINIT` at
`0x004B9759`, immediately after saving `this`. MSVC rejects `_fpreset` as an
intrinsic (C4163) and emits a CRT call instead. Under the user-approved x87
exception in AGENTS.md (the TH10 convention), the source now opens with a
guarded inline `__asm { finit }`, which MSVC encodes as exactly `9B DB E3`.
The unit `front_inf_set_dialogue_command_4b9740` replays 626/626 bytes with
30 relocations; the allocator label at 0x005706F8 is the known
`front.cpp` path literal in `config/known-globals.csv`.
The 156-byte allocator callee now matches the shared typed allocation
template, with native class initialization, out-of-line forwarding and
constructor-failure cleanup. See [the typed allocation checkpoint](DIALOGUE_TYPED_ALLOCATION.md).
The 97-byte release likewise uses the shared allocator template.

## Exact voice dependency

The 104-byte `0x004D9B50` voice helper is now a separate strict-exact
`Graphics::play_front_dialogue_voice_4d9b50` member. Its original caller at
`0x004B9890` explicitly loads `process_graphics` into ECX before the call,
proving the Graphics receiver. It preserves the five native calls:
preloaded-music check, two SoundInf queue writes, card-record stage-flag base
(`0x004640E0`) and indexed flag address (`0x00411C10`). Both 19-byte offset
helpers are strict exact as well. The shared `SoundInf::enqueue` dependency
at `0x00428C90` is also now a complete 328/328 strict-exact C++ reconstruction
with all 15 native relocation anchors. The original authored spelling/provenance
remains unproven; no parent completion is inferred from these dependencies.

Opcode 518 now calls the dialogue setter directly from
`src/EnemyStateExecuteOpcode.cpp`. After the setter returns, the native
case reloads the Enemy's Context separately for Bullet, Laser and Enemy
cleanup. It does not use the global controller accessors for player zero.
The dialogue setter and the dispatcher are both exact.

## Typed stage and receiver ownership

The command now indexes `StageDefinition::music_paths` and `voice_ids` directly. The native queued-track and message-file getters are real nonvirtual members of `SoundInf` and `FrontInf`, returning their existing typed fields rather than offset-based receiver views. This also removes the receiver casts in Dialogue opcode 19 and the stage-result transition. Both getter bodies retain their independent exact units. The complete command still emits 623 bytes matching the native projection after 30 relocations; the original x87 reset was the three-byte blocker, now an inline `finit`. The 9,576-byte emitted Dialogue dispatcher contribution and all 387 relocation roles agree with a freshly built pre-change source after the getter symbol migration and translation-unit-local portrait-table name normalization. Its missing native jump remains outside exact coverage. Scoped replay passed all 30 affected exact units in the getter, dispatcher and pause-transition objects, plus the separate Dialogue EH and data extents.
