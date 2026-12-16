// Player state frame and its seven-state switch (0x004F7430).
#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "FloatConstants.hpp"
#include "SprtCtrlInf.hpp"
#include "ReplayRecords.hpp"
#include "Player.hpp"
#include "InputInf.hpp"
#include "AnimationFile.hpp"
#include "GameController.hpp"
#include "Bomb.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "Item.hpp"
#include "HitCtrlInf.hpp"
#include "FrontInfDialogueCommand.hpp"
#include "ClockScalar.hpp"
#include "MotionMath.hpp"

namespace th20 {
extern InputInf* process_input_inf;
extern InputButtonState* process_input_views[4];
extern const FVector player_zero_motion;

} // namespace th20

using namespace th20;

std::int32_t PlayerInf::update_state_frame() {
    current_animation_pool->select_view(view_index);
    const std::int32_t input_view = process_input_inf->for_view(view_index);
    switch (state_value()) {
    case player_state::absent:
        state_timer = 0;
        position = {0.0f, constants::screen_height, 0.0f};
        fixed_position = {0, 480};
        break;
    case player_state::respawning: {
        if (state_timer.at_most(1))
            animation_file->bind_animation(&animation, animation_scripts[0]);
        const std::int32_t fixed_y =
            static_cast<std::int32_t>(static_cast<std::uint32_t>(
                static_cast<std::int32_t>(state_timer)) * static_cast<std::uint32_t>(-0x2800)) / 60 + 0xf000;
        fixed_position_ref().y = fixed_y;
        position_ref().y = static_cast<float>(fixed_position_ref().y) / constants::one_hundred_twenty_eight;
        set_option_snap_frames(1);
        {
            auto& history = position_history;
            for (auto* current = history.begin(), *end = history.end(); current != end; ++current) {
                IntPoint* slot = current;
                *slot = fixed_position_ref();
            }
        }
        if (state_timer.at_least(30)) {
            context->bullet_controller()->cancel_near_limited(
                position_ref(), 640.0f, 0, 99999, 0);
            context->laser_controller()->cancel_near(position_ref(), 640.0f, 0, 0);
            context->hit_controller()->create_circle(
                position_ref(), 120.0f, 0.0f, 1, 10).enable_bomb_damage();
        } else {
            const float radius = (static_cast<float>(static_cast<std::int32_t>(state_timer)) *
                                  constants::five_hundred_twelve) / constants::thirty +
                                  constants::sixty_four;
            context->laser_controller()->cancel_near(death_position, radius, 0, 1);
            context->laser_controller()->cancel_near(death_position, radius / 4.0f, 0, 0);
        }
        if (state_timer.at_least(60)) {
            clear_option_animations();
            set_state_value(player_state::normal);
            state_timer = 0;
            goto active_state;
        }
        break;
    }
    case player_state::normal:
active_state:
        if (state_timer.at_most(1))
            animation_file->bind_animation(&animation, animation_scripts[0]);
        if (current_game_controller->combat_frozen() == 0 &&
            context->bomb_controller() != nullptr && context->bomb_controller()->can_start()) {
            if (((input_view < 0 || process_input_views[input_view] == nullptr)
                 ? 0 : process_input_views[input_view]->replay_pressed_bits(input_button::bomb)) != 0)
                context->bomb_controller()->start_bomb();
        }
        update_main_frame();
        break;
    case player_state::deathbomb_window:
        if (state_timer.at_least(static_cast<std::int32_t>(deathbomb_window))) {
            enter_death_state();
            goto death_state;
        } else {
            if (context->bomb_controller() != nullptr) {
                if (((input_view < 0 || process_input_views[input_view] == nullptr)
                     ? 0 : process_input_views[input_view]->replay_pressed_bits(input_button::bomb)) != 0) {
                    if (context->bomb_controller()->can_start()) {
                        context->bomb_controller()->start_bomb();
                        revive_after_bomb();
                    }
                }
            }
        }
        break;
    case player_state::dying: {
death_state:
        if (state_timer.equals(3)) {
            if (player_record(0)->available_option_count() >= 4)
                player_record(0)->consume_power((player_record(0)->starting_power() * 80) / 100);
            else if (player_record(0)->available_option_count() >= 3)
                player_record(0)->consume_power((player_record(0)->starting_power() * 60) / 100);
            else if (player_record(0)->available_option_count() >= 2)
                player_record(0)->consume_power((player_record(0)->starting_power() * 50) / 100);
            else
                player_record(0)->consume_power((player_record(0)->starting_power() * 40) / 100);
            FVector target(0.0f, position_ref().y - constants::half_playfield_height, 0.0f);
            const float drop_direction = direction_from(target);
            const std::int32_t item_types[7] = {1, 1, 1, 1, 1, 1, 1};
            for (std::int32_t index = 0; index < 7; ++index) {
                const float angle = ((static_cast<float>(index) * constants::pi) /
                                     constants::twenty_eight + drop_direction) -
                                    (constants::pi * constants::three_and_a_half) /
                                     constants::twenty_eight;
                item_controller(0)->spawn(item_types[index], position_ref(), 0xffffffffu,
                                         angle, 3.0f, 0, 0, -1);
            }
            rebuild_option_animations(-1);
        }
        if (state_timer.at_least(30)) {
            if (((entity_flags.bits >> player_flag::respawn_cancels_bullets_bit) & 1u) != 0)
                context->bullet_controller()->cancel_near(position_ref(), 80.0f, 0);
            if (player_record(0)->clamped_lives() < 0) {
                if (state_timer.equals(30)) {
                    if (!current_replay_record->is_playing_back())
                        current_pause->open_stage_result();
                    state_timer++;
                    break;
                }
            }
            set_state_value(player_state::respawning);
            default_timer_clock.set(constants::one);
            hit_controller(0)->create_circle(position_ref(), 32.0f,
                                            16.0f, 30, 150);
            std::int32_t bombs = 0;
            if (player_record(0)->clamped_bombs() < 2)
                bombs += player_record(0)->clamped_default_bombs();
            else
                bombs += player_record(0)->clamped_bombs();
            player_record(0)->set_bombs(bombs);
            death_position = position_ref();
            set_position_xy(0.0f, constants::screen_height);
            invulnerability_timer = 280;
            state_timer = 0;
        }
        break;
    }
    case player_state::clearing_lasers:
        if (state_timer.equals(4)) {}
        else if (state_timer.equals(15)) context->laser_controller()->cancel_all(1, 0);
        else if (state_timer.equals(30)) {}
        break;
    case player_state::knockback: {
        FVector movement;
        direction.to_vector(movement, nullptr, constants::one);
        normalize_to_length(movement, movement,
            constants::two - (static_cast<float>(static_cast<std::int32_t>(state_timer)) * constants::two) /
                         constants::forty);
        apply_move_delta(static_cast<std::int32_t>(movement.x * constants::one_hundred_twenty_eight),
                         static_cast<std::int32_t>(movement.y * constants::one_hundred_twenty_eight));
        if (state_timer.at_least(40)) {
            state = player_state::normal;
            state_timer = 0;
        }
        break;
    }
    }
    if (never_started_countdown.greater_than(0)) never_started_countdown--;
    if (invulnerability_timer.greater_than(0)) {
        invulnerability_timer--;
        auto& display = animation;
        if (state_timer.every(3) != 0) {
            display.set_secondary_color(0xff0000ffu);
            display.base.flags.script_bits.color_mode = anm_color_mode::secondary;
        } else animation.base.flags.script_bits.color_mode = anm_color_mode::primary;
    } else {
        animation.base.flags.script_bits.color_mode = anm_color_mode::primary;
        if (clock_accelerated() != 0) {
            auto& display = animation;
            if (state_timer % 8 < 4) {
                display.set_secondary_color(0xffff0000u);
                display.base.flags.script_bits.color_mode = anm_color_mode::secondary;
            }
        } else if (1.01f < motion_scale_value()) {
            auto& display = animation;
            if (state_timer % 8 < 4) {
                display.set_secondary_color(0xffffff00u);
                display.base.flags.script_bits.color_mode = anm_color_mode::secondary;
            }
        }
    }
    movement_scale = constants::one;
    set_extra_motion(player_zero_motion);
    animation.update();
    if (collision_expansion_enabled() != 0) {
        if (interpolation.duration_value() != 0) collision_expansion = interpolation.sample();
        if (interpolation.duration_value() == 0 || static_cast<std::int32_t>(state_timer) % 3 != 0)
            animation.set_scale(collision_expansion, collision_expansion);
        else animation.set_scale(constants::one, constants::one);
    } else animation.set_scale(constants::one, constants::one);
    state_timer++;
    age++;
    shots.update_frame();
    feedback.update();
    return chain_action::continue_chain;
}

namespace th20 {
// FunctionChain update callback; userdata is the Player.
std::int32_t player_state_frame_callback(void* userdata) {
    return static_cast<Player*>(userdata)->update_state_frame();
}

} // namespace th20
