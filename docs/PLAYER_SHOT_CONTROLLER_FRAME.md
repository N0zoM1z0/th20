# PlayerShotController outer frame

Four natural C++ roots reproduce 947 complete native bytes and 50 independent
relocations with MSVC 19.44.35211 x86 C++20,
`/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
Fresh canonical replay accepts all four authored roots and the complete
13/39/44-byte iterator EH graph.

| Head | Bytes | Operation |
| --- | ---: | --- |
| `0x00504210` | 617 | Gate firing, notify weapons, update active Shots and advance clocks |
| `0x004BD850` | 67 | Test whether the primary enemy controller is absent or empty |
| `0x00506970` | 46 | Return full-EAX firing permission from Player flag bit 2 |
| `0x005330A0` | 217 | Invoke main/focused/unfocused weapon activity hooks |

The outer frame clears controller flag bit 1 before evaluating the original
short-circuit gate: no dialogue, a nonempty primary enemy controller, no scene
task, clear GameController flag 7, a delay of at least twenty frames, permitted
Player flag bit 2, zero movement mode and no collision expansion. Only that
path calls the already canonical firing-cycle update. A failed gate sets both
firing clocks to minus one, clears the auxiliary word/byte and cancels sound
IDs 30 and 55. Neither path skips the active Shot traversal.

Weapon activity receives whether the primary firing clock equals minus one.
For true it calls the main hook and the current focus hook. For false, unequal
primary PlayerRecord fields +0x10/+0x14 trigger the opposite focus hook.
These are actual existing Weapon virtual slots 7/8/9; their table layout stays
unchanged. Native calls deliberately use player/record index zero.

The active-list iterator registers for detach notifications. Each visited Shot
is updated and counted even if its update retires it. The iterator's lifetime
ends before writing the count at +0x12464, clearing flag bit 0 and advancing
both delay and pattern clocks with their native postfix operators. There are
no new null guards around the Front, GameController or Context owners.

## Compiler and ownership evidence

The first frame candidate used prefix increments and an unscoped firing phase;
it compiled to 601 bytes. Postfix increments restore their genuine dummy stack
arguments and receiver temporaries, producing 616 bytes. Keeping the complete
firing/weapon-notification phase in its own scope emits the remaining native
boundary NOP and reproduces all 617 bytes.
The enabled-bit getter needs the explicit zero comparison and 1/0 ternary to
retain the native branch direction while returning an int rather than bool.

The iterator cleanup starts at `0x00567C00`: eight code bytes plus five owned
INT3 bytes. Its 39-byte handler starts at `0x00567C0D`. The complete 44-byte
unwind/FuncInfo contribution starts at `0x005A978C`, with two independently
replayed HIGHLOW fields. Ghidra leaves the cleanup undefined; its two decoded
instructions and complete owned padding are checked directly against the
compiled contribution. The joint code/metadata match is unique and does not
use the outer frame's handler operand to choose these identities. The four
roots contain 172/23/16/84 instruction heads, all agreeing with attested Ghidra
exports and complete internal branch targets. Existing folded iterator helpers
receive no additional physical credit.

Evidence is `.analysis/gpt61-shot-frame-audit/`: frozen `inputs/`, `native.txt`,
`interfaces.txt`, `eh.txt` and their attested query logs; compiler logs;
`initial-code.txt`, `postfix-code.txt`, `prove.py`, `proof.log`, `items.json`
and `eh.json`. Keep Frame-private.obj and Interfaces-private.obj with receipts
under `build/gpt61-shot-frame-audit/`. InitialFrame.cpp, PostfixFrame.cpp and
InitialInterfaces.cpp retain the useful failed expressions.

## Canonical publication and caller integration

The source owners are src/PlayerShotControllerFrame.cpp and
src/PlayerShotActivityInterfaces.cpp, with Frame.obj and Interfaces.obj under
build/gpt61-shot-frame-publication/. Four nonvirtual declarations in
PlayerStorage.hpp, Player.hpp, GameController.hpp and WeaponStoneInfo.hpp affect
457 existing units / 135 providers. With six new units, fresh locked builds and
complete canonical replay pass 463/463 units in 137 providers. Both compiler
EH units are tracked separately and add no authored credit.

The nonexact Player state-frame caller used the former unresolved update()
interface for native site `0x004F83D5`. It now calls update_frame(). Its complete
4,072-byte contribution retains all 3,256 ordinary bytes, all 204 relocation
sites and 1,028 code heads. Only the controller call symbol at +0xFA6 changes;
the independently proved 617-byte owner binds that call to `0x00504210`.
Other parent bindings remain open.

All 135 old providers conserve full runtime. All four live contexts conserve
full runtime under that single caller identity correction, with refreshed valid
receipts. The two new public providers also preserve their complete private
runtime contributions. All 1,908 protected files and the four original isolated
ABI header contexts retain their hashes. Publication evidence is
`.analysis/gpt61-shot-frame-publication/`: `old.json`, `items.json`,
`contexts.json`, `replay.log`, `contexts.log`, `canonical-proof.log`,
`state-caller-proof.log`, `products-proof.log` and `accept.log`.
The caller-specific proof and exact diff are retained with the private frame
context as `prove-state-caller.py` and `state-frame-call.diff`.
Final documentation and closed-artifact cleanup have zero additional replay
scope.
