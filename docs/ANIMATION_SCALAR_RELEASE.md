# Animation scalar release

The existing natural DiagnosticAllocator::release_object<Animation> instance
in AnimationPoolRelease308.cpp matches all 97 bytes at 0x00447410.
It checks for null, invokes std::destroy_at before acquiring recursive
lock one, then releases the storage with scalar delete while guarded.
The original pool retirement and graphics shutdown callers establish
the game-specific instance independently.

The actual SDK destroy_at adapter at 0x00447860 passes zero to the
compiler's 49-byte scalar deleting wrapper at 0x00449790. That wrapper
calls the independently matched Animation destructor at 0x00449370
and optionally releases sizeof(Animation), 0x5E4 bytes. Both complete
support contributions match; they are library/compiler origin rather
than additional authored coverage.

No handwritten destructor wrapper or additional allocation body is
required. The three canonical units belong to the existing pool
retirement provider.
