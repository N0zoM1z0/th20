#include "EnemyState.hpp"
#include "Animation.hpp"
#include "MotionMath.hpp"
#include "ScalarMath.hpp"

namespace th20 {
extern const float native_pi_56e0f0, native_negative_pi_56e0f8, native_two;

void EnemyPattern::advance() { timer++; }

int EnemyState::tick() {
    if ((flags.word_04 >> 2) & 1u) return 0;
    flags.word_04 |= 4u;
    if (advance_scripts()) return -1;
    if (update_damage()) return -1;
    update_mesh();
    if (!flags.fields_04.viewport_relative) {
        for (auto& link : animations) {
            Animation* animation = link.handle.resolve();
            if (animation) {
                Vector3 position = link.offset + motion_110.position_ref();
                if (link.parent >= 0) {
                    Animation* parent = animations[link.parent].handle.resolve();
                    if (parent) position += parent->position_ref();
                }
                animation->set_position(position);
                switch (animation->base.flags.bits_0a.upper_3) {
                case 1:
                    animation->set_rotation(vector_direction(motion_110.motion_vector()));
                    field_38 = animation->rotation_z_value();
                    break;
                case 2: {
                    Angle heading(vector_direction(motion_110.motion_vector()));
                    if (heading >= native_negative_pi_56e0f8 / native_two && heading <= native_pi_56e0f0 / native_two) {
                        animation->set_rotation(heading);
                        animation->set_scale_x(scalar_math::absolute(animation->scale_x_value()));
                    } else {
                        animation->set_rotation(heading + native_pi_56e0f0);
                        animation->set_scale_x(-scalar_math::absolute(animation->scale_x_value()));
                    }
                    field_38 = animation->rotation_z_value();
                    break;
                }
                case 3:
                    animation->set_rotation(normalize_angle(vector_direction(motion_110.motion_vector()) + native_pi_56e0f0));
                    field_38 = animation->rotation_z_value();
                    break;
                case 4:
                    animation->set_rotation(normalize_angle(vector_direction(motion_110.motion_vector()) + native_pi_56e0f0 / native_two));
                    field_38 = animation->rotation_z_value();
                    break;
                case 5:
                    animation->set_rotation(normalize_angle(vector_direction(motion_110.motion_vector()) - native_pi_56e0f0 / native_two));
                    field_38 = animation->rotation_z_value();
                }
            }
        }
    } else {
        for (auto& link : animations) {
            link.handle.set_position_forward(motion_110.position_ref());
        }
    }
    {
        pattern.advance();
    }
    if (timer_288.greater_than(0)) timer_288--;
    if (timer_298.greater_than(0)) timer_298--;
    timer_b8++;
    timer_a8++;
    flags.word_04 &= ~0x04000000u;
    return 0;
}
}
