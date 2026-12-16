#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "FloatConstants.hpp"
#include "EnemyState.hpp"
#include "Animation.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"

namespace th20 {

void EnemyPattern::advance() { timer++; }

int EnemyState::tick() {
    if ((flags.state_word >> enemy_state_flag::ticked_this_frame_bit) & 1u) return 0;
    flags.state_word |= enemy_state_flag::ticked_this_frame;
    if (advance_scripts()) return -1;
    if (update_damage()) return -1;
    update_mesh();
    if (!flags.state_bits.viewport_relative) {
        for (auto& link : animations) {
            SprtInf* animation = link.handle.resolve();
            if (animation) {
                FVector position = link.offset + combined_motion.position_ref();
                if (link.parent >= 0) {
                    SprtInf* parent = animations[link.parent].handle.resolve();
                    if (parent) position += parent->position_ref();
                }
                animation->set_position(position);
                switch (animation->base.flags.orientation_bits.auto_rotate_mode) {
                case anm_auto_rotate::face_heading:
                    animation->set_rotation(vector_direction(combined_motion.motion_vector()));
                    collision_rotation = animation->rotation_z_value();
                    break;
                case anm_auto_rotate::face_heading_upright: {
                    Angle heading(vector_direction(combined_motion.motion_vector()));
                    if (heading >= constants::negative_pi / constants::two && heading <= constants::pi / constants::two) {
                        animation->set_rotation(heading);
                        animation->set_scale_x(scalar_math::absolute(animation->scale_x_value()));
                    } else {
                        animation->set_rotation(heading + constants::pi);
                        animation->set_scale_x(-scalar_math::absolute(animation->scale_x_value()));
                    }
                    collision_rotation = animation->rotation_z_value();
                    break;
                }
                case anm_auto_rotate::face_away:
                    animation->set_rotation(normalize_angle(vector_direction(combined_motion.motion_vector()) + constants::pi));
                    collision_rotation = animation->rotation_z_value();
                    break;
                case anm_auto_rotate::heading_plus_quarter_turn:
                    animation->set_rotation(normalize_angle(vector_direction(combined_motion.motion_vector()) + constants::pi / constants::two));
                    collision_rotation = animation->rotation_z_value();
                    break;
                case anm_auto_rotate::heading_minus_quarter_turn:
                    animation->set_rotation(normalize_angle(vector_direction(combined_motion.motion_vector()) - constants::pi / constants::two));
                    collision_rotation = animation->rotation_z_value();
                }
            }
        }
    } else {
        for (auto& link : animations) {
            link.handle.set_position_forward(combined_motion.position_ref());
        }
    }
    {
        pattern.advance();
    }
    if (invulnerable_timer.greater_than(0)) invulnerable_timer--;
    if (hitbox_disabled_timer.greater_than(0)) hitbox_disabled_timer--;
    lifetime_timer++;
    phase_timer++;
    flags.state_word &= ~enemy_state_flag::scripts_advanced_this_frame;
    return 0;
}
}
