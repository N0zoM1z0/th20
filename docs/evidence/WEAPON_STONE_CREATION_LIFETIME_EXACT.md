# WeaponStone creation and destruction

The 82-byte creation entry at 0x00534DD0 and 274-byte WeaponStoneInfo
destructor at 0x00532970 now have complete exact units. The same two source
providers reproduce the 135-byte allocation, 49-byte scalar deleting entry
and complete allocation EH graph. Six units compare 597 code/alignment
bytes; creation and destruction add 356 authored bytes. Allocation origin
remains pending, and compiler contributions receive no authored credit.

## Creation and failure ownership

`scene_resources::create_weapon_stone(index)` allocates through the real
`DiagnosticAllocator::allocate_object<WeaponStoneInfo>` with the original
`weaponstone.cpp:256 WeaponStoneInf` diagnostic. It directly calls the
237-byte initializer, preserving the native absence of an allocation-null
check before that call. Success returns the owner. Initialization failure
conditionally releases it as TaskInfo, clears the local pointer and returns
null. Adding an early allocation guard would change this native protocol.

The SDK TaskInfo destruction helper dispatches virtually with deleting flag
zero. The allocator then frees storage under its existing lock. Thus failure
runs the actual most-derived destructor without requesting a second storage
release from the scalar deleting wrapper.

The creation extent contains 28 instructions, including the unreachable
two-byte jump at 0x00534DF9. Ghidra's function listing omits that head; complete
byte comparison and control-flow traversal retain it.

## Real destruction order

The destructor releases and clears Weapon pointers +0x28, +0x2C, +0x30 and
+0x34, then releases and clears RenderMesh +0x40. It emits the original
`shitdown WeaponStoneInf\n` diagnostic at 0x0057625C, removes update and draw
nodes, and calls `release_file_slot_44c430(23)`. Natural C++ base destruction
then invokes TaskInfo's real destructor.

This file-slot release differs from transition retirement's animation-retire
wrapper. The destructor does not clear the Session Context slot. Both details
are retained. The initial private candidate used `shutdown`; independent
literal lookup rejected it, exposing the original diagnostic's spelling.
The failed source remains as
`.analysis/gpt61-weapon-stone-lifetime/Lifetime-shutdown.cpp`; its superseded
object and receipt are disposable.

All 76 destructor instructions match. Its complete COFF contribution also
owns five INT3 bytes after the return, so the canonical unit compares 279
bytes. The remaining alignment before the next function is outside that
contribution. The scalar deleting entry matches all 49 bytes: destruction is
unconditional; flag bit zero controls sized delete for the actual 0x84-byte
owner, and the entry returns the receiver.

## Allocation, EH and virtual dispatch evidence

The existing `class WeaponStoneInfo` declaration naturally emits the native
31-byte compiler preclear from the shared `new T(...)` allocation body. The
native RTTI string `.?AVWeaponStoneInf@@` independently identifies the class
tag at 0x005B6200. No explicit clear or assembly is added.

The constructor keeps its maintained potentially throwing call contract.
Allocation retains an 18-byte construction-failure cleanup plus five owned INT3 bytes at
0x0056B0E0,
29-byte handler at 0x0056B0F7 and 44-byte metadata contribution at 0x005ABDE0.
The proof locates cleanup using its independently bound delete call, matches
the full self-referential metadata and then locates the handler. Only after
that graph is unique does it bind the allocation's handler relocation.
Every byte and both metadata HIGHLOW fields are compared.

These two compiler entries were missing from the provisional function
inventory. The attested range defines the handler's instructions but omits
the cleanup heads. Complete locked-target decoding and the unique compiled
EH graph establish their extents; both are now inventoried as compiler code.
The destructor's shared 29-byte noexcept handler and 36-byte flags-5 record
also match their existing physical owners without duplicate credit.

All three vtable method slots at 0x00576228 match. The compiler emits a weak
vector-deleting reference with search-kind-one scalar fallback; that fallback
is the complete 49-byte entry above. The unchanged constructor provider emits
the same fallback. Original RTTI payload spelling and whole-program link
selection remain separate from these method-slot comparisons.

## Scoped validation and retained evidence

Maintained sources are `src/WeaponStoneCreation.cpp` and
`src/WeaponStoneLifetime.cpp`. No existing source or header changes. Complete
canonical replay passes six units from two fresh providers. Final replay
reuses those receipts after separating the cleanup's eighteen code bytes
from its five owned alignment bytes; the full 23-byte comparison is retained. All emitted
resolvable SDK/deleting helpers are fully compared; the 63/28-byte mutex
internals retain the accepted configuration provider's complete bytes and
roles, with their runtime imports still unanchored.

The target, 1,374 old canonical files and twelve frontier files retain their
hashes. All six frontier receipts remain valid; no frontier or old provider
needs a cold build. Claims remains header-only.

Evidence is under `.analysis/gpt61-weapon-stone-lifetime/`: `native.asm`,
`allocation-eh.asm`, Ghidra logs, `full-private-proof.log`,
`canonical-proof.log`, `replay.log`, `owned-replay.log` and
`products-check.log`. Canonical object
and receipt pairs are `Creation.obj` and `Lifetime.obj` under
`build/gpt61-weapon-stone-lifetime/`. The constructor's existing provider
remains `build/gpt61-player-state-canonical/WeaponStoneInfo.obj`.
