#include "FloatConstants.hpp"
#include "StoneBlueReimu2.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "AnimationHandleEnableDrawing.hpp"

namespace th20 {
extern const float blue_reimu2_phase_follow_rate;
extern const float blue_reimu2_phase_center_offset;

} // namespace th20

using namespace th20;

int StoneBlueReimu2Inf::OnStoneAttack() {
    if (phase_timer.at_most(0)) {
        return 1;
    } else {
        phase_animation.enable_drawing_recursively();
        player_record(0)->set_weapon_gauge(
            (player_record(0)->clamped_weapon_gauge_max() * static_cast<std::int32_t>(phase_timer)) /
            weapon_phase_duration());
        float target_y = player(0)->position_ref().y + constants::eight;
        if (target_y < constants::two_hundred_twenty_four)
            target_y = constants::two_hundred_twenty_four;
        phase_y -= (phase_y - target_y) * blue_reimu2_phase_follow_rate;
        FVector center(0.0f, phase_y, 0.0f);
        phase_animation.set_position_forward(center);
        FVector dimensions(constants::three_hundred_eighty_four, constants::two_hundred_twenty_four, 0.0f);
        center.y += blue_reimu2_phase_center_offset;
        bullet_controller(0)->cancel_in_rectangle(center, dimensions, 0.0f, 0, 0);
        laser_controller(0)->cancel_in_rectangle(center, dimensions, 0.0f, 0, 0);
    }
    phase_timer--;
    return 0;
}

int StoneBlueMarisa2Inf::OnStoneAttack() {
    if (phase_timer.at_most(0)) {
        return 1;
    } else {
        phase_animation.enable_drawing_recursively();
        player_record(0)->set_weapon_gauge(
            (player_record(0)->clamped_weapon_gauge_max() * static_cast<std::int32_t>(phase_timer)) /
            weapon_phase_duration());
        float target_y = player(0)->position_ref().y + constants::eight;
        if (target_y < constants::two_hundred_twenty_four)
            target_y = constants::two_hundred_twenty_four;
        phase_y -= (phase_y - target_y) * blue_reimu2_phase_follow_rate;
        FVector center(0.0f, phase_y, 0.0f);
        phase_animation.set_position_forward(center);
        FVector dimensions(constants::three_hundred_eighty_four, constants::two_hundred_twenty_four, 0.0f);
        center.y += blue_reimu2_phase_center_offset;
        bullet_controller(0)->cancel_in_rectangle(center, dimensions, 0.0f, 0, 0);
        laser_controller(0)->cancel_in_rectangle(center, dimensions, 0.0f, 0, 0);
    }
    phase_timer--;
    return 0;
}
