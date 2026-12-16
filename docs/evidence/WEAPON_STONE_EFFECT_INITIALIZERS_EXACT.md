# WeaponStone mesh and particle-ring initialization

Both complete native initializers now match: `initialize_progress_effect` at
`0x005348D0` is 467 bytes, and `initialize_phase_effect` at `0x00534AB0` is
581 bytes. Their shared protocol replaces the 12x12 RenderMesh, resets its
timer, publishes the existing animation callback and creates two 24-particle
rings. Progress uses type 5 at the live Player position; phase uses type 6
and the mode-dependent Player/Weapon position snapshot.

## Source and evidence corrections

The EffectParameters and Angle live in one block after callback publication.
MSVC naturally emits the native NOP at `0x00534945` / `0x00534B81`. Full
comparison also corrects two omissions from the earlier one-byte frontier
descriptions:

- Phase takes the Player-position path first when mode is not 7; mode 7
  branches to the Weapon virtual position reader. The second pointer snapshot
  and the later independent mode query are preserved.
- Progress uses the original diagnostic string
  `weaponstone.cpp:482 RenderMeshInf` at `0x005762D0`. The former
  `effect.cpp:430 SprtID` belongs to another literal at `0x0057002C`.

The initial scoped candidates had the right lengths but retained those two
differences. They are preserved with their whole comparison in
`.analysis/gpt61-weapon-stone-effect-scopes/private-proof.log`. The refined
private sources and subsequent public builds match completely.

Four scalar bindings use independently compared existing consumers: pi and
negative pi from Angle normalization, twenty from Front secondary drawing,
and twenty-four from EnemyState initialization. The actual four-byte values
are checked at those anchors. The roots' own fields do not solve their
relocation targets; diagnostic strings are independently located in full.

## Allocation ownership and complete comparison

MeshResourceAccess.cpp already explicitly instantiates the four-argument
RenderMesh allocator. Both callers now declare that specialization extern,
preserving its canonical C++17 213-byte provider. The private C++20 local
instantiation emitted 145 bytes because four forwarding calls were intrinsic;
it is not substituted for the canonical body. The shared template body stays
in DiagnosticObjectFactories.hpp.

The public comparison covers all 581/467 bytes, 172/134 instructions and
37/33 relocations. Each root has 15 PE HIGHLOW fields and a unique whole-body
location. Every local jump lands on a reviewed instruction head. Emitted
EffectParameters construction, RenderMesh deletion/release, lock guards,
mutex-address and ownership-level helpers also pass complete comparisons.
The unchanged SDK mutex lock63/unlock28 still need independent `__Mtx_lock`,
`__Mtx_unlock` and `_Throw_Cpp_error` bindings; they receive no exact credit.

Only two new source providers are built and replayed: `2/2` complete units,
adding 1,048 authored bytes without new source-present mappings. The target
and all 1,358 existing canonical files retain their hashes. Six remaining
frontier objects, receipts and source/include closures are unchanged and reuse
their prior evidence. No shared header or existing canonical provider changes.

The old frontier objects retain all other runtime bytes and roles, after
accounting for the corrected progress literal and removal of the local
allocator, its class preclear and associated EH support. `.voltbl` differences
are linker-removed metadata (`IMAGE_SCN_LNK_REMOVE`), retained in the snapshots.

Evidence is `.analysis/gpt61-weapon-stone-effect-scopes/`: attested `native.asm`,
`refined-proof.log`, `canonical-proof.log`, `replay.log`, `products-check.log`,
the runtime removal records and `before/`. Canonical objects and fresh receipts
are `build/gpt61-weapon-stone-effect-scopes/Phase.obj` and `Progress.obj`.
