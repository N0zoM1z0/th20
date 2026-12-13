#include "Player.hpp"

namespace th20 {
void polar(Vector3& destination, float direction, float length);
extern const float native_128;

void PlayerOption::set_orbit_angle(float angle) {
    direction_d4 = angle;
}

void PlayerOption::update_blue_reimu_motion() {
    Vector3 orbit;
    polar(orbit, direction_d4, !context->player()->focused_mode() ? 60.0f : 32.0f);
    fixed_position.x = context->player()->fixed_position_ref().x + static_cast<int>(orbit.x * native_128);
    fixed_position.y = context->player()->fixed_position_ref().y + static_cast<int>(orbit.y * native_128);
    if (!context->player()->focused_mode()) {
        direction_d4 = normalize_angle(direction_d4 + (3.1415927410125732f / 120.0f));
    } else {
        direction_d4 = normalize_angle(direction_d4 + (3.1415927410125732f / 40.0f));
    }
}

void PlayerOption::update_blue_marisa_motion() {
    Vector3 orbit;
    polar(orbit, direction_d4, !context->player()->focused_mode() ? 40.0f : 28.0f);
    fixed_position.x = context->player()->fixed_position_ref().x + static_cast<int>(orbit.x * native_128);
    fixed_position.y = context->player()->fixed_position_ref().y + static_cast<int>(orbit.y * native_128);
    if (!context->player()->focused_mode()) {
        direction_d4 = normalize_angle(direction_d4 - (3.1415927410125732f / 120.0f));
    } else {
        direction_d4 = normalize_angle(direction_d4 - (3.1415927410125732f / 40.0f));
    }
}
}
