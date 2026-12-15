// Native 273-byte BulletInf single-group draw loop.
// The quarter-turn is written as literals under /fp:strict: MSVC keeps the
// native runtime division and, since the constants cannot change across the
// Angle conversion call, pushes it directly before that call as the original
// does. Reading extern float globals instead forces both arguments into
// temporaries first.
#include "Bullet.hpp"
#include "Angle.hpp"
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
namespace th20 {
std::int32_t BulletInf::draw_group(std::int32_t group) {
    Bullet* current = draw_heads[group];
    while (current) {
        current->animation->entity_position = current->position;
        if (current->animation->base.flags.orientation_bits.auto_rotate_mode != 0) {
            SprtInf* a = current->animation;
            float rotation = add_angles(current->angle, 3.14159265f / 2.0f);
            a->set_rotation(rotation);
        }
        if (((current->flags.bits >> 6) & 1u) != 0)
            current->animation->set_secondary_scale(current->scale, current->scale);
        current_animation_pool->draw(current->animation);
        current = current->draw_next;
    }
    return 1;
}
}
