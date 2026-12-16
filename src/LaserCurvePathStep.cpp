#include "GameplayProtocol.hpp"
#include "LaserCurveInf.hpp"
#include "BulletVelocityMagnitude.hpp"
#include "MotionMath.hpp"

namespace th20 {


void CurveEquationInf::evaluate_step(
    FVector& output, float& speed, float& direction,
    const FVector& input, float input_speed, float input_direction, float time) {
    switch (equation) {
    case curve_equation::straight:
        output = input - unit_direction * initial_speed;
        speed = initial_speed;
        direction = static_cast<float>(start_angle);
        break;
    case curve_equation::accelerated:
        if ((-9.9e+02f) > angle_operand) {
            output = input - unit_direction * (input_speed - speed_change);
            speed = initial_speed - speed_change;
            direction = input_direction;
        } else {
            FVector velocity;
            FVector acceleration;
            velocity.z = 0.0f;
            acceleration.z = 0.0f;
            polar(velocity, input_direction, -input_speed);
            polar(acceleration, angle_operand, -speed_change);
            velocity += acceleration;
            output = input + velocity;
            speed = bullet_velocity_magnitude(velocity);
            direction = vector_direction(velocity);
        }
        break;
    case curve_equation::turning: {
        FVector step;
        step.z = 0.0f;
        polar(step, input_direction, input_speed);
        output = input - step * (time - floor_scalar(time));
        speed = input_speed - speed_change;
        direction = normalize_angle(input_direction - angle_operand);
        polar(step, direction, speed);
        output = output - step * (1.0f - time + floor_scalar(time));
        break;
    }
    }
}

} // namespace th20
