#include "GameplayProtocol.hpp"
#include "EnemyController.hpp"
#include "Animation.hpp"
#include "Graphics.hpp"
#include "ScalarMath.hpp"
#include "Context.hpp"
namespace th20 {
int EnemyState::update_movements() {
    previous_motion = combined_motion;
    if ((flags.extra_state_word >> 3) & 1u)
        movements[0].motion = entity->parent()->position_ref();
    for (EnemyMovement& movement : movements) {
        if (movement.angle_interpolation.duration_value() &&
            !movement.motion.is_orbit() && !movement.motion.is_elliptic())
            movement.motion.set_angle(normalize_angle(movement.angle_interpolation.sample()));
        if (movement.speed_interpolation.duration_value())
            movement.motion.set_speed(movement.speed_interpolation.sample());
        if (movement.orbit_interpolation.duration_value()) {
            Vector2 parameters = movement.orbit_interpolation.sample();
            movement.motion.set_orbit_radius(parameters.x);
            movement.motion.set_radial_speed(parameters.y);
        }
        if (movement.position.duration_value()) {
            FVector delta = movement.position.sample() - movement.motion.position_ref();
            movement.motion.set_motion_vector(delta);
        } else {
            movement.motion.update_velocity();
        }
        movement.motion.update_position();
        if ((flags.state_word >> 10) & 1u)
            movement.motion.position_ref() += process_graphics.viewports[0].final_vector;
    }
    combine_movements();
    if ((flags.state_word >> 4) & 1u) {
        int direction = 0;
        if (combined_motion.motion_vector().x < -0.03f) direction = -1;
        else if (combined_motion.motion_vector().x > 0.03f) direction = 1;
        else direction = 0;
        if (horizontal_direction != direction) {
            int transition = 0;
            switch (horizontal_direction) {
            case enemy_horizontal_motion::moving_left: transition = direction == 0 ? 3 : 2; break;
            case enemy_horizontal_motion::stationary: transition = direction == -1 ? 1 : 2; break;
            case enemy_horizontal_motion::moving_right: transition = direction == 0 ? 4 : 1; break;
            }
            SprtInf* previous = animations[0].handle.resolve();
            FVector position(0.0f, 0.0f, 0.0f);
            SprtGroupInf* file = context->enemy_controller()->animation_file(main_animation_file);
            if (previous) {
                position = previous->position_ref();
                animations[0].handle.retire();
            }
            animations[0].handle = file->spawn_entity_positioned(nullptr, base_animation_script + transition, position,
                                                0.0f, animation_layer + 7, 0);
            horizontal_direction = direction;
        }
    }
    SprtInf* current = animations[0].handle.resolve();
    if (current) {
        main_animation_extent.x = scalar_math::absolute(current->height());
        main_animation_extent.y = scalar_math::absolute(current->width());
    }
    if (combined_motion.position_x() + main_animation_extent.x / 2.0f < -384.0f / 2.0f ||
        combined_motion.position_x() - main_animation_extent.x / 2.0f > 384.0f / 2.0f) {
        flags.extra_state_word &= ~0x40u;
        if ((flags.state_word & 1u) && !((flags.script_word >> 2) & 1u)) return -1;
    } else if (combined_motion.position_y() + main_animation_extent.y / 2.0f < 0.0f ||
               combined_motion.position_y() - main_animation_extent.y / 2.0f > 448.0f) {
        flags.extra_state_word &= ~0x40u;
        if ((flags.state_word & 1u) && !((flags.script_word >> 3) & 1u)) return -1;
    } else {
        flags.state_word |= 1u;
        flags.extra_state_word |= 0x40u;
    }
    return 0;
}
}
