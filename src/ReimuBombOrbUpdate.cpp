#include "ReimuBomb.hpp"
#include "ReimuBombNativeViews.hpp"
#include "Player.hpp"
#include "EnemyController.hpp"
#include "MotionMath.hpp"
#include "BulletVelocityMagnitude.hpp"
#include "CollisionGeometry.hpp"
#include "ScalarMath.hpp"

namespace th20 {
extern const float native_pi, native_one, native_four, native_eight_56d7bc;
extern const float native_laser_weight_speed_high_56f7a8;
extern const float native_screen_rect_inner_width_384_56cda4, native_frame_origin_y;

void ReimuBombOrb::update() {
    Vector3 previous_position;
    if (age.changed()) {
        if (age.less_than(90)) {
            motion.set_motion_vector(player(0)->position_ref());
            reinterpret_cast<ReimuMotionView*>(&motion)->add_orbit_radius(1.5f);
            motion.advance_angle(angular_step);
        } else if (age.less_than(90 + ordinal * 10)) {
            motion.set_motion_vector(player(0)->position_ref());
            motion.advance_angle(angular_step);
        } else if (age.equals(90 + ordinal * 10)) {
            motion.select_linear();
            motion.set_angle(vector_direction(displacement));
            motion.set_speed(bullet_velocity_magnitude(displacement));
        } else {
            if (enemy_controller(0))
                target = enemy_controller(0)->nearest_target(motion.position_ref(),512.0f);
            if (target.get()) {
                target_enemy = target.resolve();
                if (!target_enemy->targeting_disabled()) {
                    float direction = geometry::direction_xy(motion.position_ref(),target_enemy->position_ref());
                    float delta = angle_difference(direction,static_cast<float>(motion.angle_ref()));
                    float speed = motion.speed();
                    if (scalar_math::absolute(delta) >= native_pi * native_one / native_four) {
                        speed -= 0.7f;
                        if (native_one > speed)
                            speed = native_one;
                    } else if (scalar_math::absolute(delta) < native_pi / native_laser_weight_speed_high_56f7a8) {
                        speed += 0.2f;
                        if (speed > native_eight_56d7bc)
                            speed = native_eight_56d7bc;
                    }
                    {
                        motion.set_angle(motion.angle_ref() + delta * 0.1f);
                    }
                    {
                        motion.set_speed(speed);
                    }
                }
            } else {
                if (motion.outside_bounds(0.0f,native_frame_origin_y,320.0f,native_screen_rect_inner_width_384_56cda4)) {
                    motion.set_speed(motion.speed() * 0.9f);
                }
            }
        }
    }
    previous_position = motion.position_ref();
    motion.update();
    animation.set_position_forward(motion.position_ref());
    displacement = motion.position_ref() - previous_position;
    age++;
}

} // namespace th20
