#include "AnimationProtocol.hpp"
#include "MenuProtocol.hpp"
#include "Motion.hpp"
#include <cstring>

namespace th20 {

Motion::Motion() : position(), velocity(), move_speed(0.0f), angle(),
    radius(0.0f), radial_rate(0.0f), ellipse_rotation(), ellipse_aspect(0.0f), wave_phase(),
    damping(0.0f), mode_vector(), flags{} {}

void Motion::set_motion_vector(const FVector& value) { mode_vector = value; }

void Motion::update() {
    update_velocity();
    update_position();
}

int Motion::outside_bounds(float x, float y, float width, float height) const {
    return x - width / 2.0f > position.x || position.x > x + width / 2.0f ||
        y - height / 2.0f > position.y || position.y > y + height / 2.0f ? 1 : 0;
}

// Assignment updates position only. Independent BombBaseInf and EnemyInf callers use
// this overload on Motion subobjects; all other motion state is retained.
Motion& Motion::operator=(const FVector& input) {
    position = input;
    return *this;
}
int Motion::is_orbit() const { return (flags.bits & motion_flag::mode) == motion_mode::orbit ? 1 : 0; }
int Motion::is_elliptic() const { return (flags.bits & motion_flag::mode) == motion_mode::elliptic ? 1 : 0; }
void Motion::set_orbit_radius(float value) { radius = value; }
void Motion::set_radial_speed(float value) { radial_rate = value; }
} // namespace th20

namespace th20 {
FVector& Motion::position_ref() { return position; }
void Motion::set_position(const FVector& input) { position = input; }
void Motion::clear() { std::memset(static_cast<void*>(this), 0, sizeof(*this)); }
} // namespace th20

namespace th20 {
Motion::operator FVector() const { return position; }
} // namespace th20
