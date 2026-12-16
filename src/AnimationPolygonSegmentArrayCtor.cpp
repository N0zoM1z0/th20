#include "Vector2.hpp"
// Placement-construction wrappers for the polygon segment triple (0xB7C
// bytes) and its color-cell and perimeter arrays.
#include "PolygonMotionGroup.hpp"
#include "EffectParameters.hpp"
#include <array>
#include <memory>
namespace th20 {
void construct_polygon_segments(std::array<PolygonSegment,3>& segments) {
    std::construct_at(&segments);
}

void construct_polygon_color_cells(std::array<PackedColor,61>& cells) {
    std::construct_at(&cells);
}
void construct_polygon_perimeter(std::array<Vector2,61>& points) {
    std::construct_at(&points);
}
} // namespace th20
