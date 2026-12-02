# PlayerShotController initialization and weapon dispatch

The controller's complete 333-byte initialization at `0x00504BD0` matches
natural C++, including all 17 relocation fields. It binds the selected
Context, reads the Player's shot data, resets both intrusive lists and
initializes all 256 Shot objects before appending them to the free list.
The primary and secondary firing timers start at -1; the remaining initial
values include an Angle computed from the native negative-pi and 2.0 globals.
All 301 affected configured comparisons pass in 89 fresh providers.

| Native function | Bytes | Relocations |
| --- | ---: | ---: |
| PlayerShotController::initialize | 333 | 17 |
| PlayerShotController::select_context | 54 | 2 |
| PlayerShot::initialize_storage | 26 | 1 |
| PlayerShot::select_player | 84 | 4 |
| Player::shot_data_value | 20 | 0 |
| WeaponStoneInfo::shoot | 198 | 5 |
| PlayerShotController::shot_frame | 25 | 1 |
| PlayerShotController::set_reduced_shot_scale | 45 | 0 |
| PlayerShotPool::end | 19 | 0 |

Eight game-specific heads account for 785 authored bytes. The pool range-end
utility matches separately with origin under review. Its 14-byte begin
accessor shares the already accepted Motion position-reference physical
head at `0x0040BDA0`, so it adds no separate unit or coverage.

## Native ownership and source

The initialization loop is a range-for over the actual `PlayerShotPool`,
whose constructor already establishes 256 objects with stride `0x124`.
References to the active/free lists and each Shot's link preserve the native
receiver protocol. Closing a separate block after each reference operation
introduced three extra NOPs; keeping the references in their enclosing
initialization and iteration scopes reproduces all 333 bytes.

Each Shot stores its selected player index, obtains the corresponding
Session Context and resolves its controller through that Context's Player.
The small storage initializer forwards only this binding; it is distinct
from the private 2,949-byte live-shot initializer.

Weapon dispatch calls the main weapon's slot 2, then chooses focused slot 3
or unfocused slot 4. Both tests and the final controller lookup use fresh
`player(0)` calls. The method clears controller flag bit 3 only after the
virtual calls. This is the reduced shot-scale flag, distinct from bit 0's
existing setter and bit 1's firing latch.

Source owners are `src/PlayerShotControllerInitialization.cpp` and
`src/PlayerShotDispatch.cpp`. The native reset-list identity is reused from
existing canonical consumers at `0x0044A640`. Its newly emitted generic
instantiation retains a register-allocation difference and receives no new
exact unit. Four other intrusive-link/list aliases are compared in full.

## Evidence and validation

Evidence is `.analysis/gpt61-shot-controller/`: `initialization-interfaces.txt`,
`interfaces.txt`, `set-flag.txt` and their attested query logs; private
`inputs/`; `private-proof.log`; and the captured public-header diff.
The full initialization body and instructions are reused from the attested
`shot-interfaces.txt` and `shot-frame-native.asm` under
`.analysis/gpt61-player-shot-fire/`.

The locked compiler is MSVC 19.44.35211 x86 with the recorded C++20, `/Od`,
`/Ob0`, `/GS`, `/Gy`, `/Zl`, `/arch:SSE2`, `/fp:precise`, `/sdl`, `/EHsc`
profile. Complete comparisons include all owned bytes, relocation addends
and PE HIGHLOW fields. Callees use existing canonical identities or their
separately checked complete bodies; no parent target field supplies a binding.

Only the captured include closure of `Player.hpp`, `PlayerStorage.hpp` and
`WeaponStoneInfo.hpp` changes: 292 old units in 87 providers, plus nine new
units in two providers. The maintained Player state-frame is the only
affected known nonexact consumer. The six animation/laser context frontiers
have unchanged input closures and retain their passing receipts.

`affected-replay.log` records all 292 old comparisons; `new-replay.log`
records all nine new comparisons. `canonical-proof.log` also checks the
complete shared aliases without duplicate credit. `products-check.log`
confirms complete runtime conservation in all 87 old providers, both new
providers and the affected Player state-frame, with unchanged target and
1,250 unaffected canonical/frontier file hashes. All seven known frontier
receipts remain valid. Canonical objects and receipts are Initialize.obj and
Dispatch.obj under `build/gpt61-shot-controller/`.

## The 853-byte firing frontier

The adjacent controller update at `0x00505A30` remains private. It latches
input bit 1, gates firing on Player state 1 and suppression bit 2, dispatches
only when the primary Timer reports a change, and cycles the primary and
secondary timers at 14 and 119. Input is queried afresh at each decision;
only the view index is cached. `Timer::changed()` returns a full integer,
not the boolean type inferred by the decompiler.

The natural nested-if candidate is 856 bytes with 39 relocations. Its
remaining layout difference is the pair of branches near `0x00505B6C`:
the target includes an unreachable short jump at `0x00505B6E`, omitted by
Ghidra's inferred function body. Complete raw-byte inspection preserves it.
The candidate emits an unreachable long jump instead, shifting the remaining
code by three bytes. A negative-guard form produces 854 bytes but changes
block order, so its smaller size does not improve instruction fidelity.

Bracing, label scope, a single-case switch, a constant-condition loop,
explicit extra gotos, C++17, removing `/sdl` and `/Os` did not reproduce the
native layout. The C++14 probe could not build the actual PMR interface.
Reuse these observations and the preserved baseline before trying further
compiler-context hypotheses. This parent has no new source or exact credit.

The largest unreconstructed hit callback in the reviewed table is index 2,
`0x00503450`, provisionally 1,652 bytes. Its next bounded decompilation is
`hit-callback-503450.txt` with an attested query log in this batch's private
evidence directory. The bounded native export contains all 416 instructions,
ending in RET 16. Reconstructing that body will also help identify the
live-shot initializer's callback table independently.

That decompilation tests the second callback argument for null and reads its
first two float words. The earlier integer label from the opaque forwarding
bridge is therefore a provisional semantic type; the 16-byte stack contract
is unchanged. Review the geometry helper and native callers for a nullable
Vector2 pointer before changing the public callback declaration. This body
also passes `0x00573278` to an animation movement operation, providing another
consumer to review for the initializer's unresolved zero-vector identity.
