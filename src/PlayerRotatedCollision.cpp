// Player rotated rectangle/circle hit-and-graze test, using the player
// collision radius, focused-mode margins and the dialogue, invulnerability
// and hit handling.
#include "GameplayProtocol.hpp"
#include "Player.hpp"
#include "HudGauge.hpp"
#include "CollisionGeometry.hpp"
#include "Context.hpp"
#include "PlayerRecord.hpp"

namespace th20 {
extern FrontInf* current_front;

} // namespace th20

using namespace th20;

std::int32_t PlayerInf::collision_rectangle_circle(const FVector& source,
                                                float width,float height,
                                                float angle,std::int32_t mode) {
    FVector bullet_position;
    bullet_position=source;
    float selected_radius;
    if (focused_mode()) selected_radius=collision_bounds.focus_radius;
    else selected_radius=collision_bounds.normal_radius;
    float radius = selected_radius;
    radius=static_cast<float>(context->player_record()->collision_radius_multiplier())*radius/1e+02f;
    float graze_radius;
    if (focused_mode()) graze_radius=collision_bounds.focus_radius+3e+01f;
    else graze_radius=collision_bounds.normal_radius+3e+01f;
    if (!geometry::rectangle_circle(bullet_position.x,bullet_position.y,angle,height,width,
                                    position_ref().x,position_ref().y,graze_radius)) return 0;
    if (!geometry::rectangle_circle(bullet_position.x,bullet_position.y,angle,height,width,
                                    position_ref().x,position_ref().y,radius)) return 2;
    if (current_front && current_front->has_dialogue()) return 0;
    if (mode != 0) return 2;
    if (state_value()==player_state::dying) return 0;
    if (state_value()==player_state::deathbomb_window) return 0;
    if (state_value()==player_state::clearing_lasers) return 0;
    if (invulnerability_timer.greater_than(0)) return 0;
    apply_player_hit();
    return 1;
}
