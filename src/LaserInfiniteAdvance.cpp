#include "LaserInfiniteInf.hpp"
#include "Angle.hpp"
#include "ClockScalar.hpp"
#include "Context.hpp"
#include "EnemyController.hpp"
#include "MotionMath.hpp"

namespace th20 {

extern const float native_zero_56e0e8;

std::int32_t LaserInfiniteInf::slot_18() {
    if (((flags >> 5) & 1u) != 0)
        return 0;
    if (runtime_state_6d8 == nullptr)
        return 0;
    flags |= 0x20;
    flags &= ~0x40u;
    slot_08();
    if (active_commands != 0) {
        if (((active_command_words.low >> 30) & 1u) != 0) {
            if (commands.at(5).timer.at_most(0)) {
                active_command_words.low &= ~0x40000000u;
            } else {
                commands.at(5).timer--;
            }
        }
        if (field_6cc != 0)
            --field_6cc;
    }
    if (parameters.length_limit > field_74) {
        field_74 += field_7c * static_cast<float>(default_timer_clock);
        if (field_74 > parameters.length_limit)
            field_74 = parameters.length_limit;
    }
    angle = add_angles(angle, parameters.angular_velocity * static_cast<float>(default_timer_clock));
    position = parameters.position;
    if ((parameters.flags & 1u) != 0 && context->enemy_controller()->selected(0) != nullptr)
        position = context->enemy_controller()->selected(0)->position_ref();
    position += parameters.velocity * static_cast<float>(default_timer_clock);
    if (parameters.radial_offset != native_zero_56e0e8) {
        Vector3 offset;
        polar(offset, angle, parameters.radial_offset);
        position.x += offset.x;
        position.y += offset.y;
    }
    switch (state) {
    case 3:
        if (age.at_least(parameters.delay)) {
            age = 0;
            state = 4;
        }
        break;
    case 4:
        if (age.at_least(parameters.grow_time)) {
            age = 0;
            state = 2;
            speed = parameters.width;
            goto sustained;
        }
        speed = parameters.width * age.fraction() / static_cast<float>(parameters.grow_time);
        break;
    sustained:
    case 2:
        if (age.at_least(parameters.sustain_time)) {
            age = 0;
            state = 5;
            goto shrinking;
        }
        break;
    shrinking:
    case 5:
        if (age.at_least(parameters.shrink_time))
            return 1;
        speed = parameters.width - parameters.width * age.fraction() / static_cast<float>(parameters.shrink_time);
        break;
    }
    return 0;
}

} // namespace th20
