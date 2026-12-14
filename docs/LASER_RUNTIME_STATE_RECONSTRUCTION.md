# Laser-owned runtime state and allocation boundary

`LaserRuntimeState::LaserRuntimeState` at `0x004C8240` now matches its complete
118-byte body. The two Vector3 constructors, Vector2 constructor, four float
stores, two integer stores and final four-byte aggregate flag clear all agree.
Its original 0x3C layout and three independently bound constructor relocations
are preserved. The three exact hit-record producers identify the final word
at +0x38 through real flag masks; see
[the record construction and virtual output protocol](LASER_HIT_RECORD_RECONSTRUCTION.md).

The shared allocation factory at `0x004C7FD0` is exact (unit
`laser_runtime_state_allocate`). Its native 67-byte body requests 0x3C bytes,
calls the shared 31-byte compiler `__autoclassinit2` at `0x0040C080`, and
invokes this constructor. Line and Infinite store the result at Laser+0x6D8;
the Laser destructor releases it.

MSVC 19.44 `/sdl` emits that pre-clear only for a `class`-key type that has a
pointer member directly or through a `class`-key member. Probes in
`.analysis/claude-laser/` show that a `struct` key, a `struct` with private
members, or pointers inside a `struct`-key member never emit it. The type is
therefore declared `class LaserRuntimeState` with `void* field_30`. No TH20
code reads or writes +0x30 or +0x34 outside the constructor: every +0x6D8
access belongs to the Laser lifetime, initializers, hit-record builders and
player collisions, and none touches those words. A pointer at +0x34 instead
emits identical bytes, so the choice of +0x30 is a naming convention, not a
recovered field identity. The class key changes the mangled names of the
factory, the release template and the three `build_hit_records` overrides;
the manifest uses the new names.

Private controls in `.analysis/gpt61-laser-runtime/` narrow that question:

- A defaulted constructor with member initializers retains the 118-byte
  constructor but emits direct memset in a 73-byte factory.
- An explicit class with aggregate integer flags retains the constructor
  but produces a 57-byte factory.
- A direct pointer tail permits the class preclear and 67-byte factory, but
  fails ten constructor bytes. The record producers independently use that
  tail as flags, so the pointer hypothesis is not maintained.
- A nested aggregate pointer tail preserves the constructor but still omits
  the native factory preclear.

Further controls in `.analysis/gpt61-runtime-preclear/` jointly reproduce the
118-byte constructor, 67-byte allocator and 31-byte compiler helper. A class
with a direct `void*` at either +0x30 or +0x34 emits all three complete native
contributions under the existing locked `/Od /fp:strict /sdl /EHsc` profile.
The existing operator-new, constructor and shared-helper anchors resolve all
seven relocations. Attested direct-call references list this allocator as the
sole constructor caller, with Line and Infinite initialization calling it.

These two candidates leave the final flags word intact, but their identical
output cannot identify which neutral word has pointer type (see above). The reviewed
record builders and collision consumers do not resolve that choice. Seek an
independent use of +0x30/+0x34 or another supported preclear trigger before
changing the public type. The maintained integer fields and aggregate flags
remain unchanged; the allocator receives no exact credit from these controls.
`LaserRuntimeState` remains trivially destructible, and its release path
retains the ordinary destroy-at protocol and shared allocator lock.

A later complete reference query, including non-call references, still finds
only the allocator as constructor user and the same two allocation callers.
The neighboring 67-byte factory at `0x004C80E0` instead constructs the 88-byte
LaserController; it does not distinguish the RuntimeState tail fields. Its
[creation protocol](LASER_CONTROLLER_CREATION_EXACT.md) is a separate owner.
The attested query is retained in `.analysis/gpt61-controller-creation/`.
