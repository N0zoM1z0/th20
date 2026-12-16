// Repeated speed and angle change (command slot 3): decelerate over the duration, then change angle (by
// mode) and speed, repeating up to the configured count.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "Player.hpp"
#include "SoundInf.hpp"
#include "MotionMath.hpp"
namespace th20 {
std::int32_t Bullet::advance_repeated_speed_angle() {
    float new_speed;
    if (commands.at(3).timer.at_least(commands.at(3).duration_or_count)) {
        if (sound_effect_index >= 0) process_sound.request_effect(sound_effect_index, 0);
        ++commands.at(3).counter_or_edges;
        switch (commands.at(3).mode_or_edges) {
            case bullet_aim_mode::relative_to_heading:
            case bullet_aim_mode::random_relative_to_heading:
                angle += commands.at(3).angle;
                break;
            case bullet_aim_mode::relative_to_player:
            case bullet_aim_mode::random_relative_to_player:
                angle = context->player()->direction_to(position) + commands.at(3).angle;
                break;
            case bullet_aim_mode::absolute_from_saved_position:
                angle = commands.at(3).angle;
                break;
            case bullet_aim_mode::absolute_from_saved_heading:
                angle = commands.at(3).angle;
                break;
            case bullet_aim_mode::absolute_selected:
                angle = commands.at(3).angle;
                break;
        }
        speed = commands.at(3).speed;
        new_speed = speed;
        commands.at(3).timer = 0;
        if (static_cast<std::int32_t>(commands.at(3).counter_or_edges) >=
            static_cast<std::int32_t>(commands.at(3).limit_or_mode)) {
            polar(velocity,static_cast<float>(angle),new_speed);
            command_flags.words.low &= ~bullet_command_flag::repeated_speed_angle;
            return 1;
        }
    } else {
        new_speed = speed - (speed * commands.at(3).timer.fraction()) /
                    static_cast<float>(static_cast<std::int32_t>(commands.at(3).duration_or_count));
    }
    polar(velocity,static_cast<float>(angle),new_speed);
    commands.at(3).timer++;
    return 0;
}
}
