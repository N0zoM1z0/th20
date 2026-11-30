# Shared Laser virtual and context helpers — exact native boundaries

Line, Curve and Beam inherit the original Base position setter at
`0x004D7D50` (slot `+0x00`), copying three lanes into `Laser+0x58`.
Infinite has its own setter, also updating its parameter record.

All four derived families share the polar method at `0x004D67E0` (slot
`+0x04`), building an offset from the angle at `+0x70` and requested distance,
then adding position. Their implementations are in `src/LaserDerivedDefaults.cpp`,
with Line as the canonical physical-unit owner. Base's own slot is the empty
RET 8 method at `0x00414B60`; see [the dispatch proof](LASER_BASE_DISPATCH_EXACT.md).

The nonvirtual `Laser::select_context` helper at `0x004D7DD0` stores the signed
view index at `+0x6EC` and resolves the matching 0x30-byte Context through the
original `Session::context` accessor, storing the pointer at `+0x6F0`.

## Strict replay receipts

- `Laser::set_position`: 38/38 bytes, no relocations.
- `LaserLineInf::point_at_distance` and its three derived aliases: 66/66 bytes,
  both original `polar` and
  `Vector3::operator+=` destinations match.
- `Laser::select_context`: 54/54 bytes, both original Session global and
  `Session::context` destinations match.

All three functions use the pinned MSVC x86 `/Od /Ob0 /GS /Gy /Zl /arch:SSE2
/fp:precise /sdl /EHsc` profile.
