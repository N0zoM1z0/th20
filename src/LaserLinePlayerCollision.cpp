#include "GameplayProtocol.hpp"
#include "LaserLineInf.hpp"
#include "LaserRuntimeState.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include "Player.hpp"

namespace th20 {

std::int32_t LaserLineInf::check_player_collision(std::int32_t mode) {
    LaserHitDataInf* record = hit_data;
    body_animation.set_collision_color_mode(0);
    if (((flags >> laser_flag::hit_records_built_bit) & 1u) == 0) {
        if (build_hit_records(nullptr) == 0)
            return 0;
    } else {
        if (((record->flags.word >> laser_hit_flag::has_hit_geometry_bit) & 1u) == 0)
            return 0;
    }
    frame_time_scale = 1.0f;
    FVector center;
    FVector player_position;
    std::int32_t force_graze = 0;
    center = record->center;
    std::int32_t collision = context->player()->collision_rectangle_circle(
        center, record->angle, record->size.y, record->size.x, mode);
    if (collision == 2) {
        player_position = context->player()->position_ref();
    } else if (collision == 0 && force_graze != 0) {
        collision = 2;
    }
    if (collision == 1) {
        FVector size(32.0f, 32.0f, 0.0f);
        cancel_rectangle(context->player()->position_ref(), size, 0.0f, 0, 1);
    } else if (collision == 2) {
        ++graze_frames;
        if (graze_timer % 8 == 0) {
            FVector nearest;
            geometry::nearest_width_segment(center, record->size.x,
                record->angle, player_position, nearest);
            context->player()->record_bullet_graze(nearest, graze_color);
        }
        if (((active_command_words.high >> bullet_command_flag_high::graze_visuals_suppressed_bit) & 1u) == 0) {
            std::int32_t tint = static_cast<std::int32_t>(0xd0u - graze_frames * 2u);
            if (tint > 0xf0)
                tint = 0xf0;
            if (tint < 0x60)
                tint = 0x60;
            body_animation.set_collision_color_mode(1);
            body_animation.set_tint_channels(0xff, static_cast<std::uint8_t>(tint), 0x80, 0xff);
        }
        graze_timer++;
    } else {
        graze_frames = 0;
    }
    return 0;
}
} // namespace th20
