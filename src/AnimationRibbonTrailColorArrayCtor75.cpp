#include "Vector2.hpp"
#include "NativeRibbonTrailGroup.hpp"
#include <memory>
namespace th20 {
void construct_native_trail_colors_64(std::array<AnimationHandle,64>& cells) {
    std::construct_at(&cells);
}
void construct_ribbon_points_64(std::array<Vector2,64>& points) {
    std::construct_at(&points);
}
}
