// EffectMenuWindowInf construction, frame update, drawing, close event and
// effect-table factory (original effmenuwindow.cpp).
#include "EffectMenuWindow.hpp"
#include "Animation.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "Vector2.hpp"
#include "WindowState.hpp"

namespace th20 {

extern template EffectMenuWindowInf* DiagnosticAllocator::allocate_object<
    EffectMenuWindowInf, Animation*>(const char*, Animation*);

EffectMenuWindowInf::EffectMenuWindowInf(Animation* owner)
    : AnimationCallback(owner) {}

std::int32_t EffectMenuWindowInf::update() {
    if (close_timer.greater_than(0)) {
        close_timer--;
        if (close_timer.at_most(0)) return -1;
    }
    frame_timer++;
    return 0;
}

std::int32_t EffectMenuWindowInf::draw() {
    const float width =
        size.x * animation->scale_x_value() * (window_state.scale_value() * 0.5f);
    const float height =
        size.y * animation->scale_y_value() * (window_state.scale_value() * 0.5f);
    Vector3 origin;
    reinterpret_cast<AnimationQuadSubmitOwner*>(current_animation_pool)
        ->bind_native_texture_state(animation);
    animation->position(origin);
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_shape_43a2b0(
        origin.x, origin.y, width, height, 8.0f, 0.0f, 64, color.get(), color.get());
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_shape_43ab20(
        origin.x, origin.y, width - 8.0f, height - 8.0f, 8.0f, 6.0f, 0.0f, 32,
        0xFF808080u, 0xFFC0C0C0u);
    return 0;
}

std::int32_t EffectMenuWindowInf::interrupt(std::int32_t event) {
    switch (event) {
    case 1: {
        // Shrink to nothing and slide back to the stored position over 20 frames.
        animation->interpolate_scale_range(
            20, 4, {animation->scale_x_value(), animation->scale_y_value()}, {0.0f, 0.0f});
        animation->interpolate_position(20, 4, animation->position_ref(), position);
        close_timer = 20;
        break;
    }
    }
    return 0;
}

std::int32_t EffectMenuWindowInf::configure(const EffectParameters& parameters, std::int32_t) {
    position = parameters.vector_00;
    size = parameters.vector_0c;
    color = parameters.color;
    frame_timer = 0;
    animation->set_layer(0x23);
    animation->set_scale_mode(2);
    return 0;
}

std::int32_t __cdecl spawn_menu_window_effect(
    Animation* animation, const EffectParameters* parameters, std::int32_t token) {
    EffectMenuWindowInf* const effect =
        process_allocator->allocate_object<EffectMenuWindowInf, Animation*>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\effmenuwindow.cpp:93 "
            "EffectMenuWindowInf",
            animation);
    return effect->configure(*parameters, token);
}

} // namespace th20
