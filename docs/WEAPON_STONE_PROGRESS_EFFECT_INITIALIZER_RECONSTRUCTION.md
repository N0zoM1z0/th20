# `WeaponStoneInfo::initialize_progress_effect()` reconstruction

## Current result

`src/WeaponStoneProgressEffect.cpp` now matches the complete 467-byte native
initializer at `0x005348D0`, through RET at `0x00534AA2`. See
[complete initializer evidence](WEAPON_STONE_EFFECT_INITIALIZERS_EXACT.md)
for all 33 relocations, corrected diagnostic and canonical allocator ownership.

## Behavior

- Release the existing `RenderMesh` through the real process allocator and
  clear the owning pointer.
- Allocate a new 12x12 RenderMesh with the original diagnostic label, surface
  selector zero, and WeaponStoneInfo view index.
- Reset `timer_44` to zero.
- Install the root-animation entry callback through the exact
  `RenderMesh::set_update_callback` wrapper at `0x0052CD50`. The installed
  20-byte entry wrapper at `0x00532720` and its 32-byte callback-object method
  at `0x00532A90` are separately exact in `CORE/EXACT-1203`.
- Construct `EffectParameters` and a zero Angle, copy the current player's
  position into `vector_00`, set the first ring's scalar to `PI/20`, and set
  color to `0xffffc080`.
- Spawn 24 type-5 particle effects while increasing Angle by `(PI*2)/24`.
- Set the second ring's scalar to `-PI/20` and spawn another 24 type-5
  particle effects while decreasing Angle by `(PI*2)/24`.

The 48 particle requests are independent of the RenderMesh vertex update.
The 12x12 mesh geometry is initialized by the separately reconstructed
`WeaponStoneInfo::update_progress_mesh()` routine on the animation callback.

## Resolved source differences

The EffectParameters/Angle block after callback publication naturally emits
the NOP at `0x00534945`. The earlier 466-byte frontier also used the wrong
allocation diagnostic: native code references `weaponstone.cpp:482 RenderMeshInf`,
rather than `effect.cpp:430 SprtID`. Comparing the whole relocated contribution
exposed that separate data error. Both differences are corrected.

## Targeted validation

The locked MSVC C++20 `/Od /Ob0 /GS /Gy /Zl /arch:SSE2 /fp:precise /sdl
/EHsc` build passes the complete canonical comparison. Only this provider
and the related phase initializer are fresh-built; the existing callback,
allocator and all other canonical products retain their prior evidence.
