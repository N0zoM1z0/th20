#include "LaserLineInf.hpp"
#include "BulletScreenBounds.hpp"
#include "ClockScalar.hpp"
#include "MotionMath.hpp"

namespace th20 {

extern const float native_zero_56e0e8;

std::int32_t LaserLineInf::slot_18() {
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
        if (((active_command_words.low >> 21) & 1u) != 0)
            transitions += advance_command10();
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

    if (parameters.length > field_74) {
        field_74 += field_7c * static_cast<float>(default_timer_clock) * field_84_real * field_88_real;
        if (field_74 > parameters.length)
            field_74 = parameters.length;
    } else {
        field_80 += field_7c * static_cast<float>(default_timer_clock) * field_84_real * field_88_real;
        position += velocity * static_cast<float>(default_timer_clock) * field_84_real * field_88_real;
        if (parameters.length_limit > native_zero_56e0e8 && field_80 + field_74 > parameters.length_limit) {
            parameters.length = field_74 = parameters.length_limit - field_80;
            if (0.0f >= field_74)
                return 1;
        }
    }
    if (timer_6ac.at_most(0) && timer_6bc.at_most(0)) {
        Vector3 end;
        polar(end, angle, field_74);
        end += position;
        if (bullet_position_outside_screen(position, speed, speed) != 0 &&
            bullet_position_outside_screen(end, speed, speed) != 0)
            return 1;
    } else {
        if (timer_6ac.greater_than(0))
            timer_6ac--;
        if (timer_6bc.greater_than(0))
            timer_6bc--;
    }
    return 0;
}

} // namespace th20
