// Complete native Player main frame at 0x004F9C30.
// The otherwise unused Timer comparison has an empty conditional body;
// it stays separate from the following 16-frame exit test.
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
// Original +0x5EC..+0x616 computes genuine sizeof(int)*0 and
// sizeof(int)*1 inner subscripts, then indexes nine signed (x,y) rows.
// A flat IntPoint[9] matched the values but omitted those native i386 ops.
extern const std::int32_t player_direction_steps[9][2]; // original 0x00572C48

// Source-level owner of the entire original frame; this is independent of
// the separately exact Player::frame_changed() (25B at 0x004C0CE0).
} // namespace th20

using namespace th20;

std::int32_t PlayerInf::update_main_frame() {
    std::int32_t dx = 0;
    std::int32_t dy = 0;
    const std::int32_t input_view = process_input_inf->for_view(view_index);

    // The two-bit special movement mode plays its own timed animation and
    // suppresses normal direction decoding until the native mode timer ends.
    if (movement_mode() != 0) {
        if (movement_mode_timer.equals(0)) suspend_option_animations();
        // Original E8 at 0x004F9CBC targets the distinct 22B
        // Timer::operator++(int) at 0x00423540, not the 20B prefix
        // Timer::operator++() at 0x00429400. Both are real native bodies.
        movement_mode_timer++;
        if (movement_mode() == 1) {
            if (movement_mode_timer.equals(1)) process_sound.request_effect(0x51, 0);
            dx = -0x100;
            dy = 0;
            if (movement_mode_timer.equals(8)) {
                dx = 0xC000;
                set_option_snap_frames(1);
                set_secondary_option_snap_frames(1);
            }
        } else {
            if (movement_mode_timer.equals(1)) process_sound.request_effect(0x50, 0);
            dx = 0x100;
            dy = 0;
            if (movement_mode_timer.equals(8)) {
                dx = -0xC000;
                set_option_snap_frames(1);
                set_secondary_option_snap_frames(1);
            }
        }
        // The native equals(8) call has no following action. Keep its
        // empty condition separate from the 16-frame endpoint check.
        if (movement_mode_timer.equals(8)) {}
        if (movement_mode_timer.at_least(16)) {
            clear_option_animations();
            set_movement_mode(0);
        } else goto finish_normal_movement;
    }

    // Original input routing is a live, possibly absent process view. Do not
    // invent a fallback device or apply masks to the wrong Player.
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

        // The immutable original deliberately fetches the Context controller
        // twice: first to test presence, then again to read its count.
        // Do not cache one result or mask a missing original E8 behind the
        // compiler's /sdl-induced security-cookie call.
        if (context->enemy_controller() != nullptr &&
            context->enemy_controller()->count() != 0 &&
            age.at_least(4)) {
            // Both native focus-mask reads return into one-use 32-bit
            // conditional slots ([ebp-0x48] and [ebp-0x50]). Directly
            // using their results recovers the original DWORD comparisons,
            // rather than introducing bool/local-to-local copies.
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

    // The original uses each of the eight input-mask results only once.
    // Keeping each conditional read in its test avoids /Od locals that
    // copied the return value again before comparing it; every absent
    // view still produces the original zero and every valid view calls
    // the genuine replay_current_bits exactly once per tested direction.

    // All nine signed (dx,dy) direction pairs were independently read from
    // the locked original 0x00572C48 table. Multiplication/addition wraps as
    // observed by the 32-bit original IMUL and integer input lanes.
    dx = player_direction_steps[input_direction][0];
    dy = player_direction_steps[input_direction][1];
    if (focused_mode()) {
        // Native Player+0x60C is constructed as a real SprtID.
        // Its equality call has the exact 45-byte original physical code
        // also used by EffectAnimationHandle::matches_value at 0x00449430.
        if (focus_effect == std::uint32_t{0}) {
            SprtGroupInf* effect_file = context->effect_info()->animation_file(0);
            focus_effect = effect_file->spawn("effect", 19, -1, nullptr);
        }
        if (SprtInf* active = focus_effect.resolve()) {
            // Native original computes BOTH float scale argument expressions
            // independently; sharing a local scale changes original globals
            // and compiler reference fields even though normal values agree.
            if (collision_expansion_enabled()) {
                active->set_secondary_scale(
                    (collision_expansion - 1.0f) * 2.0f + 1.0f,
                    (collision_expansion - 1.0f) * 2.0f + 1.0f);
            } else {
                active->set_secondary_scale(1.0f, 1.0f);
            }
        }
        // Original native CMP/JL makes direction slot 5 a SIGNED
        // boundary and tests the high (diagonal) speed branch first.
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
    // Original +0x849..+0x880 accumulates X *before* loading Y:
    // convert extra_motion.x, add to dx, store dx; only then convert
    // extra_motion.y, add to dy, store dy. The previous stored_x/stored_y
    // pair kept both results live and generated non-original stack copies.
    // Unsigned intermediate addition preserves native 32-bit wraparound.
    dx = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(dx) +
        static_cast<std::uint32_t>(static_cast<std::int32_t>(extra_motion.x * 128.0f)));
    dy = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(dy) +
        static_cast<std::uint32_t>(static_cast<std::int32_t>(extra_motion.y * 128.0f)));
    // The original scales both accumulated components only after both
    // native source vector contributions have been consumed.
    dx = static_cast<std::int32_t>(static_cast<float>(dx) * movement_scale);
    dy = static_cast<std::int32_t>(static_cast<float>(dy) * movement_scale);
    }

finish_normal_movement:
    // Original native four script lookups at Player+0x22A0 index the
    // SECOND THROUGH FIFTH entries: +4,+8,+12,+16 bytes. The older
    // [0..3] source was an actual off-by-one animation behavior error.
    // Keep the previous X direction in +0x674 for each transition.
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

    // The original tests dy before dx, and each of the 33 history slots
    // shifts one element at a time. The RHS element is fully loaded into
    // an eight-byte value before calling the destination accessor.
    // Natural direct struct assignment gives those native value lifetimes
    // without copying an additional temporary into another stack slot.
    if (dy || dx) {
        for (std::int32_t index = 0;
             index < static_cast<std::int32_t>(position_history.size()) - 1; ++index) {
            position_history.at(static_cast<std::int32_t>(position_history.size()) - 1 - index) =
                position_history.at(static_cast<std::int32_t>(position_history.size()) - 2 - index);
        }
        position_history.at(0) = fixed_position_ref();
    }

    if (((entity_flags.bits >> 1) & 1u) != 0) ++option_suspend_frames;
    // Original 0x004FA78D/0x004FA798 call begin/end ONCE, on one
    // saved receiver, then compare the cached pointers during iteration.
    // A copied per-frame option pointer is the original call-argument
    // local; recomputing end() inside the loop is not the native ABI.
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
