#include "Player.hpp"
#include "GameRandom.hpp"
#include <cmath>
namespace th20 {
extern GameRandom process_bullet_random;
extern const float native_pi;
void PlayerOption::update_yellow_reimu2_motion() {
    if (timer_e4.equals(0))
        direction_d4=process_bullet_random.radians();
    Vector3 orbit;
    orbit.x=std::sin(static_cast<float>(direction_d4))*40.0f;
    orbit.y=std::sin(static_cast<float>(direction_d4*2.0f))*8.0f;
    fixed_position.x=context->player()->fixed_position_ref().x+static_cast<std::int32_t>(orbit.x*128.0f);
    fixed_position.y=context->player()->fixed_position_ref().y+static_cast<std::int32_t>(orbit.y*128.0f);
    if (!player(0)->focused_mode()) {
        fixed_position+=offsets[0];
        direction_d4+=native_pi*2.0f/1000.0f+
            process_bullet_random.unit()*(native_pi*2.0f)/1000.0f;
    } else {
        fixed_position+=offsets[1];
        direction_d4+=native_pi*2.0f/3000.0f+
            process_bullet_random.unit()*(native_pi*2.0f)/1000.0f;
    }
    timer_e4++;
}
}
