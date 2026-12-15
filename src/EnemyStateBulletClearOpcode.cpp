#include "EnemyState.hpp"
#include "Animation.hpp"
#include "Bullet.hpp"
#include "CollisionGeometry.hpp"
#include "Player.hpp"
#include "Session.hpp"

namespace th20 {


int EnemyState::clear_bullets_in_animation_rectangle() {
    SprtInf* const animation = animations[0].handle.resolve();
    const float width = animation->scale_x_value();
    const float height = animation->scale_y_value();
    const float direction = animation->rotation_z_value();
    auto& active = context->bullet_controller()->active_list();
    {
        auto iterator = active.begin();
        auto* const end = active.end();
        for (; iterator.differs(end); iterator.advance()) {
            auto* const link = iterator.get();
            Bullet* const bullet = link->node_value();
            const float bullet_y = bullet->position_ref().y;
            const float bullet_x = bullet->position_ref().x;
            const float center_y = position_ref().y;
            const float center_x = position_ref().x;
            if (geometry::rectangle_circle(center_x, center_y, width, height, direction,
                                           bullet_x, bullet_y, 6.0f)) {
                bullet->set_time_scale(counters.script_float_0);
                bullet->animation_ref()->set_packed_color(0xffa05000u);
                bullet->set_collision_cooldown_to_ten();
            }
        }
    }

    const float player_y = context->player()->position_ref().y;
    const float player_x = context->player()->position_ref().x;
    const float center_y = position_ref().y;
    const float center_x = position_ref().x;
    if (geometry::rectangle_circle(center_x, center_y, width, height, direction,
                                   player_x, player_y, 1e+01f)) {
        player(0)->set_movement_scale(counters.script_float_0);
    }
    return 0;
}

int EnemyState::clear_all_bullets_for_enemy_clear() {
    auto& active = context->bullet_controller()->active_list();
    {
        auto iterator = active.begin();
        auto* const end = active.end();
        for (; iterator.differs(end); iterator.advance()) {
            auto* const link = iterator.get();
            Bullet* const bullet = link->node_value();
            bullet->set_time_scale(1.0f);
            bullet->animation_ref()->set_packed_color(0xffffffffu);
            bullet->clear_collision_cooldown();
        }
    }

    Player* const target_player = player(0);
    target_player->set_movement_scale(1.0f);
    return 0;
}

} // namespace th20
