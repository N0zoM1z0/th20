#include "Vector2.hpp"
#include "NativeRibbonTrailGroup.hpp"
#include <memory>
namespace th20 {
void construct_trail_colors(std::array<PackedColor,64>& cells) {
    std::construct_at(&cells);
}
void construct_trail_points(std::array<Vector2,64>& points) {
    std::construct_at(&points);
}
}
