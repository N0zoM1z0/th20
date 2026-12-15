#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "FloatConstants.hpp"
#include "SprtCtrlInf.hpp"
#include "Item.hpp"
#include "Session.hpp"
#include "Player.hpp"
#include "Bomb.hpp"
#include "PlayerRecord.hpp"
#include "WeaponStoneInfo.hpp"
#include "ItemRewardHelpers.hpp"
#include "HudGauge.hpp"
#include "SoundInf.hpp"
#include "ClockScalar.hpp"
#include "MotionMath.hpp"
#include "CollisionGeometry.hpp"
#include "ScalarMath.hpp"

namespace th20 {
std::uint32_t __fastcall animation_draw_enabled(SprtInf* animation);

std::int32_t ItemInf::update_main() {
    current_animation_pool->select_view(view_index);
    special_count = 0;
    processed = 0;
    {
        auto& list = active;
        auto iterator = list.begin();
        auto* end = list.end();
        for (; iterator.differs(end); iterator.advance()) {
            auto* link = iterator.get();
            if (link->node_access()->state == item_state::inactive) {
                continue;
            }
            if (link->node_access()->state == item_state::delayed) {
                --link->node_access()->delay;
                if (link->node_access()->delay < 0) {
                    link->node_access()->activate();
                }
                continue;
            } else if (link->node_access()->state == item_state::falling) {
                if (link->node_access()->delay > 0) {
                    --link->node_access()->delay;
                    if (link->node_access()->delay <= 0) {
                        link->node_access()->spawn_effect();
                    }
                    continue;
                }
                if ((context->player()->state_value() != player_state::dying && context->player()->state_value() != player_state::deathbomb_window &&
                     context->player()->position_ref().y < context->player()->collection_line_y_value()) ||
                    context->bomb_controller()->active_for(60) || current_front->has_dialogue()) {
                    link->node_access()->attraction_speed = context->player()->item_attract_speed_value();
                    link->node_access()->state = item_state::collecting;
                    goto chase_player;
                } else {
                    {
                        link->node_access()->position +=
                            link->node_access()->velocity * static_cast<float>(default_timer_clock) * speed_scale;
                    }
                    link->node_access()->velocity.y += static_cast<float>(default_timer_clock) * 0.03f * speed_scale;
                    if (link->node_access()->timer.at_least(32)) {
                        // The age test has no effect.
                    }
                    if (link->node_access()->velocity.y >= constants::zero) {
                        link->node_access()->velocity.x = 0.0f;
                    }
                    if (link->node_access()->velocity.y > constants::two) {
                        link->node_access()->velocity.y = 2.0f;
                    }
                    if (link->node_access()->position.y > 16.0f + constants::four_hundred_forty_eight + constants::eight ||
                        scalar_math::absolute(link->node_access()->position.x) >=
                            constants::three_hundred_eighty_four / constants::two + constants::eight) {
                        link->node_access()->retire();
                        continue;
                    }
                }
            } else if (link->node_access()->state == item_state::launched) {
                { link->node_access()->position += link->node_access()->velocity * static_cast<float>(default_timer_clock); }
                link->node_access()->velocity.y += static_cast<float>(default_timer_clock) * 0.03f;
                if (link->node_access()->velocity.y >= constants::zero) {
                    link->node_access()->state = item_state::falling;
                }
                if (link->node_access()->position.y > 16.0f + constants::four_hundred_forty_eight + constants::eight ||
                    scalar_math::absolute(link->node_access()->position.x) >=
                        constants::three_hundred_eighty_four / constants::two + constants::eight) {
                    link->node_access()->retire();
                    continue;
                }
            } else if (link->node_access()->state == item_state::collecting) {
chase_player:
                const float chase_heading = context->player()->direction_to(link->node_access()->position);
                polar(link->node_access()->velocity, chase_heading, link->node_access()->attraction_speed);
                { link->node_access()->position += link->node_access()->velocity * static_cast<float>(default_timer_clock); }
                if (12.0f > link->node_access()->attraction_speed) {
                    link->node_access()->attraction_speed += 0.2f;
                }
                if (context->player()->state_value() == player_state::deathbomb_window) {
                    link->node_access()->state = item_state::falling;
                    link->node_access()->velocity.x = 0.0f;
                    link->node_access()->velocity.y = 0.0f;
                }
            } else if (link->node_access()->state == item_state::attracted) {
                if ((context->player()->state_value() != player_state::dying && context->player()->state_value() != player_state::deathbomb_window &&
                     context->player()->position_ref().y < context->player()->collection_line_y_value()) ||
                    context->bomb_controller()->active_for(60) || current_front->has_dialogue()) {
                    link->node_access()->attraction_speed = context->player()->item_attract_speed_value();
                    link->node_access()->state = item_state::collecting;
                    goto chase_player;
                }
                const float attraction_heading = context->player()->direction_to(link->node_access()->position);
                polar(link->node_access()->velocity, attraction_heading, link->node_access()->attraction_speed);
                { link->node_access()->position += link->node_access()->velocity * static_cast<float>(default_timer_clock); }
                if (12.0f > link->node_access()->attraction_speed) {
                    link->node_access()->attraction_speed += 0.2f;
                }
                if (context->player()->state_value() == player_state::deathbomb_window) {
                    link->node_access()->state = item_state::falling;
                    link->node_access()->velocity.x = 0.0f;
                    link->node_access()->velocity.y = 0.0f;
                }
            }

            if (context->player()->state_value() != player_state::dying) {
                // The game builds a zero-size rectangle before the distance tests.
                FVector collision_minimum, collision_maximum;
                collision_minimum.x = link->node_access()->position.x - 0.0f / constants::two;
                collision_minimum.y = link->node_access()->position.y - 0.0f / constants::two;
                collision_maximum.x = link->node_access()->position.x + 0.0f / constants::two;
                collision_maximum.y = link->node_access()->position.y + 0.0f / constants::two;
                if (geometry::squared_distance_xy(context->player()->position_ref(), link->node_access()->position) <
                        context->player()->item_collect_radius_value() * context->player()->item_collect_radius_value() ||
                    (attract != 0 && 256.0f >
                        geometry::squared_distance_xy(attraction_center, link->node_access()->position))) {
                    switch (link->node_access()->type) {
                    case item_type::point:
                    case item_type::point_fragment:
                        { item_award_reward_type_1(link->node_access()); }
                        break;
                    case item_type::full_power:
                        { item_award_life_reward(link->node_access()); }
                        break;
                    case item_type::power:
                        { item_award_reward_type_0(link->node_access()); }
                        break;
                    case item_type::big_power:
                        { item_award_reward_type_2(link->node_access()); }
                        break;
                    case item_type::bomb_piece:
                        { player_record(0)->add_bomb_pieces(1); }
                        break;
                    case item_type::bomb:
                        { player_record(0)->add_bombs(1); }
                        break;
                    case item_type::life_piece:
                        { player_record(0)->add_life_pieces(1); }
                        break;
                    case item_type::extend:
                        { player_record(0)->award_extend(); }
                        break;
                    case item_type::red_stone:
                    case item_type::random_stone:
                        {
                            weapon_stone_info(0)->process_item_drop(1);
                            player_record(0)->add_point_value_bonus(1);
                        }
                        if (stone_enemy_controller()->stone_active_value() == 0) {
                            player_record(0)->add_stone_gauge(1);
                            player_record(0)->add_red_stone_charge(10);
                        }
                        break;
                    case item_type::blue_stone:
                        {
                            weapon_stone_info(0)->process_item_drop(1);
                            player_record(0)->add_point_value_bonus(1);
                        }
                        if (stone_enemy_controller()->stone_active_value() == 0) {
                            player_record(0)->add_stone_gauge(1);
                            player_record(0)->add_blue_stone_charge(10);
                        }
                        break;
                    case item_type::yellow_stone:
                        {
                            weapon_stone_info(0)->process_item_drop(1);
                            player_record(0)->add_point_value_bonus(1);
                        }
                        if (stone_enemy_controller()->stone_active_value() == 0) {
                            player_record(0)->add_stone_gauge(1);
                            player_record(0)->add_yellow_stone_charge(10);
                        }
                        break;
                    case item_type::green_stone:
                        {
                            weapon_stone_info(0)->process_item_drop(1);
                            player_record(0)->add_point_value_bonus(1);
                        }
                        if (stone_enemy_controller()->stone_active_value() == 0) {
                            player_record(0)->add_stone_gauge(1);
                            player_record(0)->add_green_stone_charge(10);
                        }
                        break;
                    }
                    {
                        process_sound.request_effect_at(sound_effect::item_collect, link->node_access()->position.x);
                        link->node_access()->retire();
                    }
                    continue;
                } else if (link->node_access()->state != item_state::attracted && link->node_access()->state != item_state::collecting && link->node_access()->state != item_state::launched &&
                           geometry::squared_distance_xy(context->player()->position_ref(), link->node_access()->position) <
                               context->player()->item_attract_radius_value() * context->player()->item_attract_radius_value()) {
                    link->node_access()->attraction_speed = context->player()->item_attract_speed_value() / constants::three;
                    link->node_access()->state = item_state::attracted;
                }
            }
            if (animation_draw_enabled(&link->node_access()->animation)) {
                link->node_access()->animation.update();
            }
            if (animation_draw_enabled(&link->node_access()->secondary_animation)) {
                link->node_access()->secondary_animation.update();
            }
            link->node_access()->attachment.set_position(link->node_access()->position);
            link->node_access()->timer++;
            ++processed;
        }
    }
    if (constants::one > speed_scale) {
        set_speed_scale(speed_scale + 0.1f);
    }
    attract = 0;
    return 1;
}

} // namespace th20
