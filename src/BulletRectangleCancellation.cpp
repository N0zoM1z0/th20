// Original 707-byte native Bullet rectangle/radial cancellation boss.
// The two compound geometry filters, full iterator lifetime, and effect
// mode publication are all game-owned code, not an isolated branch.
#include "FloatConstants.hpp"
#include "Bullet.hpp"
#include "CollisionGeometry.hpp"
namespace th20 {
std::int32_t BulletInf::cancel_in_rectangle(const FVector& center,
    const FVector& dimensions, float direction, std::int32_t mode, std::uint32_t effects) {
    FVector start;
    FVector half;
    std::int32_t count=0;
    half=dimensions/constants::two;
    start=center-half;
    half=center+half;
    {
        auto& list=active_list();
        auto it=list.begin();
        auto* last=list.end();
        for (;it.differs(last);it.advance()) {
            auto* entry=it.get();
            auto* bullet=entry->node_value();
            if (bullet->state!=2 && bullet->state!=1) continue;
            if (bullet->collision_cooldown!=0) continue;
            if (!(geometry::rectangle_circle(center.x, center.y, dimensions.x,
                                               dimensions.y, direction,
                                               bullet->position.x, bullet->position.y,
                                               bullet->size.x * bullet->scale) &&
                  geometry::rectangle_circle(0.0f, constants::four_hundred_forty_eight / constants::two,
                                               constants::three_hundred_eighty_four, constants::four_hundred_forty_eight,
                                               0.0f, bullet->position.x,
                                               bullet->position.y,
                                               bullet->size.x * bullet->scale))) continue;
            ++count;
            ++cancel_counter;
            bullet->flags.fields.effect_mode = effects;
            bullet->cancel(mode);
        }
    }
    return count;
}
}
