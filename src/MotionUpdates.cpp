#include "AnimationProtocol.hpp"
#include "Motion.hpp"
#include "MotionMath.hpp"
#include "ClockScalar.hpp"
#include "ScalarMath.hpp"

namespace th20 {

void Motion::update_velocity() {
    if (flags.fields.frozen) return;
    float delta;
    switch (flags.fields.mode) {
    case motion_mode::linear:
        polar(motion_vector(), angle, move_speed * static_cast<float>(default_timer_clock));
        if (damping > 0.0f) mode_vector -= mode_vector * damping;
        if (flags.fields.spin) {
            delta = radial_rate * static_cast<float>(default_timer_clock);
            angle = (delta - delta * damping) + static_cast<float>(angle);
        }
        break;
    case motion_mode::stationary:
        break;
    case motion_mode::orbit:
    case motion_mode::elliptic:
        delta = radial_rate * static_cast<float>(default_timer_clock);
        radius += delta - delta * damping;
        delta = move_speed * static_cast<float>(default_timer_clock);
        angle = (delta - delta * damping) + static_cast<float>(angle);
        break;
    case motion_mode::wave:
        delta = radial_rate * static_cast<float>(default_timer_clock);
        wave_phase += delta - delta * damping;
        polar(motion_vector(), ellipse_rotation, move_speed * static_cast<float>(default_timer_clock));
        set_motion_z(0.0f);
        break;
    }
}

#ifdef _MSC_VER
// The game protects these functions' local vectors with a stack cookie.
#pragma strict_gs_check(push, on)
#endif
void Motion::update_position() {
    if (flags.fields.frozen) return;
    FVector step;
    switch (flags.fields.mode) {
    case motion_mode::linear:
        step = motion_vector();
        position += step;
        break;
    case motion_mode::orbit:
        polar(step, angle, radius);
        step.z = 0.0f;
        position = motion_vector() + step;
        break;
    case motion_mode::elliptic:
        polar(step, normalize_angle(angle - ellipse_rotation), radius);
        step.x *= ellipse_aspect;
        rotate_xy(step, step, ellipse_rotation);
        step.z = 0.0f;
        position = motion_vector() + step;
        break;
    case motion_mode::wave: {
        FVector displacement;
        FVector previous;
        previous = position;
        velocity += motion_vector();
        const float heading = normalize_angle(ellipse_rotation + 3.1415927410125732f / 2.0f);
        polar(displacement, heading,
              scalar_math::sine(wave_phase) * radius * static_cast<float>(default_timer_clock));
        displacement.z = 0.0f;
        position = displacement + velocity;
        displacement = position - previous;
        angle = vector_direction(displacement);
        break;
    }
    }
    snap_position();
}

#ifdef _MSC_VER
#pragma strict_gs_check(pop)
#endif
void Motion::snap_position() {
    position.x = floor_scalar(position.x * 100.0f) / 100.0f;
    position.y = floor_scalar(position.y * 100.0f) / 100.0f;
}

FVector& Motion::motion_vector() { return mode_vector; }

void Motion::set_motion_z(float value) { mode_vector.z = value; }

} // namespace th20
