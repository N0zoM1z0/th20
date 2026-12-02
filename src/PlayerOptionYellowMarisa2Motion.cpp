#include "Player.hpp"
#include "GameRandom.hpp"
#include "MotionMath.hpp"
#include <cmath>

namespace th20 {
extern GameRandom process_bullet_random;
extern const float native_pi;
void PlayerOption::update_yellow_marisa2_motion() {
    if (timer_e4.equals(0))
        direction_d4=process_bullet_random.radians();
    Angle offset_direction;
    if (!player(0)->focused_mode())
        offset_direction=offsets[0].to_vector2();
    else
        offset_direction=offsets[1].to_vector2();
    Vector3 orbit;
    orbit.y=std::sin(static_cast<float>(direction_d4))*25.0f;
    orbit.x=std::sin(static_cast<float>(direction_d4*2.0f))*8.0f;
    orbit*=offset_direction;
    fixed_position.x=context->player()->fixed_position_ref().x+static_cast<std::int32_t>(orbit.x*128.0f);
    fixed_position.y=context->player()->fixed_position_ref().y+static_cast<std::int32_t>(orbit.y*128.0f);
    if (!player(0)->focused_mode())
        fixed_position+=offsets[0];
    else
        fixed_position+=offsets[1];
    direction_d4+=native_pi*2.0f/1000.0f+
        process_bullet_random.unit()*(native_pi*2.0f)/1000.0f;
    timer_e4++;
}
}
