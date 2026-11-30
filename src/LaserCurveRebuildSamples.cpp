#include "LaserCurveInf.hpp"
#include "BulletScreenBounds.hpp"
#include "MotionMath.hpp"

namespace th20 {

extern const Vector3 native_curve_zero_velocity_571068;
extern const float native_zero_56e0e8;

std::int32_t LaserCurveInf::slot_18() {
    if (((flags >> 5) & 1u) != 0)
        return 0;
    flags |= 0x20;
    flags &= ~0x40u;
    std::int32_t transitions;
retry_commands:
    slot_08();
    if (active_commands != 0) {
        transitions = 0;
        if ((active_command_words.low & 1u) != 0)
            transitions += slot_50();
        if (((active_command_words.low >> 2) & 1u) != 0)
            transitions += advance_command1();
        if (((active_command_words.low >> 3) & 1u) != 0)
            transitions += advance_command2();
        if (((active_command_words.low >> 4) & 1u) != 0) {
            switch (commands.at(3).word_3c) {
            case 0:
                transitions += advance_command3();
                break;
            case 4:
                transitions += slot_64();
                break;
            case 1:
                transitions += slot_68();
                break;
            }
        }
        if (((active_command_words.low >> 6) & 1u) != 0)
            transitions += slot_6c();
        if (((active_command_words.low >> 12) & 1u) != 0)
            transitions += slot_70();
        if (((active_command_words.low >> 31) & 1u) != 0)
            transitions += slot_78();
        if (((active_command_words.low >> 8) & 1u) != 0)
            transitions += slot_7c();
        if (((active_command_words.low >> 30) & 1u) != 0) {
            if (commands.at(5).timer.at_most(0)) {
                active_command_words.low &= ~0x40000000u;
                ++transitions;
            } else {
                commands.at(5).timer--;
            }
        }
        if (field_6cc != 0)
            --field_6cc;
        if (transitions != 0)
            goto retry_commands;
    }

    LaserCurvePathPoint* points = point_data;
    if (field_1324 == 0) {
        if (((flags >> 4) & 1u) == 0) {
            std::int32_t step = 0;
            for (std::int32_t index = 0; index < static_cast<std::int32_t>(parameters.count); ++index) {
                if (timer_48.fraction() - static_cast<float>(index) >= native_zero_56e0e8) {
                    path_state.evaluate_at(points[index].position, points[index].speed,
                        points[index].direction, points[index - 1].position,
                        points[index - 1].speed, points[index - 1].direction,
                        timer_48.fraction() - static_cast<float>(index), step);
                    step = 1;
                } else {
                    points[index].position = parameters.position;
                    points[index].velocity = native_curve_zero_velocity_571068;
                    points[index].direction = parameters.angle;
                    points[index].speed = parameters.speed;
                }
            }
        }
    } else {
        for (std::int32_t index = static_cast<std::int32_t>(parameters.count) - 1; index > 0; --index)
            point_data[index] = point_data[index - 1];
        point_data[0].speed = field_7c;
        point_data[0].velocity = velocity;
        point_data[0].position += velocity;
        point_data[0].direction = angle;
    }

    points = point_data;
    if (timer_6ac.at_most(0) && ((active_command_words.low >> 8) & 1u) == 0) {
        for (std::int32_t index = 0; index < static_cast<std::int32_t>(parameters.count); ++index) {
            Vector3 offset;
            polar(offset, angle, field_74);
            offset += position;
            if (bullet_position_outside_screen(points->position, speed, speed) == 0)
                goto visible;
            ++points;
        }
        return 1;
    } else {
        timer_6ac--;
    }
visible:
    return 0;
}

} // namespace th20
