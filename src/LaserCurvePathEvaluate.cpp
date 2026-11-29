#include "LaserCurveInf.hpp"
#include "BulletVelocityMagnitude.hpp"
#include "MotionMath.hpp"

namespace th20 {

extern const float native_speed_override_threshold;
extern const float native_one_56c8cc;
extern const float native_screen_half_2_56c8d0;

void LaserCurvePathState::evaluate(Vector3& output, float& speed,
                                    float& direction, float time) {
    time -= field_08;
    switch (field_10) {
    case 0:
        output = vector_20 + vector_14 * time * field_30;
        speed = field_30;
        direction = static_cast<float>(angle_2c);
        break;
    case 1:
        if (native_speed_override_threshold > field_38) {
            output = vector_20 + vector_14 * (time * field_34 +
                field_30 * native_screen_half_2_56c8d0) *
                (time + 1.0f) / 2.0f;
            speed = field_34 * time + field_30;
            direction = static_cast<float>(angle_2c);
        } else {
            Vector3 position = vector_20;
            Vector3 velocity;
            Vector3 acceleration;
            velocity.z = 0.0f;
            acceleration.z = 0.0f;
            polar(velocity, static_cast<float>(angle_2c), field_30);
            polar(acceleration, field_38, field_34);
            velocity += acceleration;
            position += velocity * time;
            output = position;
            speed = bullet_velocity_magnitude(velocity);
            direction = vector_direction(velocity);
        }
        break;
    case 2: {
        Vector3 position = vector_20;
        Vector3 step;
        step.z = 0.0f;
        float angle = static_cast<float>(angle_2c);
        float magnitude = field_30;
        for (int i = 0; i < static_cast<int>(time); ++i) {
            polar(step, angle, magnitude);
            angle = normalize_angle(angle + field_38);
            magnitude += field_34;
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
