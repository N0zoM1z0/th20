# Game creation and deferred loading launch

The 175-byte Game factory now has a typed source body in
`src/GameControllerCreation.cpp`. It returns the new owner, clears the input
latch, evicts managed D3D resources, publishes Game, stores the signed restart
mode and sets game flag bit 2. It then disables WeaponStoneInfo and StoneMenuInfo
through TaskInfo and starts the loading callback on Graphics worker_0. This
order and the native unchecked allocation path are preserved.

| Native address | Operation | Complete bytes |
| --- | --- | ---: |
| `0x004B9B10` | Typed Game allocation | 73 |
| `0x004BCCA0` | Loading callback | 17 |
| `0x004BEC70` | Create Game | 175 |
| `0x004B99F0` | Graphics background launch | 164 |

The three game-specific bodies add 356 authored bytes; allocation origin remains
under review. The existing Game constructor and destructor retain their own
units and origins. Original RTTI `.?AVGameInf@@`, allocation size `0x110` and
preclear establish the class tag. The maintained declaration now uses `class`
with public inheritance/members, naturally emitting the shared 31-byte `/sdl`
initializer. Its factory diagnostic names `game/game.cpp:594 GameInf`; the
constructor's separate `initialize GameTaskInf` diagnostic is unchanged.

Graphics scene callers now share `GameControllerCreation.hpp` and the actual
pointer-returning declaration. Their old local void declaration is removed.
The input latch is the same native `0x005B8858` word cleared during Game release.
D3D vtable offset `0x14` is the actual `EvictManagedResources` method on the
existing device interface.

## Callback and Worker protocol

The native loading member at `0x004BAD40` returns signed zero or -1. Its
17-byte callback discards that result and its payload; a natural
`void(void*)` function emits the observed call, NOP and return. It does not
pretend to return a status or cast an incompatible function pointer.

`Graphics::start_background_task` logs `StartSubThread`, holds recursive lock
slot 6 and calls `worker_0.start(task, argument)`, then returns zero. The outer
lock and Worker's nested lock are both part of the original protocol. Source
uses a function reference and an lvalue argument pointer, preserving capture
rather than manufacturing a temporary pointer ABI.

The void Worker specialization compares all 176 bytes to the existing physical
head at `0x0040B1D0`. Both launch owners also compare their full 52-byte EH code
sections (13-byte cleanup plus 39-byte handler) and 44-byte metadata graphs:

- Worker: code `0x00567550`, metadata `0x005A9208`.
- Graphics launch: code `0x00568080`, metadata `0x005A9B0C`.

This adds no duplicate Worker credit. The old int-returning specialization
remains a valid source instance of the shared template; its return-type spelling
was not established as the original function type. The two typed jthread
constructor candidates both retain the same complete 120 bytes and five
relocation roles after callback-type substitution. That lower constructor is
still nonexact against its native 134-byte target, as previously documented in
[the Worker reconstruction](EXACT_WORKER_RECONSTRUCTION.md).

## Evidence and validation

Private evidence is under `.analysis/gpt61-game-creation/`: `factory.asm`,
`factory.c`, `scheduling.c` and `load-return.asm` are attested Ghidra exports.
`accept_creation.py` checks complete contributions, control-flow coverage,
independent relocation roles, PE HIGHLOW fields and both EH graphs.
`creation-private-proof.log` passes the four new bodies and shared helpers.

Changed Game/Graphics headers and the Graphics scene caller select 197 old
units in 86 providers. Four new units give 201/201 passing canonical comparisons
from 88 fresh providers. Of the old providers, 64 retain their complete COFF
contents except timestamps. All 13 changed consumer EH graphs and the full
Game/Graphics support paths pass independent comparison. The target and 1,118
unaffected canonical products retain their hashes.

Only VM and general Animation Draw consume these changed headers among the
nine recent frontier probes. Their fresh complete 39,764/6,300-byte candidates
and 719/235 relocation roles are unchanged; both remain nonexact. The VM probe's
stale struct-kind Game pointer expectation is corrected to the actual class
symbol. Its checker passes the already-built object and rejects an in-memory
stale-symbol control, with no additional compile.

Logs are `creation-replay.log`, `creation-canonical-proof.log`,
`consumer-proof.log`, `game-proof.log`, `graphics-proof.log`,
`frontier-recheck.log`, `vm-probe-controls.log` and `products-check.log` under
`.analysis/gpt61-game-creation/`. No native job remains live.

The later [complete Game loading checkpoint](GAME_LOADING_EXACT.md) implements
the 4,119-byte loading member, including its owned switch table, all failure
routes and signed results. `loading.c` and `load-return.asm` retain the earlier
native evidence. Remaining interfaces below that orchestration are tracked
separately from its exact body.
