#include "AnimationRuntimeOwner.hpp"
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
extern const float native_one;
extern const float native_two;
extern const float native_screen_height_448_56d7c0;
extern const float native_screen_rect_inner_width_384_56cda4;
extern const float native_zero_56e0e8;
extern const float native_three;
extern const float native_eight_56d7bc;
std::uint32_t __fastcall animation_draw_enabled(Animation* animation);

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
            if (link->node_access()->state == 0) {
                continue;
            }
            if (link->node_access()->state == 5) {
                --link->node_access()->delay;
                if (link->node_access()->delay < 0) {
                    link->node_access()->activate();
                }
                continue;
            } else if (link->node_access()->state == 1) {
                if (link->node_access()->delay > 0) {
                    --link->node_access()->delay;
                    if (link->node_access()->delay <= 0) {
                        link->node_access()->spawn_effect();
                    }
                    continue;
                }
                if ((context->player()->state_value() != 2 && context->player()->state_value() != 4 &&
                     context->player()->position_ref().y < context->player()->motion_parameter_10_value()) ||
                    context->bomb_controller()->active_for(60) || current_front->has_dialogue()) {
                    link->node_access()->attraction_speed = context->player()->motion_parameter_00_value();
                    link->node_access()->state = 3;
                    goto chase_player;
                } else {
                    {
                        link->node_access()->position +=
                            link->node_access()->velocity * static_cast<float>(default_timer_clock) * speed_scale;
                    }
                    link->node_access()->velocity.y += static_cast<float>(default_timer_clock) * 0.03f * speed_scale;
                    if (link->node_access()->timer.at_least(32)) {
                        // The native age test has no conditional action.
                    }
                    if (link->node_access()->velocity.y >= native_zero_56e0e8) {
                        link->node_access()->velocity.x = 0.0f;
                    }
                    if (link->node_access()->velocity.y > native_two) {
                        link->node_access()->velocity.y = 2.0f;
                    }
                    if (link->node_access()->position.y > 16.0f + native_screen_height_448_56d7c0 + native_eight_56d7bc ||
                        scalar_math::absolute(link->node_access()->position.x) >=
                            native_screen_rect_inner_width_384_56cda4 / native_two + native_eight_56d7bc) {
                        link->node_access()->retire();
                        continue;
                    }
                }
            } else if (link->node_access()->state == 2) {
                { link->node_access()->position += link->node_access()->velocity * static_cast<float>(default_timer_clock); }
                link->node_access()->velocity.y += static_cast<float>(default_timer_clock) * 0.03f;
                if (link->node_access()->velocity.y >= native_zero_56e0e8) {
                    link->node_access()->state = 1;
                }
                if (link->node_access()->position.y > 16.0f + native_screen_height_448_56d7c0 + native_eight_56d7bc ||
                    scalar_math::absolute(link->node_access()->position.x) >=
                        native_screen_rect_inner_width_384_56cda4 / native_two + native_eight_56d7bc) {
                    link->node_access()->retire();
                    continue;
                }
            } else if (link->node_access()->state == 3) {
chase_player:
                const float chase_heading = context->player()->direction_to(link->node_access()->position);
                polar(link->node_access()->velocity, chase_heading, link->node_access()->attraction_speed);
                { link->node_access()->position += link->node_access()->velocity * static_cast<float>(default_timer_clock); }
                if (12.0f > link->node_access()->attraction_speed) {
                    link->node_access()->attraction_speed += 0.2f;
                }
                if (context->player()->state_value() == 4) {
                    link->node_access()->state = 1;
                    link->node_access()->velocity.x = 0.0f;
                    link->node_access()->velocity.y = 0.0f;
                }
            } else if (link->node_access()->state == 4) {
                if ((context->player()->state_value() != 2 && context->player()->state_value() != 4 &&
                     context->player()->position_ref().y < context->player()->motion_parameter_10_value()) ||
                    context->bomb_controller()->active_for(60) || current_front->has_dialogue()) {
                    link->node_access()->attraction_speed = context->player()->motion_parameter_00_value();
                    link->node_access()->state = 3;
                    goto chase_player;
                }
                const float attraction_heading = context->player()->direction_to(link->node_access()->position);
                polar(link->node_access()->velocity, attraction_heading, link->node_access()->attraction_speed);
                { link->node_access()->position += link->node_access()->velocity * static_cast<float>(default_timer_clock); }
                if (12.0f > link->node_access()->attraction_speed) {
                    link->node_access()->attraction_speed += 0.2f;
                }
                if (context->player()->state_value() == 4) {
                    link->node_access()->state = 1;
                    link->node_access()->velocity.x = 0.0f;
                    link->node_access()->velocity.y = 0.0f;
                }
            }

            if (context->player()->state_value() != 2) {
                // The native path computes a rectangle with zero width and height before the distance tests.
                Vector3 collision_minimum, collision_maximum;
                collision_minimum.x = link->node_access()->position.x - 0.0f / native_two;
                collision_minimum.y = link->node_access()->position.y - 0.0f / native_two;
                collision_maximum.x = link->node_access()->position.x + 0.0f / native_two;
                collision_maximum.y = link->node_access()->position.y + 0.0f / native_two;
                if (geometry::squared_distance_xy(context->player()->position_ref(), link->node_access()->position) <
                        context->player()->motion_parameter_04_value() * context->player()->motion_parameter_04_value() ||
                    (attract != 0 && 256.0f >
                        geometry::squared_distance_xy(attraction_center, link->node_access()->position))) {
                    switch (link->node_access()->type) {
                    case 2:
                    case 15:
                        { item_award_reward_type_1(link->node_access()); }
                        break;
                    case 8:
                        { item_award_life_reward(link->node_access()); }
                        break;
                    case 1:
                        { item_award_reward_type_0(link->node_access()); }
                        break;
                    case 3:
                        { item_award_reward_type_2(link->node_access()); }
                        break;
                    case 6:
                        { player_record(0)->tick_progress_d0(1); }
                        break;
                    case 7:
                        { player_record(0)->advance_progress_cc(1); }
                        break;
                    case 4:
                        { player_record(0)->tick_progress_c0(1); }
                        break;
                    case 5:
                        { player_record(0)->advance_progress_c4(); }
                        break;
                    case 9:
                    case 13:
                        {
                            weapon_stone_info(0)->process_item_drop(1);
                            player_record(0)->add_field_44(1);
                        }
                        if (stone_enemy_controller()->byte_b0_value() == 0) {
                            player_record(0)->add_field_5c(1);
                            player_record(0)->add_field_64(10);
                        }
                        break;
                    case 10:
                        {
                            weapon_stone_info(0)->process_item_drop(1);
                            player_record(0)->add_field_44(1);
                        }
                        if (stone_enemy_controller()->byte_b0_value() == 0) {
                            player_record(0)->add_field_5c(1);
                            player_record(0)->add_field_68(10);
                        }
                        break;
                    case 11:
                        {
                            weapon_stone_info(0)->process_item_drop(1);
                            player_record(0)->add_field_44(1);
                        }
                        if (stone_enemy_controller()->byte_b0_value() == 0) {
                            player_record(0)->add_field_5c(1);
                            player_record(0)->add_field_6c(10);
                        }
                        break;
                    case 12:
                        {
                            weapon_stone_info(0)->process_item_drop(1);
                            player_record(0)->add_field_44(1);
                        }
                        if (stone_enemy_controller()->byte_b0_value() == 0) {
                            player_record(0)->add_field_5c(1);
                            player_record(0)->add_field_70(10);
                        }
                        break;
                    }
                    {
                        process_sound.request_effect_at(0x25, link->node_access()->position.x);
                        link->node_access()->retire();
                    }
                    continue;
                } else if (link->node_access()->state != 4 && link->node_access()->state != 3 && link->node_access()->state != 2 &&
                           geometry::squared_distance_xy(context->player()->position_ref(), link->node_access()->position) <
                               context->player()->motion_parameter_08_value() * context->player()->motion_parameter_08_value()) {
                    link->node_access()->attraction_speed = context->player()->motion_parameter_00_value() / native_three;
                    link->node_access()->state = 4;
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
    if (native_one > speed_scale) {
        set_speed_scale(speed_scale + 0.1f);
    }
    attract = 0;
    return 1;
}

} // namespace th20
