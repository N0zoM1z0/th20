#include "FloatConstants.hpp"
#include "Player.hpp"
#include "GameRandom.hpp"
#include <cmath>
namespace th20 {
extern GameRandom script_random;
void PlayerOption::update_yellow_reimu2_motion() {
    if (motion_timer.equals(0))
        orbit_angle=script_random.radians();
    FVector orbit;
    orbit.x=std::sin(static_cast<float>(orbit_angle))*40.0f;
    orbit.y=std::sin(static_cast<float>(orbit_angle*2.0f))*8.0f;
    fixed_position.x=context->player()->fixed_position_ref().x+static_cast<std::int32_t>(orbit.x*128.0f);
    fixed_position.y=context->player()->fixed_position_ref().y+static_cast<std::int32_t>(orbit.y*128.0f);
    if (!player(0)->focused_mode()) {
        fixed_position+=offsets[0];
        orbit_angle+=constants::pi*2.0f/1000.0f+
            script_random.unit()*(constants::pi*2.0f)/1000.0f;
    } else {
        fixed_position+=offsets[1];
        orbit_angle+=constants::pi*2.0f/3000.0f+
            script_random.unit()*(constants::pi*2.0f)/1000.0f;
    }
    motion_timer++;
}
}
