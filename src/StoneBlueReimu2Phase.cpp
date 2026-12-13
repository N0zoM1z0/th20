#include "StoneBlueReimu2.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "AnimationHandleSetFlag0Recursive.hpp"

namespace th20 {
extern const float native_eight_56d7bc;
extern const float native_frame_origin_y;
extern const float native_screen_rect_inner_width_384_56cda4;
extern const float blue_reimu2_phase_follow_rate;
extern const float blue_reimu2_phase_center_offset;

} // namespace th20

using namespace th20;

int StoneBlueReimu2Inf::update_phase() {
    if (timer_14.at_most(0)) {
        return 1;
    } else {
        set_animation_handle_flag0_recursively(&phase_animation);
        player_record(0)->set_field_4c(
            (player_record(0)->clamped_field_50() * static_cast<std::int32_t>(timer_14)) /
            weapon_phase_duration());
        float target_y = player(0)->position_ref().y + native_eight_56d7bc;
        if (target_y < native_frame_origin_y)
            target_y = native_frame_origin_y;
        phase_y -= (phase_y - target_y) * blue_reimu2_phase_follow_rate;
        Vector3 center(0.0f, phase_y, 0.0f);
        phase_animation.set_position_forward(center);
        Vector3 dimensions(native_screen_rect_inner_width_384_56cda4, native_frame_origin_y, 0.0f);
        center.y += blue_reimu2_phase_center_offset;
        bullet_controller(0)->cancel_in_rectangle(center, dimensions, 0.0f, 0, 0);
        laser_controller(0)->cancel_in_rectangle(center, dimensions, 0.0f, 0, 0);
    }
    timer_14--;
    return 0;
}

int StoneBlueMarisa2Inf::update_phase() {
    if (timer_14.at_most(0)) {
        return 1;
    } else {
        set_animation_handle_flag0_recursively(&phase_animation);
        player_record(0)->set_field_4c(
            (player_record(0)->clamped_field_50() * static_cast<std::int32_t>(timer_14)) /
            weapon_phase_duration());
        float target_y = player(0)->position_ref().y + native_eight_56d7bc;
        if (target_y < native_frame_origin_y)
            target_y = native_frame_origin_y;
        phase_y -= (phase_y - target_y) * blue_reimu2_phase_follow_rate;
        Vector3 center(0.0f, phase_y, 0.0f);
        phase_animation.set_position_forward(center);
        Vector3 dimensions(native_screen_rect_inner_width_384_56cda4, native_frame_origin_y, 0.0f);
        center.y += blue_reimu2_phase_center_offset;
        bullet_controller(0)->cancel_in_rectangle(center, dimensions, 0.0f, 0, 0);
        laser_controller(0)->cancel_in_rectangle(center, dimensions, 0.0f, 0, 0);
    }
    timer_14--;
    return 0;
}
