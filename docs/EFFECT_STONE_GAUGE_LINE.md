# Stone gauge line effect

The native global EffectStoneGaugeLineInf has a 0x19C-byte layout: thirty
Vector2 points, thirty packed BGRA colors, an Angle, amplitude, Timer,
integer token, drift and accumulated offset. The vtable at 0x0056F288
identifies a complete update entry at 0x00467430. The original automated
Ghidra inventory omitted this entry; its physical 993-byte span through
the RET at 0x00467810 is independently bounded by the vtable, native
control flow, and the next function at 0x00467820.

The update shifts the point history by one element when the timer changes.
For the first thirty frames it accumulates one thirtieth of the drift.
The lateral sine displacement has a six-frame rise and a six-frame fall
around the thirty-frame movement interval, and the effect expires at sixty
frames. The original position-dependent alpha ceiling is retained.
Configuration initializes the points, gradient, scaled drift, animation
fade, layer and random amplitude and direction. Both complete bodies,
the draw and factory, and three math/timer leaves match ordinary COFF
under the strict floating-point profile, including every relocation.

The new leaf bindings follow the actual timer fraction and vector divide
members and the small-magnitude normalization branch. The array iterator
begin/end, std::shift_right and fill identities are established by their
complete native bodies, array length/stride and ordinary template code;
their non-relocation bytes also match. They are compiler/library support,
not additional authored coverage. The derived RTTI, vtable, shared
destructor and deleting wrapper independently match.

The constructor is source-present (202 compiled bytes vs. 146 native):
the maintained Angle default constructor declaration allows exceptions,
so this call chain emits a cleanup frame absent from the native body.
The allocator is also source-present (143 vs. 156 bytes), with the same
unresolved native compiler preclear as the preceding line effects.
Neither body receives exact credit. No dummy members, assembly, padding,
or fake exception behavior are introduced to hide those differences.
