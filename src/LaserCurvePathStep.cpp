#include "LaserCurveInf.hpp"
#include "BulletVelocityMagnitude.hpp"
#include "MotionMath.hpp"

namespace th20 {

extern const float native_speed_override_threshold;
extern const float native_one_56c8cc;

void LaserCurvePathState::evaluate_step(
    Vector3& output, float& speed, float& direction,
    const Vector3& input, float input_speed, float input_direction, float time) {
    switch (field_10) {
    case 0:
        output = input - vector_14 * field_30;
        speed = field_30;
        direction = static_cast<float>(angle_2c);
        break;
    case 1:
        if (native_speed_override_threshold > field_38) {
            output = input - vector_14 * (input_speed - field_34);
            speed = field_30 - field_34;
            direction = input_direction;
        } else {
            Vector3 velocity;
            Vector3 acceleration;
            velocity.z = 0.0f;
            acceleration.z = 0.0f;
            polar(velocity, input_direction, -input_speed);
            polar(acceleration, field_38, -field_34);
            velocity += acceleration;
            output = input + velocity;
            speed = bullet_velocity_magnitude(velocity);
            direction = vector_direction(velocity);
        }
        break;
    case 2: {
        Vector3 step;
        step.z = 0.0f;
        polar(step, input_direction, input_speed);
        output = input - step * (time - floor_scalar(time));
        speed = input_speed - field_34;
        direction = normalize_angle(input_direction - field_38);
        polar(step, direction, speed);
        output = output - step * (native_one_56c8cc - time + floor_scalar(time));
        break;
    }
    }
}

} // namespace th20
