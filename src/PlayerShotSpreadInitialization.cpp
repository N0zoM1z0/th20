#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "FloatConstants.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "DamageRegion.hpp"
#include "SoundInf.hpp"
#include "GameRandom.hpp"
#include "PlayerShotRecord.hpp"
#include "CollisionGeometry.hpp"
namespace th20 {
extern SoundInf process_sound;
extern GameRandom script_random;
std::int32_t ShotInf::initialize_beam_hit_each_frame(std::int32_t) {
    extent.x = 0.0f;
    process_sound.request_effect_at(sound_effect::player_beam_loop, context->player()->position_ref().x);
    auto* region = damage.resolve();
    if (region) {
        region->set_hit_interval(1);
        region->set_length(0.0f);
    }
    flags.bits &= ~player_shot_flag::syncs_damage_region;
    return 0;
}
std::int32_t ShotInf::initialize_beam_hit_every_fourth_frame(std::int32_t) {
    extent.x = 0.0f;
    process_sound.request_effect_at(sound_effect::player_beam_loop, context->player()->position_ref().x);
    auto* region = damage.resolve();
    if (region) {
        region->set_hit_interval(4);
        region->set_length(0.0f);
    }
    flags.bits &= ~player_shot_flag::syncs_damage_region;
    return 0;
}
std::int32_t ShotInf::initialize_random_five_degrees(std::int32_t) {
    Angle direction = motion.angle_ref() + script_random.signed_unit() * constants::pi * 5.0f / 180.0f;
    auto& movement = motion;
    movement.set_angle(static_cast<float>(direction));
    return 0;
}
std::int32_t ShotInf::initialize_nearest_random_five_degrees(std::int32_t) {
    auto* controller = context->enemy_controller();
    auto& position = motion.position_ref();
    target = controller->nearest_target(position, 600.0f);
    if (target.get()) {
        auto* enemy = target.resolve();
        auto& movement = motion;
        movement.set_angle(geometry::direction_xy(motion.position_ref(), enemy->position_ref()) + script_random.signed_unit() * constants::pi * 5.0f / 180.0f);
    } else {
        auto& movement = motion;
        movement.set_angle(constants::negative_pi / constants::two);
    }
    return 0;
}
std::int32_t ShotInf::initialize_random_four_degrees(std::int32_t) {
    auto& movement = motion;
    movement.set_angle(static_cast<float>(motion.angle_ref() + script_random.signed_unit() * constants::pi * constants::two / 90.0f));
    return 0;
}
std::int32_t ShotInf::initialize_record_angle_spread(std::int32_t) {
    auto* record = context->player()->shot_record(record_index);
    auto& movement = motion;
    movement.set_angle(static_cast<float>(motion.angle_ref() + script_random.signed_unit() * record->launch_spread));
    return 0;
}
} // namespace th20
