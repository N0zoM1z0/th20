#include "Player.hpp"
#include "EnemyController.hpp"
#include "DamageRegion.hpp"
#include "SoundInf.hpp"
#include "GameRandom.hpp"
#include "PlayerShotRecord.hpp"
#include "CollisionGeometry.hpp"
namespace th20 {
extern SoundInf process_sound;
extern GameRandom process_bullet_random;
extern const float native_pi, native_negative_pi, native_two;
std::int32_t PlayerShot::initialize_zero_length_mode1(std::int32_t) {
    extent.x = 0.0f;
    process_sound.request_effect_at(20, context->player()->position_ref().x);
    auto* region = damage.resolve();
    if (region) {
        region->set_value_a0(1);
        region->set_length(0.0f);
    }
    flags_3c.bits &= ~1u;
    return 0;
}
std::int32_t PlayerShot::initialize_zero_length_mode4(std::int32_t) {
    extent.x = 0.0f;
    process_sound.request_effect_at(20, context->player()->position_ref().x);
    auto* region = damage.resolve();
    if (region) {
        region->set_value_a0(4);
        region->set_length(0.0f);
    }
    flags_3c.bits &= ~1u;
    return 0;
}
std::int32_t PlayerShot::initialize_random_five_degrees(std::int32_t) {
    Angle direction = motion.angle_ref() + process_bullet_random.signed_unit() * native_pi * 5.0f / 180.0f;
    auto& movement = motion;
    movement.set_angle(static_cast<float>(direction));
    return 0;
}
std::int32_t PlayerShot::initialize_nearest_random_five_degrees(std::int32_t) {
    auto* controller = context->enemy_controller();
    auto& position = motion.position_ref();
    handle_a0 = controller->nearest_target(position, 600.0f);
    if (handle_a0.get()) {
        auto* enemy = handle_a0.resolve();
        auto& movement = motion;
        movement.set_angle(geometry::direction_xy(motion.position_ref(), enemy->position_ref()) + process_bullet_random.signed_unit() * native_pi * 5.0f / 180.0f);
    } else {
        auto& movement = motion;
        movement.set_angle(native_negative_pi / native_two);
    }
    return 0;
}
std::int32_t PlayerShot::initialize_random_four_degrees(std::int32_t) {
    auto& movement = motion;
    movement.set_angle(static_cast<float>(motion.angle_ref() + process_bullet_random.signed_unit() * native_pi * native_two / 90.0f));
    return 0;
}
std::int32_t PlayerShot::initialize_record_angle_spread(std::int32_t) {
    auto* record = context->player()->shot_record(record_index);
    auto& movement = motion;
    movement.set_angle(static_cast<float>(motion.angle_ref() + process_bullet_random.signed_unit() * record->launch_spread));
    return 0;
}
} // namespace th20
