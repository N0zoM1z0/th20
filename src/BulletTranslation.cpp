// Translation (command slot 9): move by a fixed per-frame offset scaled by the game clock.
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "ClockScalar.hpp"
namespace th20 {
std::int32_t Bullet::advance_translation() {
    if (commands.at(9).timer.at_least(commands.at(9).duration_or_count)) {
        command_flags.words.low &= ~bullet_command_flag::translation;
        return 1;
    } else {
        position += commands.at(9).velocity_or_target * static_cast<float>(default_timer_clock);
    }
    commands.at(9).timer = 0;
    return 0;
}
}
