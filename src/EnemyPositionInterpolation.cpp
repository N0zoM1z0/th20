#include "GameplayProtocol.hpp"
#include "EnemyMovement.hpp"

namespace th20 {

extern constinit const FVector enemy_position_zero_tangent = FVector::zero();
extern constinit const Vector2 enemy_orbit_zero_tangent = Vector2::zero();

void EnemyMotionInterpolation::set_duration(std::int32_t value) {
    duration = value;
}
void EnemyMotionInterpolation::set_start(const FVector& value) {
    start = value;
}
void EnemyMotionInterpolation::set_end(const FVector& value) {
    end = value;
}
void EnemyMotionInterpolation::set_tangent_start(const FVector& value) {
    tangent_start = value;
}
void EnemyMotionInterpolation::set_tangent_end(const FVector& value) {
    tangent_end = value;
}

std::int32_t EnemyMotionInterpolation::set_mode(std::int32_t value) {
    flags.bits &= ~enemy_interpolation_flag::per_axis_modes;
    return mode = value;
}
std::int32_t EnemyMotionInterpolation::set_axis_mode(std::int32_t axis, std::int32_t value) {
    flags.bits |= enemy_interpolation_flag::per_axis_modes;
    return axis_modes.values[axis] = value;
}

void EnemyMotionInterpolation::reset_timer() {
    timer = 0;
}

} // namespace th20
