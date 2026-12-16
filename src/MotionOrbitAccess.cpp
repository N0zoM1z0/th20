#include "AnimationProtocol.hpp"
#include "MenuProtocol.hpp"
#include "Motion.hpp"

namespace th20 {

float Motion::orbit_radius() const { return radius; }
float Motion::radial_speed() const { return radial_rate; }
float Motion::ellipse_ratio() const { return ellipse_aspect; }
float Motion::ellipse_angle() const noexcept { return static_cast<float>(ellipse_rotation); }

void Motion::set_ellipse_angle(float value) noexcept { ellipse_rotation = normalize_angle(value); }
void Motion::set_ellipse_ratio(float value) { ellipse_aspect = value; }
void Motion::set_motion_x(float value) { mode_vector.x = value; }
void Motion::set_motion_y(float value) { mode_vector.y = value; }

int Motion::is_wave() const { return (flags.bits & motion_flag::mode) == motion_mode::wave ? 1 : 0; }

void Motion::update_position_from_state() {
    if (is_wave())
        velocity = position;
    update_position();
}

} // namespace th20
