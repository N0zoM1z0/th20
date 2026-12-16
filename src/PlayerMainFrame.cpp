// Player main frame update (0x004F9C30): movement input, focus effect,
// walk animations, position history and option updates.
#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "Player.hpp"
#include "InputInf.hpp"
#include "EnemyController.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationFile.hpp"
#include "ItemResourceOwners.hpp"
#include "Context.hpp"
#include "SoundInf.hpp"
#include <cstdint>

namespace th20 {
extern InputInf* process_input_inf;
extern InputButtonState* process_input_views[4];
// Indexed as [direction][axis] by the frame update.
extern const std::int32_t player_direction_steps[9][2]; // 0x00572C48

} // namespace th20

using namespace th20;

std::int32_t PlayerInf::update_main_frame() {
    std::int32_t dx = 0;
    std::int32_t dy = 0;
    const std::int32_t input_view = process_input_inf->for_view(view_index);

    // The special movement mode plays its own timed animation and skips
    // normal direction decoding until the mode timer ends.
    if (movement_mode() != player_movement_mode::normal) {
        if (movement_mode_timer.equals(0)) suspend_option_animations();
        // Post-increment form: Timer::operator++(int) at 0x00423540.
        movement_mode_timer++;
        if (movement_mode() == player_movement_mode::warp_left) {
            if (movement_mode_timer.equals(1)) process_sound.request_effect(sound_effect::warp_left, 0);
            dx = -0x100;
            dy = 0;
            if (movement_mode_timer.equals(8)) {
                dx = 0xC000;
                set_option_snap_frames(1);
                set_secondary_option_snap_frames(1);
            }
        } else {
            if (movement_mode_timer.equals(1)) process_sound.request_effect(sound_effect::warp_right, 0);
            dx = 0x100;
            dy = 0;
            if (movement_mode_timer.equals(8)) {
                dx = -0xC000;
                set_option_snap_frames(1);
                set_secondary_option_snap_frames(1);
            }
        }
        // The original calls equals(8) here and discards the result.
        if (movement_mode_timer.equals(8)) {}
        if (movement_mode_timer.at_least(16)) {
            clear_option_animations();
            set_movement_mode(player_movement_mode::normal);
        } else goto finish_normal_movement;
    }

    // Input comes from the player's process view, which may be absent.
    {
            if (((input_view < 0 || process_input_views[input_view] == nullptr)
                ? 0 : process_input_views[input_view]->replay_current_bits(0x50)) == 0x50) input_direction = 5;
            else {
                if (((input_view < 0 || process_input_views[input_view] == nullptr)
                    ? 0 : process_input_views[input_view]->replay_current_bits(0x60)) == 0x60) input_direction = 7;
                else {
                    if (((input_view < 0 || process_input_views[input_view] == nullptr)
                        ? 0 : process_input_views[input_view]->replay_current_bits(0x90)) == 0x90) input_direction = 6;
                    else {
                        if (((input_view < 0 || process_input_views[input_view] == nullptr)
                            ? 0 : process_input_views[input_view]->replay_current_bits(0xA0)) == 0xA0) input_direction = 8;
                        else {
                            if (((input_view < 0 || process_input_views[input_view] == nullptr)
                                ? 0 : process_input_views[input_view]->replay_current_bits(0x20)) != 0) input_direction = 2;
                            else {
                                if (((input_view < 0 || process_input_views[input_view] == nullptr)
                                    ? 0 : process_input_views[input_view]->replay_current_bits(0x10)) != 0) input_direction = 1;
                                else {
                                    if (((input_view < 0 || process_input_views[input_view] == nullptr)
                                        ? 0 : process_input_views[input_view]->replay_current_bits(0x40)) != 0) input_direction = 3;
                                    else {
                                        if (((input_view < 0 || process_input_views[input_view] == nullptr)
                                            ? 0 : process_input_views[input_view]->replay_current_bits(0x80)) != 0) input_direction = 4;
                                        else input_direction = 0;
                                    }
                                }
                            }
                        }
                    }
                }
            }

        // The original fetches the enemy controller twice: once to test
        // presence and again to read its count.
        if (context->enemy_controller() != nullptr &&
            context->enemy_controller()->count() != 0 &&
            age.at_least(4)) {
            // Each focus-mask read is compared directly as a 32-bit result.
            if (focused != (((input_view < 0 || process_input_views[input_view] == nullptr)
                             ? 0 : process_input_views[input_view]->replay_current_bits(8)) != 0))
                focus_toggle_position = fixed_position;
            // The game intentionally requests focus a second time.
            focused = static_cast<std::uint8_t>(
                ((input_view < 0 || process_input_views[input_view] == nullptr)
                 ? 0 : process_input_views[input_view]->replay_current_bits(8)) != 0);
        } else {
            focused = 0;
            option_follow_percent = 30;
        }
    }

    // Each input-mask query is read once inside its own test; an absent
    // view yields zero.

    // Look up the signed direction step. Multiplication and addition wrap
    // as 32-bit integers.
    dx = player_direction_steps[input_direction][0];
    dy = player_direction_steps[input_direction][1];
    if (focused_mode()) {
        // focus_effect at +0x60C is a SprtID.
        if (focus_effect == std::uint32_t{0}) {
            SprtGroupInf* effect_file = context->effect_info()->animation_file(0);
            focus_effect = effect_file->spawn("effect", 19, -1, nullptr);
        }
        if (SprtInf* active = focus_effect.resolve()) {
            // Both scale arguments are computed separately, as in the original.
            if (collision_expansion_enabled()) {
                active->set_secondary_scale(
                    (collision_expansion - 1.0f) * 2.0f + 1.0f,
                    (collision_expansion - 1.0f) * 2.0f + 1.0f);
            } else {
                active->set_secondary_scale(1.0f, 1.0f);
            }
        }
        // Direction slot 5 is a signed boundary; the diagonal speed is
        // tested first.
        std::int32_t x_speed;
        if (static_cast<std::int32_t>(input_direction) >= 5) x_speed = focused_diagonal_speed;
        else x_speed = focused_speed;
        dx = static_cast<std::int32_t>(static_cast<std::uint32_t>(dx) *
                                       static_cast<std::uint32_t>(x_speed));
        std::int32_t y_speed;
        if (static_cast<std::int32_t>(input_direction) >= 5) y_speed = focused_diagonal_speed;
        else y_speed = focused_speed;
        dy = static_cast<std::int32_t>(static_cast<std::uint32_t>(dy) *
                                       static_cast<std::uint32_t>(y_speed));
    } else {
        if (focus_effect.is_valid()) {
            current_animation_pool->interrupt_handle(focus_effect.value, 1);
            focus_effect = std::uint32_t{0};
        }
        std::int32_t x_speed;
        if (static_cast<std::int32_t>(input_direction) >= 5) x_speed = normal_diagonal_speed;
        else x_speed = normal_speed;
        dx = static_cast<std::int32_t>(static_cast<std::uint32_t>(dx) *
                                       static_cast<std::uint32_t>(x_speed));
        std::int32_t y_speed;
        if (static_cast<std::int32_t>(input_direction) >= 5) y_speed = normal_diagonal_speed;
        else y_speed = normal_speed;
        dy = static_cast<std::int32_t>(static_cast<std::uint32_t>(dy) *
                                       static_cast<std::uint32_t>(y_speed));
    }
    {
    // Extra motion is added to X before Y is loaded. Unsigned intermediate
    // addition keeps 32-bit wraparound.
    dx = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(dx) +
        static_cast<std::uint32_t>(static_cast<std::int32_t>(extra_motion.x * 128.0f)));
    dy = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(dy) +
        static_cast<std::uint32_t>(static_cast<std::int32_t>(extra_motion.y * 128.0f)));
    // Both components are scaled only after both contributions are added.
    dx = static_cast<std::int32_t>(static_cast<float>(dx) * movement_scale);
    dy = static_cast<std::int32_t>(static_cast<float>(dy) * movement_scale);
    }

