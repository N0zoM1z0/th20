// Player circle hit/graze test: uses the PlayerRecord radius cap and the
// focused or enlarged bullet radius, and returns 0 (miss), 1 or 2.
#include "GameplayProtocol.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "CollisionGeometry.hpp"
#include "HudGauge.hpp"
#include "Context.hpp"
#include <algorithm>

namespace th20 {
extern FrontInf* current_front;

std::int32_t PlayerRecord::collision_radius_multiplier() {
    hitbox_scale_percent = std::clamp(hitbox_scale_percent, 0, 100);
    return hitbox_scale_percent;
}

} // namespace th20

using namespace th20;

std::uint32_t PlayerInf::collision_expansion_enabled() const {
    return (entity_flags.bits >> player_flag::collision_expansion_enabled_bit) & 1u;
}

std::int32_t PlayerInf::collision_circle(const FVector& bullet_position,
                                      float bullet_radius, std::int32_t mode) {
    const float squared_distance = geometry::squared_distance_xy(position_ref(), bullet_position);
    float radius;
    if (focused) {
        radius = collision_bounds.focus_radius;
    } else {
        radius = collision_bounds.normal_radius;
    }
    float adjusted = radius;
    adjusted = static_cast<float>(context->player_record()->collision_radius_multiplier()) * adjusted / 1e+02f;
    if (collision_expansion_enabled() != 0) {
        adjusted = collision_expansion * 3.6f * adjusted;
    }
    if (squared_distance >= adjusted * adjusted + bullet_radius * bullet_radius) {
        float margin = bullet_radius / 2.5f;
        if (margin < 4e+01f) margin = 4e+01f;
        if (squared_distance >= (adjusted + margin) * (adjusted + margin) + bullet_radius * bullet_radius) return 0;
        return 2;
    }
    if (current_front != nullptr && current_front->has_dialogue()) return 0;
    if (mode != 0) return 2;
    if (state_value() == player_state::dying) return 0;
    if (state_value() == player_state::deathbomb_window) return 0;
    if (state_value() == player_state::clearing_lasers) return 0;
    if (invulnerability_timer.greater_than(0)) return 1;
    apply_player_hit();
    return 1;
}
