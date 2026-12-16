#include "GameplayProtocol.hpp"
#include "LaserCurveInf.hpp"
#include "BulletVelocityMagnitude.hpp"
#include "MotionMath.hpp"

namespace th20 {


void CurveEquationInf::evaluate(FVector& output, float& speed,
                                    float& direction, float time) {
    time -= start_time;
    switch (equation) {
    case curve_equation::straight:
        output = origin + unit_direction * time * initial_speed;
        speed = initial_speed;
        direction = static_cast<float>(start_angle);
        break;
    case curve_equation::accelerated:
        if ((-9.9e+02f) > angle_operand) {
            output = origin + unit_direction * (time * speed_change +
                initial_speed * 2.0f) *
                (time + 1.0f) / 2.0f;
            speed = speed_change * time + initial_speed;
            direction = static_cast<float>(start_angle);
        } else {
            FVector position = origin;
            FVector velocity;
            FVector acceleration;
            velocity.z = 0.0f;
            acceleration.z = 0.0f;
            polar(velocity, static_cast<float>(start_angle), initial_speed);
            polar(acceleration, angle_operand, speed_change);
            velocity += acceleration;
            position += velocity * time;
            output = position;
            speed = bullet_velocity_magnitude(velocity);
            direction = vector_direction(velocity);
        }
        break;
    case curve_equation::turning: {
        FVector position = origin;
        FVector step;
        step.z = 0.0f;
        float angle = static_cast<float>(start_angle);
        float magnitude = initial_speed;
        for (int i = 0; i < static_cast<int>(time); ++i) {
            polar(step, angle, magnitude);
            angle = normalize_angle(angle + angle_operand);
            magnitude += speed_change;
            position += step;
        }
        polar(step, angle, magnitude);
        position += step * (time - floor_scalar(time));
        output = position;
        speed = magnitude;
        direction = angle;
        break;
    }
    }
}

} // namespace th20
