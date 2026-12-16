# Polygon `drop_view` and STL iterator origins

Thirty native bodies in the polygon dynamics range closure are standard-library contributions. The original polygon update processes a dropped range of a 62-float radius array and a separate 61-element `Vector2` array. Its original `drop_view::begin` calls reach the corresponding array, reference-view, size and distance helpers and iterator operations. The exact compiler controls emit those two concrete types directly from `<array>` and `<ranges>` in the existing implementation.

The pinned parent identifies the two concrete layouts independently of the leaf instructions. Original call sites distinguish the two `begin` branches and element strides down to iterator construction and advance. Attested disassembly, original-only boundary checks and the retained-object comparisons cover all 999 admitted bytes. The private audit in `.analysis/origin-boundary/animation-std-ranges/` records 31 typed native edges from the polygon update and its original range closure.

The float array `begin` at `0x0045FD60` is also the physical destination of an `array<EnemyHandle,16>::begin` call and remains pending as a folded entry. The unmatched drop factory and pipe at `0x0045EFF0` and `0x0045F010` also stay pending. No native build or exact acceptance input changed.
