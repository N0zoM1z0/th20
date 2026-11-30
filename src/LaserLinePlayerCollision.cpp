#include "LaserLineInf.hpp"
#include "LaserRuntimeState.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include "Player.hpp"

namespace th20 {
extern const float native_32, native_one_56c8cc;

std::int32_t LaserLineInf::check_player_collision(std::int32_t mode) {
    LaserRuntimeState* record = runtime_state_6d8;
    animation_0.set_collision_color_mode(0);
    if (((flags >> 6) & 1u) == 0) {
        if (build_hit_records(nullptr) == 0)
            return 0;
    } else {
        if (((record->flags.word >> 3) & 1u) == 0)
            return 0;
    }
    field_84_real = native_one_56c8cc;
    Vector3 center;
    Vector3 player_position;
    std::int32_t force_graze = 0;
    center = record->vector_00;
    std::int32_t collision = context->player()->collision_rectangle_circle(
        center, record->field_24, record->vector_18.y, record->vector_18.x, mode);
    if (collision == 2) {
        player_position = context->player()->position_ref();
    } else if (collision == 0 && force_graze != 0) {
        collision = 2;
    }
    if (collision == 1) {
        Vector3 size(native_32, native_32, 0.0f);
        cancel_rectangle(context->player()->position_ref(), size, 0.0f, 0, 1);
    } else if (collision == 2) {
        ++field_6d4;
        if (timer_38 % 8 == 0) {
            Vector3 nearest;
            geometry::nearest_width_segment(center, record->vector_18.x,
                record->field_24, player_position, nearest);
            context->player()->record_bullet_graze(nearest, field_6d0);
        }
        if (((active_command_words.high >> 1) & 1u) == 0) {
            std::int32_t tint = static_cast<std::int32_t>(0xd0u - field_6d4 * 2u);
            if (tint > 0xf0)
                tint = 0xf0;
            if (tint < 0x60)
                tint = 0x60;
            animation_0.set_collision_color_mode(1);
            animation_0.set_tint_channels(0xff, static_cast<std::uint8_t>(tint), 0x80, 0xff);
        }
        timer_38++;
    } else {
        field_6d4 = 0;
    }
    return 0;
}
} // namespace th20
