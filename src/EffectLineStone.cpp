#include "EffectLineStone.hpp"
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

EffectLineStoneInf::EffectLineStoneInf(Animation* owner)
    : AnimationCallback(owner), angle(0.0f), turn(0.0f), token(0) {}

std::int32_t EffectLineStoneInf::update() {
    if (timer.less_than(80)) {
        if (timer.changed()) {
            const std::int32_t frame = timer;
            if (frame >= 50) {
                for (std::int32_t i = 0; i < 80; ++i) {
                    const std::uint32_t fade = static_cast<std::uint8_t>(static_cast<float>(colors[i].channels.alpha) /
                        (progress_random.unit() * 4.0f + 8.0f));
                    auto& alpha = colors[i].channels.alpha;
                    const std::uint8_t old_alpha = alpha;
                    alpha = old_alpha - fade;
                }
            }
            if (frame < 16) {
                polar2(points[frame], angle, 8.0f);
                angle = add_angles(angle, turn - (static_cast<float>(frame) * turn) / 100.0f);
            } else {
                const float length = progress_random.unit() * 1.0f + 4.0f;
                polar2(points[frame], angle, length);
                angle = add_angles(angle, turn - progress_random.radians() * 0.1f);
            }
            if (frame > 0) points[frame] += points[frame - 1];
            if (player(0)) animation->set_position(player(0)->position_ref());
        }
    } else {
        return 1;
    }
    timer++;
    return 0;
}

std::int32_t EffectLineStoneInf::draw() {
    reinterpret_cast<AnimationQuadSubmitOwner*>(current_animation_pool)->bind_native_texture_state(animation);
    Vector3 origin;
    animation->position(origin);
    reinterpret_cast<AnimationDrawDetailedOwner*>(current_animation_pool)->draw_vertex_line_43d1a0(
        timer, reinterpret_cast<const Vector2*>(&origin), points.data(), &colors[0].value);
    return 0;
}

std::int32_t EffectLineStoneInf::configure(const EffectParameters& parameters, std::int32_t id) {
    token = id;
    points[0].x = 0.0f;
    points[0].y = 0.0f;
    turn = parameters.scalar_1c;
    angle = parameters.scalar_18;
    timer = 1;
    std::int32_t tail = 0;
    for (std::int32_t i = 0; i < 80; ++i) {
        colors[i].channels.red = 255;
        colors[i].channels.blue = (80 - i) * 3;
        colors[i].channels.green = reinterpret_cast<NativeRendererRandomPulse*>(&progress_random)->random_byte_449d20();
        colors[i].channels.alpha = (80 - i) * 3;
        if (i >= 40) {
            colors[i].channels.alpha = 255 - (tail << 5);
            ++tail;
        }
        if (i < 8) colors[i].channels.alpha = static_cast<std::uint8_t>(i << 5);
    }
    animation->set_position(parameters.vector_00);
    animation->set_layer(5);
    reinterpret_cast<NativeAnimationFadeConfig86*>(animation)->interpolate_channel_438c60(80,0,255,0);
    return 0;
}

namespace th20 {
extern template EffectLineStoneInf* DiagnosticAllocator::allocate_object<EffectLineStoneInf, Animation*>(const char*, Animation*);

std::int32_t __cdecl spawn_line_stone_effect(Animation* animation, const EffectParameters* parameters, std::int32_t token) {
    auto* effect = process_allocator->allocate_object<EffectLineStoneInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\effect\\efflinestone.cpp:139 EffectLineStoneInf", animation);
    return effect->configure(*parameters, token);
}
}
