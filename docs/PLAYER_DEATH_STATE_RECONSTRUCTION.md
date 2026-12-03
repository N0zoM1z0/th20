# Player death-state transition

Twelve natural C++ roots reproduce 1,591 complete native bytes, 498 instruction
heads and 65 independent relocations. The locked profile is MSVC 19.44.35211
x86 C++20, `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl /EHsc`.
Fresh canonical replay accepts all twelve authored roots and covers the
complete folded 13/39/44-byte Enemy iterator EH graph.

| Head | Bytes | Operation |
| --- | ---: | --- |
| `0x004F8420` | 663 | Enter Player state 2 and apply death consequences |
| `0x00478190` | 200 | Notify every live Enemy through the detach-aware iterator |
| `0x00478260` | 45 | Assign Enemy flag word 08 bit 5 |
| `0x004FB820` | 147 | Spawn a positioned ANM script and publish its effect slot |
| `0x004FE930` | 28 | Add to EnemyController +0x48 |
| `0x004AB630` | 22 | Set EnemyController +0x50 |
| `0x004FE950` | 87 | Add and clamp PlayerRecord +0xC8 to 0..999 |
| `0x004FEA60` | 75 | Add and clamp PlayerRecord +0x74 to 0..4 |
| `0x004FE9B0` | 75 | Add and clamp PlayerRecord +0x78 to 0..4 |
| `0x004FEAB0` | 75 | Add and clamp PlayerRecord +0x7C to 0..4 |
| `0x004FEA00` | 87 | Add and clamp PlayerRecord +0x80 to 0..4 |
| `0x004FEB00` | 87 | Add and clamp PlayerTable +0x208 to 0..99999 |

The transition preserves the initial Session mode test and conditionally reads
Front dialogue state, discarding that final result. It notifies all Enemies,
spawns file 0/script 21 at the Player position with zero rotation, decrements
the context PlayerRecord's existing progress counter and increments its +0xC8
counter. Separate fresh primary-record lookups subtract three from +0x74,
+0x78, +0x7C and +0x80 in that order, then subtract one hundred from the existing
+0x5C counter. The new additions wrap as 32-bit words before signed clamping.

It sets Player state 2, resets +0x644's Timer to zero and sets +0x2050's Timer
to 180, then binds main animation script zero with no parent. The primary ten
Options and secondary twelve Options each have state cleared and both handles
interrupted with event 1. The Player +0x680 word is cleared between the sweeps;
its wider role remains unnamed. These calls preserve the original interruption
protocol rather than retiring or replacing the handles.

The final stage refreshes the existing Card capture state, increments the
context EnemyController's +0x48 word, clears its +0x50 word and increments the
shared PlayerTable counter. Controller and record lookups remain separate,
including native index zero. The enclosing Player state frame keeps its real
void enter_death_state() call and remains nonexact.

## Compiler and independent ownership evidence

The Enemy setter is a genuine one-bit assignment in the existing flags word.
A raw mask/or expression has the same 45-byte length but reverses the native
operand evaluation and registers. Naming bit 5 in the existing bitfield view
reproduces all 45 bytes without changing the flags object's width or offsets.
The complete Enemy traversal preserves its iterator registrations and cleanup.

The first correctly typed death candidate has two extra NOPs. An explicit
conditional query statement emits one after the dialogue call; the native
empty condition retains the call without that statement boundary. A separate
animation-binding scope emits another before binding. Grouping the complete
state/effect transition into one phase ends it at the native post-bind NOP.
The two typed Option range sweeps preserve their original 300-byte stride,
separate begin/end calls and current-element locals. The final root matches
all 663 bytes, 189 heads and 43 independently bound fields.

The notification cleanup at `0x00568380` contains eight code bytes and five
owned INT3 bytes. Its handler is 39 bytes at `0x0056838D`; the complete 44-byte
unwind/FuncInfo contribution is at `0x005A9E30`. Their joint code/metadata
location is unique, with both HIGHLOW fields replayed independently of the
caller's handler operand. Ghidra leaves the cleanup undefined; its two decoded
instructions still compare completely. All twelve roots and the handler agree
with the attested instruction exports and complete internal branch targets.
This graph is already owned by LaserController::draw. Keep its canonical
units and ledger rows; the new provider replays its full folded contributions
in the ownership proof, without a second physical unit or byte credit.
Other existing folded helpers also receive no extra physical credit.

Evidence is `.analysis/gpt61-player-death/`: frozen `inputs/`, `native.txt`,
`counters.txt`, `interfaces.txt`, `eh.txt` and attestation logs;
`scoped-build.log`, `diff.log`, `prove.py`, `proof.log`, `items.json`, `eh.json`
and `prepare-publication.log`. DirectPhases.cpp retains the useful failed scope
and mask expressions. Keep Protocol-private.obj and its receipt under the
matching build directory.

## Canonical publication and caller proof

The canonical source owner is src/PlayerDeathProtocol.cpp, with
build/gpt61-player-death-publication/Protocol.obj. The six shared changes are
Enemy.hpp, EnemyState.hpp, EnemyController.hpp, PlayerRecord.hpp, Session.hpp
and ItemResourceOwners.hpp: new nonvirtual interfaces and the observed bitfield
view. Captured includes select 763 old units / 155 providers. Twelve new
physical roots make 775 units in 156 providers; fresh locked builds and complete
canonical relocation replay pass all 775/775. The folded EH code keeps the
existing LaserController::draw manifest units and ledger rows.

All 155 old providers and seven valid private contexts conserve complete
runtime bytes and relocation identities. The complete public provider also
preserves the private runtime. All 1,868 protected files and the four original
isolated ABI header contexts retain their hashes.

The enclosing Player state-frame call at `0x004F794D`, COFF field +0x51E,
independently reaches the proven `0x004F8420` death owner. Its full 4,072-byte
context retains all 3,256 ordinary bytes, 204 relocation sites and 1,028 code
heads. Other parent bindings remain open. The retained caller proof is
`.analysis/gpt61-player-death/prove-state-caller.py`.

Publication evidence is `.analysis/gpt61-player-death-publication/`:
`old.json`, `items.json`, `contexts.json`, `replay.log`, `contexts.log`,
`canonical-proof.log`, `state-caller-proof.log`, `products-proof.log` and
`accept.log`. Final documentation and closed-artifact cleanup add zero replay
units.