finish_normal_movement:
    // Walk animation scripts at +0x22A0 use entries 1 to 4. The previous X
    // direction is kept at +0x674 for each transition.
    if (dx < 0 && static_cast<std::int32_t>(last_move_x) >= 0)
        animation_file->bind_animation(&animation, animation_scripts[1], nullptr);
    else if (dx == 0 && static_cast<std::int32_t>(last_move_x) < 0)
        animation_file->bind_animation(&animation, animation_scripts[2], nullptr);
    if (dx > 0 && static_cast<std::int32_t>(last_move_x) <= 0)
        animation_file->bind_animation(&animation, animation_scripts[3], nullptr);
    else if (dx == 0 && static_cast<std::int32_t>(last_move_x) > 0)
        animation_file->bind_animation(&animation, animation_scripts[4], nullptr);

    last_move_x = static_cast<std::uint32_t>(dx);
    last_move_y = static_cast<std::uint32_t>(dy);
    apply_move_delta(dx, dy);
    if (focus_effect.is_valid()) focus_effect.set_position_forward(position_ref());

    // Shift the 33-entry position history one slot when the player moved.
    // The original tests dy before dx.
    if (dy || dx) {
        for (std::int32_t index = 0;
             index < static_cast<std::int32_t>(position_history.size()) - 1; ++index) {
            position_history.at(static_cast<std::int32_t>(position_history.size()) - 1 - index) =
                position_history.at(static_cast<std::int32_t>(position_history.size()) - 2 - index);
        }
        position_history.at(0) = fixed_position_ref();
    }

    if (((entity_flags.bits >> player_flag::options_suspended_bit) & 1u) != 0) ++option_suspend_frames;
    // begin() and end() are each called once per loop (0x004FA78D,
    // 0x004FA798) and the cached pointers are compared during iteration.
    auto& primary_group = options;
    for (auto* primary_it = primary_group.begin(), *primary_end = primary_group.end();
         primary_it != primary_end; ++primary_it) {
        PlayerOption* const primary_current = primary_it;
        update_option_frame(primary_current);
    }
    auto& secondary_group = secondary_options;
    for (auto* secondary_it = secondary_group.begin(), *secondary_end = secondary_group.end();
         secondary_it != secondary_end; ++secondary_it) {
        PlayerOption* const secondary_current = secondary_it;
        update_option_frame(secondary_current);
    }
    if (static_cast<std::int32_t>(option_suspend_frames) >= 30) option_count = 0;
    return 0;
}
