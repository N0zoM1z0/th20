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

The default Angle constructor is a nonthrowing zero initialization.
Marking that declaration and definition noexcept removes the spurious
cleanup frame and matches the complete 146-byte gauge-line constructor
at 0x004672E0. The existing 30-point and 30-color array constructors,
timer, angle and Vector2 members retain their independently established
bindings. All 211 existing units in the directly affected Angle and
gauge-line providers pass scoped replay; the derived RTTI and deleting
wrapper remain exact. The allocator still lacks the original preclear
(143 versus 156 bytes), so it remains source-present without exact
credit.

The compiler evidence and scoped comparisons are retained in
.analysis/gptweb-angle-construction/.
