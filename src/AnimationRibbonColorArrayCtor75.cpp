#include "Vector2.hpp"
// Force the real 60 four-byte PackedColor color array C++20 default ctor.
#include "EffectParameters.hpp"
#include <array>
#include <memory>
namespace th20 {
void construct_ribbon_color_cells(std::array<PackedColor,60>& cells) {
    std::construct_at(&cells);
}
void construct_ribbon_perimeter(std::array<Vector2,60>& points) {
    std::construct_at(&points);
}
}
