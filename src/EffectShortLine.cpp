#include "EffectShortLine.hpp"
#include "Animation.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "GameRandom.hpp"
#include "Angle.hpp"

namespace th20 {
extern GameRandom progress_random;
void polar2(Vector2& destination, float direction, float length);
void __fastcall set_animation_flag_byte_01_zero(Animation* animation);
}

using namespace th20;

EffectShortLineEffectInf::EffectShortLineEffectInf(Animation* owner)
    : AnimationCallback(owner), angle(0.0f) {}

std::int32_t EffectShortLineEffectInf::update() {
    if (timer.less_than(20)) {
        if (timer.changed()) {
            const std::int32_t frame = timer;
            for (std::int32_t i = 0; i < frame; ++i) {
                if (colors[i].channels.alpha >= 16) {
                    auto& alpha = colors[i].channels.alpha;
                    alpha -= 16;
                } else {
                    colors[i].channels.alpha = 0;
                }
            }
            polar2(points[frame], angle, progress_random.unit() * 8.0f + 1.0f);
            if (frame > 0) points[frame] += points[frame - 1];
            angle = add_angles(angle, progress_random.radians() / 1.0f);
        }
    } else {
        return 1;
    }
    timer++;
    return 0;
}

std::int32_t EffectShortLineEffectInf::draw() {
    reinterpret_cast<AnimationQuadSubmitOwner*>(current_animation_pool)->bind_native_texture_state(animation);
    Vector3 position;
    animation->position(position);
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_vertex_line_43d1a0(
        timer, reinterpret_cast<const Vector2*>(&position), points.data(),
        reinterpret_cast<const std::uint32_t*>(colors.data()));
    return 0;
}

std::int32_t EffectShortLineEffectInf::configure(const EffectParameters& parameters, std::int32_t) {
    points[0].x = 0.0f;
    points[0].y = 0.0f;
    angle = progress_random.signed_range(3.14159265358979323846f);
    timer = 1;
    std::int32_t tail = 0;
    for (std::int32_t i = 0; i < 20; ++i) {
        colors[i].value = parameters.color.get();
        if (i >= 10) {
            colors[i].channels.alpha = 255 - tail * 24;
            ++tail;
        }
    }
    animation->set_position(parameters.vector_00);
    animation->set_layer(19);
    set_animation_flag_byte_01_zero(animation);
    return 0;
}

namespace th20 {
extern template EffectShortLineEffectInf* DiagnosticAllocator::allocate_object<EffectShortLineEffectInf, Animation*>(const char*, Animation*);
std::int32_t __cdecl spawn_short_line_effect(Animation* animation, const EffectParameters* parameters, std::int32_t token) {
    auto* effect = process_allocator->allocate_object<EffectShortLineEffectInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\effshortline.cpp:60 EffectShortLineEffectInf", animation);
    return effect->configure(*parameters, token);
}
} // namespace th20

EffectShortLineEffect2Inf::EffectShortLineEffect2Inf(Animation* owner)
    : AnimationCallback(owner), angle(0.0f) {}

std::int32_t EffectShortLineEffect2Inf::update() {
    if (timer.less_than(30)) {
        if (timer.changed()) {
            const std::int32_t frame = timer;
            for (std::int32_t i = 0; i < frame; ++i) {
                if (colors[i].channels.alpha >= 16) {
                    auto& alpha = colors[i].channels.alpha;
                    alpha -= 16;
                } else {
                    colors[i].channels.alpha = 0;
                }
            }
            polar2(points[frame], angle, progress_random.unit() * 8.0f + 1.0f);
            if (frame > 0) points[frame] += points[frame - 1];
            angle = add_angles(angle, progress_random.radians() / 8.0f);
        }
    } else {
        return 1;
    }
    timer++;
    return 0;
}

std::int32_t EffectShortLineEffect2Inf::draw() {
    reinterpret_cast<AnimationQuadSubmitOwner*>(current_animation_pool)->bind_native_texture_state(animation);
    Vector3 position;
    animation->position(position);
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_vertex_line_43d1a0(
        timer, reinterpret_cast<const Vector2*>(&position), points.data(),
        reinterpret_cast<const std::uint32_t*>(colors.data()));
    return 0;
}

std::int32_t EffectShortLineEffect2Inf::configure(const EffectParameters& parameters, std::int32_t) {
    points[0].x = 0.0f;
    points[0].y = 0.0f;
    angle = progress_random.signed_range(3.14159265358979323846f);
    timer = 1;
    std::int32_t tail = 0;
    for (std::int32_t i = 0; i < 30; ++i) {
        colors[i].value = parameters.color.get();
        if (i >= 15) {
            colors[i].channels.alpha = 255 - tail * 8;
            ++tail;
        }
    }
    animation->set_position(parameters.vector_00);
    animation->set_layer(5);
    set_animation_flag_byte_01_zero(animation);
    return 0;
}

namespace th20 {
extern template EffectShortLineEffect2Inf* DiagnosticAllocator::allocate_object<EffectShortLineEffect2Inf, Animation*>(const char*, Animation*);
std::int32_t __cdecl spawn_short_line2_effect(Animation* animation, const EffectParameters* parameters, std::int32_t token) {
    auto* effect = process_allocator->allocate_object<EffectShortLineEffect2Inf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\effshortline2.cpp:60 EffectShortLineEffect2Inf", animation);
    return effect->configure(*parameters, token);
}
} // namespace th20
