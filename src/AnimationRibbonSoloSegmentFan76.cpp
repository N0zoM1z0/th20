// Original complete 76B single-segment ribbon TRIANGLEFAN wrapper.
// Native 60-vertex fan, packed color cells +0x1E0 and Motion base +0x00.
#include "NativeRibbonSoloGroup.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Vector3.hpp"
#include "Vector2.hpp"
#include <cstdint>
namespace th20 {
void NativeRibbonSegment::draw_45dae0(const FVector* position) {
    auto* const color_array = &color_cells_1e0;
    const std::uint32_t* const colors = &(*color_array)[0].value;
    const Vector2* const points = perimeter_00._Unchecked_begin();
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_vertex_fan_43cb70(
        60, reinterpret_cast<const Vector2*>(position), points,
        colors);
}
} // namespace th20
