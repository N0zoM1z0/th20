#include "AnimationProtocol.hpp"
#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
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
void __fastcall cancel_animation_handle(const SprtID& handle);
void __fastcall interrupt_handle_label3(const SprtID& handle);

SprtID SprtGroupInf::spawn_secondary(const char* expected_stem,
        std::int32_t script, std::int32_t layer, SprtInf** output) {
    return spawn(expected_stem, script, nullptr, 0.0f, layer, 4, output);
}

std::int32_t PlayerRecord::profile_kind() {
    return character_value();
}
std::int32_t Session::primary_profile_kind_forward() {
    return contexts[0].player_record()->profile_kind();
}

void FrontInf::clear_dialogue_marker() {
    if (dialogue_marker_handle != 0) {
        cancel_animation_handle(dialogue_marker_handle);
        dialogue_marker_handle = 0;
    }
}

void FrontInf::enable() {
    TaskInf::enable();
    if (secondary_draw_node) secondary_draw_node->enable();
    if (base_panel == 0)
        base_panel = front_file->spawn_secondary("front", 0, nullptr);
    if (life_icons[0] == nullptr) {
        for (std::int32_t i = 0; i < 7; ++i)
            life_icon_handles[i] = front_file->spawn_secondary("front", i + 32, -1,
                                                   &life_icons[i]);
        for (std::int32_t i = 0; i < 7; ++i)
            bomb_icon_handles[i] = front_file->spawn_secondary("front", i + 40, -1,
                                                   &bomb_icons[i]);
        for (std::int32_t i = 0; i < 2; ++i) {
            timer_digit_handles[i] = current_ascii->current_animation_file()->spawn(
                nullptr, i + 2, -1, &timer_digits[i]);
            (timer_digits[i])->disable_drawing_recursively();
            AnimationPlacementBits& placement = (timer_digits[i])->base.flags.placement_bits;
            placement.viewport_placement_mode = anm_viewport_placement::window;
        }
    }
    update_life_icons(player_record(0)->clamped_lives(),
                               player_record(0)->clamped_life_pieces(),
                               player_record(0)->clamped_max_lives());
    update_bomb_icons(player_record(0)->clamped_bombs(),
                               player_record(0)->clamped_bomb_pieces(),
                               player_record(0)->clamped_max_bombs());
    if (process_graphics.next_scene_value() != scene::never_requested_scene && session.demo_playing_value() == 0 &&
        !session.is_spell_practice())
        message_file->spawn(nullptr, 1, -1, nullptr);
    if (session.demo_playing_value() != 0)
        front_file->spawn("front", 110, -1, nullptr);
    if (enemy_marker_handle == 0)
        enemy_marker_handle = front_file->spawn("front", 100, -1, nullptr);
    if ((session.clamped_stage() == 1 && current_game_controller->replay_mode_value() == replay_mode::recording &&
         session.clamped_continue_count() == 0) || ((front_flags.bits >> front_flag::show_collection_hint_bit) & 1) != 0) {
        SprtID marker = front_file->spawn("front", 57, -1, nullptr);
        FVector position;
        position.x = 0.0f;
        position.y = player(0)->collection_line_y_value() * 2.0f - 80.0f;
        position.z = 0.0f;
        marker.set_position(position);
        front_flags.bits &= ~front_flag::show_collection_hint;
    }
    if (starting_new_game() != 0) {
        start_difficulty_banner = front_file->spawn("front", session.mode() + 69, -1, nullptr);
        interrupt_handle_label3(start_difficulty_banner);
        StoneMenuInfo* menu = stone_menu_info();
        menu->transition(1);
    }
    difficulty_label = front_file->spawn("front", session.mode() + 75, -1, nullptr);
    character_label = front_file->spawn("front", session.primary_profile_kind_forward() + 101,
                                    -1, nullptr);
    set_boss_icon_count(0);
    boss_panels[0].handles_spawned = 0;
    boss_panels[1].handles_spawned = 0;
    boss_panels[2].handles_spawned = 0;
    clear_dialogue_marker();
}

} // namespace th20
