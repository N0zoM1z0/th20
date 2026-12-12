#include "Motion.hpp"

namespace th20 {

float Motion::orbit_radius() const { return value_20; }
float Motion::radial_speed() const { return value_24; }
float Motion::ellipse_ratio() const { return value_2c; }
float Motion::ellipse_angle() const noexcept { return static_cast<float>(angle_28); }

int Motion::is_wave() const { return (flags.bits & 0xfu) == 4 ? 1 : 0; }

void Motion::update_position_from_state() {
    if (is_wave())
        velocity = position;
    update_position();
}

} // namespace th20
