# Actual polygon range contributions

The 827-byte polygon update already uses the native two
`std::views::drop(1)` expressions over its 62-float and 61-Vector2 arrays.
The actual installed MSVC range instantiations now supply the full
canonical iterator and reference-view closure. The former
AnimationPolygonIteratorLeaves.cpp and CxxForwardRefSlot42.cpp compatibility
implementations are removed.

The existing out-of-line utility profile retains the native move/forward
calls. All 32 original canonical units of the polygon dynamics provider
have identical complete code and relocation records under that profile.
The eight migrated physical units now use their real SDK definitions:
ref_view construction at 0x0045ECC0, the two const-iterator increments,
two mutable-iterator increments, folded dereference, and two drop_view
end functions. The former radius-range "begin" name at 0x0045FF00 was
incorrect; this is the actual drop_view::end.

Fifteen additional physical SDK contributions (711 primary bytes) gain
canonical units, including the tuple constructor, range closure, drop
factory and pipe, and the complete ref_view/array end call chains. Their
original source-level roles and independently rooted call destinations
were established in the earlier STL origin reviews. Every new body
matches with those same destinations. The 99-byte tuple constructor
also retains its five original alignment bytes, 29-byte EH handler and
36-byte empty FuncInfo. The compiler's original tuple/forwarding
contributions at shared physical heads are not counted twice.

All 55 units in the single affected provider pass strict replay.
No new authored credit or origin decision is implied by the additional
SDK canonical coverage. The mixed identity at 0x0040B280 still has an
unresolved signed resource-offset role.

Private controls and comparison: .analysis/gptweb-next16/ranges/.
