// Full original player-owned 777-byte Bullet rectangle hit/graze boss.
// Real focused/unfocused PlayerCollisionBounds, four reusable AABB limits,
// native 48px graze diameter, FrontInf dialogue and exact Player hit flow.
#include "FloatConstants.hpp"
#include "Player.hpp"
#include "HudGauge.hpp"
#include "Vector2.hpp"
#include "Vector3.hpp"

namespace th20 {
extern FrontInf* process_front;

} // namespace th20

using namespace th20;

std::int32_t PlayerInf::collision_rectangle(const FVector& bullet_position,
                                         const Vector2& extents, std::int32_t mode) {
    Vector2 minimum, maximum;
    FVector player_minimum, player_maximum;

    if (focused_mode()) {
        player_minimum = position_ref() - collision_bounds.focus_extent;
        player_maximum = position_ref() + collision_bounds.focus_extent;
    } else {
        player_minimum = position_ref() - collision_bounds.normal_extent;
        player_maximum = position_ref() + collision_bounds.normal_extent;
    }

    minimum.x = bullet_position.x - extents.x / constants::two;
    minimum.y = bullet_position.y - extents.y / constants::two;
    maximum.x = extents.x / constants::two + bullet_position.x;
    maximum.y = extents.y / constants::two + bullet_position.y;

    if (maximum.x < player_minimum.x || maximum.y < player_minimum.y ||
        player_maximum.x < minimum.x || player_maximum.y < minimum.y) {
        minimum.x = bullet_position.x - constants::forty_eight / constants::two;
        minimum.y = bullet_position.y - constants::forty_eight / constants::two;
        maximum.x = constants::forty_eight / constants::two + bullet_position.x;
        maximum.y = constants::forty_eight / constants::two + bullet_position.y;
        if (maximum.x < player_minimum.x || maximum.y < player_minimum.y ||
            player_maximum.x < minimum.x || player_maximum.y < minimum.y) {
            return 0;
        }
        return 2;
    }
    if (process_front != nullptr && process_front->has_dialogue()) return 0;
    if (mode != 0) return 2;
    if (state_value() == 2) return 0;
    if (state_value() == 4) return 0;
    if (state_value() == 3) return 0;
    if (invulnerability_timer.greater_than(0)) return 1;
    apply_player_hit();
    return 1;
}
