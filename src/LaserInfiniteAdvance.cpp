#include "GameplayProtocol.hpp"
#include "LaserInfiniteInf.hpp"
#include "Angle.hpp"
#include "ClockScalar.hpp"
#include "Context.hpp"
#include "EnemyController.hpp"
#include "MotionMath.hpp"

namespace th20 {


std::int32_t LaserInfiniteInf::advance() {
    if (((flags >> laser_flag::advanced_this_frame_bit) & 1u) != 0)
        return 0;
    if (hit_data == nullptr)
        return 0;
    flags |= laser_flag::advanced_this_frame;
    flags &= ~laser_flag::hit_records_built;
    run_commands();
    if (active_commands != 0) {
        if (((active_command_words.low >> bullet_command_flag::timed_wait_bit) & 1u) != 0) {
            if (commands.at(5).timer.at_most(0)) {
                active_command_words.low &= ~bullet_command_flag::timed_wait;
            } else {
                commands.at(5).timer--;
            }
        }
        if (cancel_protection_frames != 0)
            --cancel_protection_frames;
    }
    if (parameters.length_limit > length) {
        length += speed * static_cast<float>(default_timer_clock);
        if (length > parameters.length_limit)
            length = parameters.length_limit;
    }
    angle = add_angles(angle, parameters.angular_velocity * static_cast<float>(default_timer_clock));
    position = parameters.position;
    if ((parameters.flags & infinite_laser_parameter_flag::follow_selected_enemy) != 0 && context->enemy_controller()->selected(0) != nullptr)
        position = context->enemy_controller()->selected(0)->position_ref();
    position += parameters.velocity * static_cast<float>(default_timer_clock);
    if (parameters.radial_offset != 0.0f) {
        FVector offset;
        polar(offset, angle, parameters.radial_offset);
        position.x += offset.x;
        position.y += offset.y;
    }
    switch (state) {
    case laser_state::warning:
        if (age.at_least(parameters.delay)) {
            age = 0;
            state = laser_state::growing;
        }
        break;
    case laser_state::growing:
        if (age.at_least(parameters.grow_time)) {
            age = 0;
            state = laser_state::active;
            width = parameters.width;
            goto sustained;
        }
        width = parameters.width * age.fraction() / static_cast<float>(parameters.grow_time);
        break;
    sustained:
    case laser_state::active:
        if (age.at_least(parameters.sustain_time)) {
            age = 0;
            state = laser_state::shrinking;
            goto shrinking;
        }
        break;
    shrinking:
    case laser_state::shrinking:
        if (age.at_least(parameters.shrink_time))
            return 1;
        width = parameters.width - parameters.width * age.fraction() / static_cast<float>(parameters.shrink_time);
        break;
    }
    return 0;
}

} // namespace th20
