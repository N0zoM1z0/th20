#include "AnimationProtocol.hpp"
#include "Motion.hpp"

namespace th20 {

float Motion::position_x() const { return position.x; }
float Motion::position_y() const { return position.y; }
void Motion::set_position_x(float value) { position.x = value; }
void Motion::set_position_y(float value) { position.y = value; }
void Motion::set_angle(float value) noexcept { angle = value; }
void Motion::set_speed(float value) { move_speed = value; }
void Motion::select_linear() { flags.fields.mode = motion_mode::linear; }
void Motion::select_orbit() { flags.fields.mode = motion_mode::orbit; }
void Motion::select_elliptic() { flags.fields.mode = motion_mode::elliptic; }

} // namespace th20
