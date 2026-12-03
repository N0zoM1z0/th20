// EffectShortLineEffect3Inf construction, update, drawing and effect-table
// factory (original effshortline3.cpp).
#include "EffectShortLine3.hpp"
#include "Animation.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

extern template EffectShortLineEffect3Inf* DiagnosticAllocator::allocate_object<
    EffectShortLineEffect3Inf, Animation*>(const char*, Animation*);

EffectShortLineEffect3Inf::EffectShortLineEffect3Inf(Animation* owner)
    : AnimationCallback(owner) {}

std::int32_t EffectShortLineEffect3Inf::update() {
    if (timer.at_least(60)) return 1;
    timer++;
    return 0;
}

std::int32_t EffectShortLineEffect3Inf::draw() {
    reinterpret_cast<AnimationQuadSubmitOwner*>(current_animation_pool)
        ->bind_native_texture_state(animation);
    Vector3 origin;
    animation->position(origin);
    for (auto& segment : segments) {
        segment.draw(&origin, timer.less_than(30) ? 0 : timer.minus(30),
                     timer.less_than(30) ? static_cast<std::int32_t>(timer) : 60 - timer);
    }
    return 0;
}

void ShortLine3Segment::draw(const Vector3* origin, std::int32_t start, std::int32_t count) {
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_vertex_line_43d1a0(
        count, reinterpret_cast<const Vector2*>(origin), points.data() + start,
        reinterpret_cast<const std::uint32_t*>(colors.data() + start));
}

std::int32_t __cdecl spawn_short_line3_effect(
    Animation* animation, const EffectParameters* parameters, std::int32_t token) {
    EffectShortLineEffect3Inf* const effect =
        process_allocator->allocate_object<EffectShortLineEffect3Inf, Animation*>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\effshortline3.cpp:83 "
            "EffectShortLineEffect3Inf",
            animation);
    return effect->configure(*parameters, token);
}

} // namespace th20
