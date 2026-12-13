#include "EffectStoneGaugeLine.hpp"
#include "Animation.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "GameRandom.hpp"
#include "NativeAnimationFadeConfig86.hpp"
#include "Player.hpp"
#include "WindowState.hpp"
#include "ScalarMath.hpp"
#include "CollisionGeometry.hpp"
#include <algorithm>

namespace th20 {
extern GameRandom progress_random;

float Timer::fraction_scaled(float divisor) const {
    return current_fraction / divisor;
}

Vector2 Vector2::operator/(float divisor) const {
    return Vector2(x / divisor, y / divisor);
}

void normalize_to_length_xy(Vector2& destination, const Vector2& input, float length) {
    float magnitude = scalar_math::square_root(input.x * input.x + input.y * input.y);
    if (geometry::absolute(magnitude) < 0.01f) {
        destination = input * length;
    } else {
        destination = (input / magnitude) * length;
    }
}
}

using namespace th20;

EffectStoneGaugeLineInf::EffectStoneGaugeLineInf(Animation* owner)
    : AnimationCallback(owner), amplitude(0.0f), token(0) {}

std::int32_t EffectStoneGaugeLineInf::update() {
    if (timer.less_than(60)) {
        if (timer.changed()) {
            std::shift_right(points.begin(), points.end(), 1);
            if (timer.at_most(30)) offset += drift / 30.0f;
            Vector2 lateral(drift.y, drift.x);
            Vector2 wave;
            float factor = timer.less_than(6) ? timer.fraction_scaled(6.0f)
                : timer.greater_than(30) ? 0.0f
                : timer.at_least(24) ? static_cast<float>(30 - static_cast<int>(timer)) / 6.0f : 1.0f;
            normalize_to_length_xy(wave, lateral,
                scalar_math::sine(angle) * amplitude * factor * (window_state.scale_value() * 0.5f));
            if (timer.at_most(30)) angle += 3.1415927410125732f / 15.0f;
            points[0] = offset + wave;
        }
        if (player(0)->position_ref().x < -168.0f && player(0)->position_ref().y > 320.0f) {
            for (auto& color : colors) {
                if (color.channels.alpha >= 32) color.channels.alpha = 32;
            }
        }
    } else {
        return 1;
    }
    timer++;
    return 0;
}

std::int32_t EffectStoneGaugeLineInf::draw() {
    reinterpret_cast<AnimationQuadSubmitOwner*>(current_animation_pool)->bind_native_texture_state(animation);
    Vector3 position;
    animation->position(position);
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_vertex_line_43d1a0(
        30, reinterpret_cast<const Vector2*>(&position), points.data(), &colors[0].value);
    return 0;
}

std::int32_t EffectStoneGaugeLineInf::configure(const EffectParameters& parameters, std::int32_t id) {
    token = id;
    points[0].x = 0.0f;
    points[0].y = 0.0f;
    {
        angle = parameters.scalar_18;
        timer = 1;
    }
    int alpha = 255;
    for (auto& color : colors) {
        alpha -= 8;
        color = parameters.color;
        color.channels.alpha = static_cast<std::uint8_t>(alpha);
    }
    points.fill({0.0f,0.0f});
    {
        animation->set_position(parameters.vector_00);
    }
    drift = Vector2{parameters.vector_2c.x * window_state.scale_value() * 0.5f,
                    parameters.vector_2c.y * window_state.scale_value() * 0.5f};
    offset = Vector2(0.0f,0.0f);
    animation->set_layer(5);
    reinterpret_cast<NativeAnimationFadeConfig86*>(animation)->interpolate_channel_438c60(30,0,255,0);
    animation->set_layer(34);
    animation->set_scale_mode(2);
    animation->set_flag_byte_01(1);
    amplitude = progress_random.unit() * 16.0f + 8.0f;
    angle = progress_random.radians();
    return 0;
}

namespace th20 {
extern template EffectStoneGaugeLineInf* DiagnosticAllocator::allocate_object<EffectStoneGaugeLineInf, Animation*>(const char*, Animation*);
std::int32_t __cdecl spawn_stone_gauge_line_effect(Animation* animation, const EffectParameters* parameters, std::int32_t token) {
    auto* effect = process_allocator->allocate_object<EffectStoneGaugeLineInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\effstonegaugeline.cpp:130 EffectStoneGaugeLineInf", animation);
    return effect->configure(*parameters, token);
}
}
