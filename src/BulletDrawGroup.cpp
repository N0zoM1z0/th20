// Draw one bullet draw group. The quarter turn is written as literals so
// the division is evaluated at run time (/fp:strict) right before the angle
// call, as in the original.
#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "Bullet.hpp"
#include "Angle.hpp"
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
namespace th20 {
std::int32_t BulletInf::draw_group(std::int32_t group) {
    Bullet* current = draw_heads[group];
    while (current) {
        current->animation->entity_position = current->position;
        if (current->animation->base.flags.orientation_bits.auto_rotate_mode != anm_auto_rotate::none) {
            SprtInf* a = current->animation;
            float rotation = add_angles(current->angle, 3.14159265f / 2.0f);
            a->set_rotation(rotation);
        }
        if (((current->flags.bits >> bullet_flag::scaled_collision_bit) & 1u) != 0)
            current->animation->set_secondary_scale(current->scale, current->scale);
        current_animation_pool->draw(current->animation);
        current = current->draw_next;
    }
    return 1;
}
}
