// Per-frame update of one Player option (0x004FA860).
#include "GameplayProtocol.hpp"
#include "Player.hpp"
#include "AnimationFile.hpp"
#include "PlayerRecord.hpp"
#include "WeaponStoneInfo.hpp"
#include "ShotData.hpp"
#include "Session.hpp"
#include "Vector3.hpp"

#include <cstdint>
#include <utility>

namespace th20 {
void __fastcall cancel_animation_handle(const SprtID&);

} // namespace th20

using namespace th20;

std::int32_t PlayerInf::update_option_frame(PlayerOption* option) {
    FVector presentation_position;
    if (option->state == player_option_state::inactive) return 0;

    if (option->focus_state.focused != player(0)->focused_mode()) {
        // The unfocused alternate option script only starts once the
        // clamped option limit is reached.
        if (context->player_record()->clamped_option_units() >=
            context->player_record()->clamped_option_cap()) {
            { option->full_power_animation.retire(); }
            auto* file = animation_file_ref();
            auto* table = shot_data->full_power_option_scripts;
            const auto displacement = weapon_stone_info(0)->option_script_variant() * 4;
            const auto script = *reinterpret_cast<const std::int32_t*>(
                reinterpret_cast<const std::uint8_t*>(table) + displacement);
            option->full_power_animation = file->spawn(nullptr, script, -1, nullptr);
            option->full_power_animation.interrupt_from_label7(0);
        }
        { option->body_animation.retire(); }
        auto* file = animation_file_ref();
        auto* table = shot_data->option_scripts;
        const auto displacement = weapon_stone_info(0)->option_script_variant() * 4;
        const auto script = *reinterpret_cast<const std::int32_t*>(
            reinterpret_cast<const std::uint8_t*>(table) + displacement);
        option->body_animation = file->spawn(nullptr, script, 14, nullptr);
        option->body_animation.interrupt_from_label7(0);
        option->focus_state.focused = player(0)->focused_mode();
    }

    if (((entity_flags.bits >> player_flag::options_suspended_bit) & 1u) == 0) {
        if (((option->focus_state.flags >> player_option_flag::position_held_bit) & 1u) == 0) {
            // The unfocused branch falls through into the focused
            // (offsets[1]) branch.
            if (!focused_mode()) {
                option->fixed_position = fixed_position_ref() + option->offsets[0];
                if (option->unfocused_motion != 0) {
                    (option->*(option->unfocused_motion))();
                }
            } else {
                option->fixed_position = fixed_position_ref() + option->offsets[1];
                if (option->focused_motion != 0) {
                    (option->*(option->focused_motion))();
                }
            }
        }
    } else {
        option->fixed_position = fixed_position_ref();
        if (static_cast<std::int32_t>(option_suspend_frames) >= 30) {
            option->state = player_option_state::inactive;
            cancel_animation_handle(option->body_animation);
            cancel_animation_handle(option->full_power_animation);
            return 0;
        }
    }

    if (option->snap_frames == 0) {
        IntPoint diff;
        if (static_cast<std::int32_t>(option_follow_percent) >= 30) {
            diff = ((option->fixed_position - option->previous_fixed_position) * static_cast<std::int32_t>(option_follow_percent)) / 100;
            if (diff != 0) {
                option->previous_fixed_position += diff;
            } else {
                option->previous_fixed_position = option->fixed_position;
            }
        }
    } else {
        --option->snap_frames;
        option->previous_fixed_position = option->fixed_position;
    }

    option->previous_fixed_position.to_vector3(presentation_position);
    option->body_animation.set_position(presentation_position);
    option->full_power_animation.set_position(presentation_position);
    option->previous_position = presentation_position;
    return 0;
}
