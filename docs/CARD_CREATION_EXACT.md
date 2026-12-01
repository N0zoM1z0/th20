# Card creation and callback ownership

`create_card(index)` at `0x00488B20` reconstructs the complete 92-byte Card
factory used by Game loading. It requests the real 200-byte Card owner through
the existing diagnostic allocator, returns null on allocation failure, calls
the 121-byte initialization member and preserves its failure branch, virtual
TaskInfo destruction/release and local-pointer reset. The diagnostic literal
is the target's `card.cpp:641 CardInf` path.

`Card::initialize(index)` at `0x00487B10` binds the Context, publishes this Card
through that Context, registers disabled update/draw callbacks at priorities
40 and 12, resets the real Timer and returns zero. It replaces the borrowed
`NativeCardSetupView` body. The two complete 13-byte C callbacks now accept
the queue's actual `void*` argument and forward their member results. No
function-pointer reinterpretation is needed at registration. These three
already-exact contributions retain their existing credit.

## Class key and compiler-generated preclear

The native allocation member at `0x00486A80` is 73 bytes, including a call
to the shared 31-byte preclear helper at `0x0040C080` before construction.
The former `struct Card` spelling emits only 60 bytes with locked MSVC
19.44.35211 and `/std:c++20 /Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise
/sdl /EHsc`: it omits that call. A private context changing Card to `class`
with explicitly public members, and fixing its forward declarations, naturally
emits the complete 73-byte allocation and the same 31-byte helper. All
allocation bytes and three relocation roles match. No explicit clearing,
artificial constructor or compiler-helper declaration is introduced.

The original RTTI independently spells the owner `.?AVCardInf@@`, supporting
the class key. Maintained Card storage, member visibility and layout remain
the complete owner already established by
[the construction evidence](EXACT_CARD_RECONSTRUCTION.md). The class-key
correction also changes mangled Card pointer/template names, so the Context
and text-payload forward declarations and their captured consumers move
together. The compiler observation applies to this owner and profile. It gives
a concrete hypothesis for other pending 60/73-byte allocation mismatches:
check their native RTTI and actual class definitions before changing them.

## Evidence

Attested native disassembly is `.analysis/gpt61-card-creation/native.asm`;
earlier whole factory/allocation decompilations are
`.analysis/gpt61-game-load-factories/{factories,allocations}.c`.
The complete scope covers five functions: allocation 73, factory 92,
initialization 121 and two 13-byte callbacks. Ghidra omits the unreachable
two-byte jump at `0x00488B53`; the complete comparison retains it and verifies
its destination.

The private class context and receipt are in
`.analysis/gpt61-card-creation/class-context/` and
`build/gpt61-card-creation/Class-context.obj`. `before-class.diff` retains the
preceding public hypothesis. `struct-context/` retains all thirteen repository
headers at the hashes captured by the original 60-byte probe receipt.
`class-proof.log` verifies all five complete
contributions, instruction heads, branches and original PE HIGHLOW fields.
The allocation is independently located from its complete body using the
already-known constructor, operator new and preclear roles before its address
is used in the factory comparison. The shared 27-byte virtual destruction and
97-byte release bodies are also compared completely. Allocation origin stays
unknown; the new authored credit belongs to the 92-byte factory.

The corrected forward declarations expand the captured closure from 76 units
in 18 providers to 593 units in 163 providers. With the two new units,
**595/595 affected-only canonical comparisons pass from 164 fresh providers**.
The canonical factory/allocation object is
`build/gpt61-card-creation/Creation.obj`. Header-only class-key changes also
require this captured closure; a later implementation-only change can replay
the affected source directly.

Of the 163 old providers, 155 retain complete COFF contents apart from
timestamps and literal-label numbers. The other eight retain all runtime
sections and relocation roles except Card's emitted type-descriptor name:
the `U` in `.?AUCard@th20@@` becomes `V`. This corrects its class category;
the original RTTI spelling remains `CardInf`, and complete linked RTTI data
reproduction remains open. SafeSEH handlers and linker directive tokens are
checked by identity; compiler debug/checksum bookkeeping is excluded from
the runtime comparison. All existing EH and padding contributions remain
covered by canonical replay and the complete runtime-section comparison.

The fresh complete VM, Dialogue, Phase, Line, Infinite, Particle and Progress
candidates retain their previous bytes and relocation roles. They remain
nonexact. Draw's captured inputs are unchanged. The complete Stage table
proof also passes again: 2,464 bytes, 156 filename relocations and both checked
zero-filled process pointers. The target and 982 unaffected canonical
object/receipt files retain their hashes.

Evidence under `.analysis/gpt61-card-creation/` is `replay.log`,
`canonical-proof.log`, `products-check.log`, `runtime-differences.json`,
`stage-proof.log` and `frontier-recheck.log`. Latest affected frontier objects
are in `build/gpt61-card-creation/`. Native jobs ran serially at reduced
scheduling priority; this checkpoint used no whole-graph replay.
