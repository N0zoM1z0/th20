// Player option-animation rebuild (0x004FACA0). The shot-data script tables
// at +0x88/+0xA8 are known; the rest of that file layout is not.
#include "GameplayProtocol.hpp"
#include "Player.hpp"
#include "AnimationFile.hpp"
#include "PlayerRecord.hpp"
#include "WeaponStoneInfo.hpp"
#include "ShotData.hpp"
#include "SprtCtrlInf.hpp"
#include "Session.hpp"
#include <utility>

namespace th20 {
void __fastcall cancel_animation_handle(const SprtID&);
void __fastcall clear_animation_handle_value(SprtID&);

} // namespace th20

using namespace th20;

void PlayerInf::rebuild_option_animations(std::int32_t requested_count) {
    PlayerOption* option;
    current_animation_pool->select_view(view_index);
    shots.set_options_rebuilt(1);
    std::uint32_t i;

    if (requested_count < 0) {
        requested_count = context->player_record()->available_option_count();
    }
    const std::int32_t count = context->player_record()->available_option_count();
    if (context->player_record()->clamped_option_units() >=
        context->player_record()->clamped_option_cap()) {
        option = &options.at(0);
        for (i=0; static_cast<std::int32_t>(i)<count; ++i,++option) {
            option->full_power_animation.retire();
            if (context->player()->animation_file_ref() != nullptr) {
                SprtGroupInf* file = context->player()->animation_file_ref();
                // The full-power option scripts at +0xA8 are indexed by a
                // byte displacement computed after taking the table base.
                const std::int32_t* script_table = shot_data->full_power_option_scripts;
                const std::int32_t displacement = weapon_stone_info(0)->option_script_variant() * 4;
                const std::int32_t script = *reinterpret_cast<const std::int32_t*>(reinterpret_cast<const std::uint8_t*>(script_table)+displacement);
                option->full_power_animation = file->spawn_front(nullptr,script,-1,nullptr);
            }
            option->full_power_animation.resolve()->entity_position_ref().y = -999.0f;
        }
    } else {
        option = &options.at(0);
        for (i=0; i<10; ++i,++option) {
            cancel_animation_handle(option->full_power_animation);
            clear_animation_handle_value(option->full_power_animation);
        }
    }

    if (context->player()->active_option_count() != count) {
        option = &options.at(0);
        i=0;
        for (; static_cast<std::int32_t>(i)<count; ++i,++option) {
            option->focus_state.focused = player(0)->focused_mode();
            option->body_animation.retire();
            option->option_index = i;

            IntPoint& first_dest = option->offsets[0];
            first_dest.assign_scaled(*context->weapon_stone_info()->unfocused_offset(count,i));
            IntPoint& second_dest = option->offsets[1];
            { second_dest.assign_scaled(*context->weapon_stone_info()->focused_offset(count,i)); }

            const IntPoint& player_position = context->player()->fixed_position_ref();
            const IntPoint* offset;
            if (context->player()->focused_mode()) {
                offset = &options.at(i).offsets[1];
            } else {
                offset = &options.at(i).offsets[0];
            }
            const IntPoint* chosen_ptr = offset;
            const IntPoint* chosen2_ptr = chosen_ptr;
            alignas(8) IntPoint copied_position = std::move(player_position + *chosen2_ptr);
            IntPoint* destination = &options.at(i).fixed_position;
            *destination = copied_position;
            option->previous_fixed_position = *destination;

            SprtGroupInf* file = context->player()->animation_file_ref();
            // Indexed by a byte displacement after taking the table base.
            const std::int32_t* script_table = shot_data->option_scripts;
            const std::int32_t displacement = weapon_stone_info(0)->option_script_variant() * 4;
            const std::int32_t script = *reinterpret_cast<const std::int32_t*>(reinterpret_cast<const std::uint8_t*>(script_table)+displacement);
            option->body_animation = file->spawn(nullptr,script,14,nullptr);
            option->body_animation.resolve()->entity_position_ref().y = -999.0f;
            option->state=player_option_state::active;
            option->unread_cleared_on_rebuild=0;
            option->focus_state.flags &= ~player_option_flag::position_held;
            option->unread_cleared_on_spawn=0;
            weapon_stone_info(0)->initialize_option_pair(option,i);
        }
        for (; i<10; ++i,++option) {
            option->state=player_option_state::inactive;
            option->unread_cleared_on_rebuild=0;
            cancel_animation_handle(option->body_animation);
        }
        option_count=count;
        context->player()->set_option_snap_frames(1);
    }
    option = &secondary_options.at(0);
    for (i=0;i<12;++i,++option) {
        option->state=player_option_state::inactive;
        option->unread_cleared_on_rebuild=0;
        option->focus_state.flags &= ~player_option_flag::position_held;
    }
}
