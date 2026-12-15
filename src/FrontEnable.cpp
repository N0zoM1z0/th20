#include "HudGauge.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "TextLine.hpp"
#include "Player.hpp"
#include "Session.hpp"
#include "Graphics.hpp"
#include "GameController.hpp"
#include "ItemResourceOwners.hpp"

namespace th20 {

std::int32_t starting_new_game();
void __fastcall cancel_animation_handle(const AnimationHandle& handle);
void __fastcall cancel_animation_handle_mode3(const AnimationHandle& handle);

AnimationHandle AnimationFile::spawn_flag4(const char* expected_stem,
        std::int32_t script, std::int32_t layer, Animation** output) {
    return spawn(expected_stem, script, nullptr, 0.0f, layer, 4, output);
}

std::int32_t PlayerRecord::profile_kind() {
    return field_08_value();
}
std::int32_t Session::primary_profile_kind_forward() {
    return contexts[0].player_record()->profile_kind();
}

void FrontInf::clear_handle_104() {
    if (handle_104 != 0) {
        cancel_animation_handle(handle_104);
        handle_104 = 0;
    }
}

void FrontInf::enable() {
    TaskInfo::enable();
    if (field_150) field_150->enable();
    if (handle_13c == 0)
        handle_13c = front_file->spawn_flag4("front", 0, nullptr);
    if (*progress_handles_50.slot(0) == nullptr) {
        for (std::int32_t i = 0; i < 7; ++i)
            handles_10[i] = front_file->spawn_flag4("front", i + 32, -1,
                                                   progress_handles_50.slot(i));
        for (std::int32_t i = 0; i < 7; ++i)
            handles_2c[i] = front_file->spawn_flag4("front", i + 40, -1,
                                                   progress_handles_6c.slot(i));
        for (std::int32_t i = 0; i < 2; ++i) {
            handles_48[i] = current_ascii->current_animation_file()->spawn(
                nullptr, i + 2, -1, animations_88.slot(i));
            (*animations_88.slot(i))->clear_flag0_recursively();
            AnimationFlagByte0B& placement = (*animations_88.slot(i))->base.flags.bits_0b;
            placement.viewport_placement_mode = 0;
        }
    }
    update_progress_handles_50(player_record(0)->clamped_field_b8(),
                               player_record(0)->clamped_field_c0(),
                               player_record(0)->clamped_field_bc());
    update_progress_handles_6c(player_record(0)->clamped_field_cc(),
                               player_record(0)->clamped_field_d0(),
                               player_record(0)->clamped_field_d8());
    if (process_graphics.field_b0c_value() != 8 && session.flag5_value() == 0 &&
        !session.field_70_is_two())
        message_file->spawn(nullptr, 1, -1, nullptr);
    if (session.flag5_value() != 0)
        front_file->spawn("front", 110, -1, nullptr);
    if (handle_90 == 0)
        handle_90 = front_file->spawn("front", 100, -1, nullptr);
    if ((session.clamped_field_1f4() == 1 && current_game_controller->restart() == 0 &&
         session.clamped_continue_count() == 0) || ((front_flags.bits >> 13) & 1) != 0) {
        AnimationHandle marker = front_file->spawn("front", 57, -1, nullptr);
        Vector3 position;
        position.x = 0.0f;
        position.y = player(0)->motion_parameter_10_value() * 2.0f - 80.0f;
        position.z = 0.0f;
        marker.set_position(position);
        front_flags.bits &= ~0x2000u;
    }
    if (starting_new_game() != 0) {
        handle_f8 = front_file->spawn("front", session.mode() + 69, -1, nullptr);
        cancel_animation_handle_mode3(handle_f8);
        StoneMenuInfo* menu = stone_menu_info();
        menu->transition(1);
    }
    handle_fc = front_file->spawn("front", session.mode() + 75, -1, nullptr);
    handle_100 = front_file->spawn("front", session.primary_profile_kind_forward() + 101,
                                    -1, nullptr);
    set_field_180(0);
    boss_panels[0].field_4c = 0;
    boss_panels[1].field_4c = 0;
    boss_panels[2].field_4c = 0;
    clear_handle_104();
}

} // namespace th20
