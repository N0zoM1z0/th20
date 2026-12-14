// Native 273-byte BulletController single-group draw loop.
// The quarter-turn is written as literals under /fp:strict: MSVC keeps the
// native runtime division and, since the constants cannot change across the
// Angle conversion call, pushes it directly before that call as the original
// does. Reading extern float globals instead forces both arguments into
// temporaries first.
#include "Bullet.hpp"
#include "Angle.hpp"
#include "Animation.hpp"
#include "AnimationRuntimeOwner.hpp"
namespace th20 {
std::int32_t BulletController::draw_group(std::int32_t group) {
    Bullet* current = draw_heads[group];
    while (current) {
        current->animation->vector_5bc = current->position;
        if (current->animation->base.flags.bits_0a.upper_3 != 0) {
            Animation* a = current->animation;
            float rotation = add_angles(current->angle, 3.14159265f / 2.0f);
            a->set_rotation(rotation);
        }
        if (((current->flags.bits >> 6) & 1u) != 0)
            current->animation->set_scale_58(current->scale, current->scale);
        current_animation_pool->draw(current->animation);
        current = current->draw_next;
    }
    return 1;
}
}
