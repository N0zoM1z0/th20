// Polygon segment constructor. The 61-element Vector2 and PackedColor arrays
// are default-constructed before the 62-float radius array is zeroed. The
// constructor is noexcept and compiled without /EHsc. Only radius is
// value-initialized; value-initializing all three would add early memset calls.
#include "PolygonSegment.hpp"
namespace th20 {
PolygonSegment::PolygonSegment() noexcept : radius{} {}
} // namespace th20
