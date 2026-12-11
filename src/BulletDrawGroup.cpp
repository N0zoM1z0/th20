// Native 273-byte BulletController single-group draw loop. The legacy
// rotation helper is imported by LTCG; ordinary COFF matching remains open.
#include "Bullet.hpp"
#include "BulletDrawRotationCxx14.hpp"
#include "Animation.hpp"
#include "AnimationRuntimeOwner.hpp"
namespace th20 {
std::int32_t BulletController::draw_group(std::int32_t group) {
    Bullet* current = draw_heads[group];
    while (current) {
        current->animation->vector_5bc = current->position;
        if (current->animation->base.flags.bits_0a.upper_3 != 0) {
            Animation* a = current->animation;
            float rotation;
            bullet_draw_rotation(rotation, current->angle);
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
