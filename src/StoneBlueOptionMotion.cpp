#include "Player.hpp"

namespace th20 {
void polar(FVector& destination, float direction, float length);

void PlayerOption::set_orbit_angle(float angle) {
    orbit_angle = angle;
}

void PlayerOption::update_blue_reimu_motion() {
    FVector orbit;
    polar(orbit, orbit_angle, !context->player()->focused_mode() ? 60.0f : 32.0f);
    fixed_position.x = context->player()->fixed_position_ref().x + static_cast<int>(orbit.x * 128.0f);
    fixed_position.y = context->player()->fixed_position_ref().y + static_cast<int>(orbit.y * 128.0f);
    if (!context->player()->focused_mode()) {
        orbit_angle = normalize_angle(orbit_angle + (3.1415927410125732f / 120.0f));
    } else {
        orbit_angle = normalize_angle(orbit_angle + (3.1415927410125732f / 40.0f));
    }
}

void PlayerOption::update_blue_marisa_motion() {
    FVector orbit;
    polar(orbit, orbit_angle, !context->player()->focused_mode() ? 40.0f : 28.0f);
    fixed_position.x = context->player()->fixed_position_ref().x + static_cast<int>(orbit.x * 128.0f);
    fixed_position.y = context->player()->fixed_position_ref().y + static_cast<int>(orbit.y * 128.0f);
    if (!context->player()->focused_mode()) {
        orbit_angle = normalize_angle(orbit_angle - (3.1415927410125732f / 120.0f));
    } else {
        orbit_angle = normalize_angle(orbit_angle - (3.1415927410125732f / 40.0f));
    }
}
}
