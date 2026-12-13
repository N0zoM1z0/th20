#include "EffectLineStone2.hpp"
#include "Animation.hpp"
#include "AnimationDrawDetailedOwner.hpp"
#include "AnimationQuadSubmitOwner.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "GameRandom.hpp"
#include "NativeRendererRandomPulse.hpp"
#include "NativeAnimationFadeConfig86.hpp"
#include "Angle.hpp"
#include "Player.hpp"

namespace th20 {
extern GameRandom progress_random;
void polar2(Vector2& destination, float direction, float length);
}

using namespace th20;

EffectLineStone2Inf::EffectLineStone2Inf(Animation* owner)
    : AnimationCallback(owner), angle(0.0f), turn(0.0f), token(0), follow_player(true) {}

std::int32_t EffectLineStone2Inf::update() {
    if (timer.less_than(80)) {
        if (timer.changed()) {
            const std::int32_t frame = timer;
            if (frame >= 70) {
                for (std::int32_t i = 0; i < 80; ++i) {
                    const std::uint32_t fade = static_cast<std::uint8_t>(static_cast<float>(colors[i].channels.alpha) /
                        (progress_random.unit() * 2.0f + 2.0f));
                    auto& alpha = colors[i].channels.alpha;
                    const std::uint8_t old_alpha = alpha;
                    alpha = old_alpha - fade;
                }
            }
            if (player(0) && follow_player) animation->set_position(player(0)->position_ref());
        }
    } else {
        return 1;
    }
    timer++;
    return 0;
}

std::int32_t EffectLineStone2Inf::draw() {
    reinterpret_cast<AnimationQuadSubmitOwner*>(current_animation_pool)->bind_native_texture_state(animation);
    Vector3 position;
    animation->position(position);
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_vertex_line_43d1a0(
        timer, reinterpret_cast<const Vector2*>(&position), points.data(), &colors[0].value);
    return 0;
}

std::int32_t EffectLineStone2Inf::configure(const EffectParameters& parameters, std::int32_t id) {
    token = id;
    points[0].x = 0.0f;
    points[0].y = 0.0f;
    turn = parameters.scalar_1c;
    origin = parameters.vector_00;
    follow_player = parameters.enabled;
    angle = parameters.scalar_18;
    timer = 1;
    std::int32_t tail = 0;
    for (std::int32_t i = 0; i < 80; ++i) {
        const std::int32_t index = 80 - i - 1;
        colors[index].channels.red = 255;
        colors[index].channels.blue = (80 - i) * 3;
        colors[index].channels.green = reinterpret_cast<NativeRendererRandomPulse*>(&progress_random)->random_byte_449d20();
        colors[index].channels.alpha = (80 - i) * 3;
        if (index <= 40) {
            colors[index].channels.alpha = 255 - (tail << 5);
            ++tail;
        }
        if (index < 8) colors[index].channels.alpha = static_cast<std::uint8_t>(i << 5);
        if (index > 63) {
            polar2(points[index], angle, 8.0f);
            angle = add_angles(angle, turn);
        } else {
            const float length = progress_random.unit() * 1.0f + 4.0f;
            polar2(points[index], angle, length);
            angle = add_angles(angle, turn - progress_random.radians() * 0.1f);
        }
        if (index < 79) points[index] += points[index + 1];
    }
    animation->set_position(parameters.vector_00);
    animation->set_layer(5);
    reinterpret_cast<NativeAnimationFadeConfig86*>(animation)->interpolate_channel_438c60(80,0,255,0);
    return 0;
}

namespace th20 {
extern template EffectLineStone2Inf* DiagnosticAllocator::allocate_object<EffectLineStone2Inf, Animation*>(const char*, Animation*);

std::int32_t __cdecl spawn_line_stone2_effect(Animation* animation, const EffectParameters* parameters, std::int32_t token) {
    auto* effect = process_allocator->allocate_object<EffectLineStone2Inf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\efflinestone2.cpp:145 EffectLineStone2Inf", animation);
    return effect->configure(*parameters, token);
}
}
