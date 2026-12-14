#include "NativeRibbonTrailGroup.hpp"
#include "Animation.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "Vector3.hpp"
#include "Vector2.hpp"
#include <cstdint>
namespace th20 {
std::int32_t NativeRibbonTrailGroup::draw() {
    reinterpret_cast<AnimationQuadSubmitOwner*>(current_animation_pool)->bind_native_texture_state(animation);
    Vector3 position;
    animation->position(position);
    const std::uint32_t* const first_color = &colors_208[0].value;
    const Vector2* const points = vertices_08._Unchecked_begin();
    std::int32_t count = static_cast<std::int32_t>(timer_30c);
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_vertex_line_43d1a0(
        count, reinterpret_cast<const Vector2*>(&position), points,
        first_color);
    return 0;
}
}
