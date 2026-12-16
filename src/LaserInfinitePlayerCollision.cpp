#include "GameplayProtocol.hpp"
#include "LaserInfiniteInf.hpp"
#include "LaserRuntimeState.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include "Player.hpp"

namespace th20 {

std::int32_t LaserInfiniteInf::check_player_collision(std::int32_t mode) {
    LaserHitDataInf* record = hit_data;
    body_animation.set_collision_color_mode(0);
    if (((flags >> laser_flag::hit_records_built_bit) & 1u) == 0) {
        if (build_hit_records(nullptr) == 0)
            return 0;
    } else {
        if (((record->flags.word >> laser_hit_flag::has_hit_geometry_bit) & 1u) == 0)
            return 0;
    }
    FVector center;
    FVector player_position;
    // Assigned but never read.
    [[maybe_unused]] float graze_radius = 0.0f;
    center = record->center;
    std::int32_t collision = context->player()->collision_rectangle_circle(
        center, record->angle, record->size.y, record->size.x, mode);
    if (collision == 2) {
        player_position = context->player()->position_ref();
        graze_radius = record->size.y + 5.0f + 3e+01f;
    }
    if (collision == 1) {
        FVector size(32.0f, 32.0f, 0.0f);
        cancel_rectangle(context->player()->position_ref(), size, 0.0f, 0, 1);
    } else if (collision == 2) {
        ++graze_frames;
        if (graze_timer % 8 == 0) {
            FVector nearest;
            FVector midpoint;
            geometry::nearest_width_segment(center, record->size.x,
                record->angle, player_position, nearest);
            midpoint = (nearest + context->player()->position_ref()) / 2.0f;
            context->player()->record_bullet_graze(midpoint, graze_color);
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
