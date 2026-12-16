#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "PauseInf.hpp"
#include "Animation.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "ProgressSaveManager.hpp"
#include "ReplayRecords.hpp"
#include "TextLine.hpp"

#include <cstring>
#include <ctime>

namespace th20 {
extern const char* name_entry_characters;
extern const char* player_names[];
extern const char* stage_names[];
extern const char* stage_short_names[];
extern const char* replay_result_difficulty_names[];
std::uint32_t __fastcall animation_draw_color(SprtInf* animation);

} // namespace th20

using namespace th20;

std::int32_t PauseInf::draw() {
    current_ascii->set_shadow(1);
    if (secondary_animation.is_valid()) {
        auto* child = secondary_animation.find_child(0x5c, 0);
        if (child) {
            const std::uint32_t color = animation_draw_color(child) | 0xff000000u;
            process_graphics.front_surface_sprite->set_packed_color(color);
        }
    }
    switch (mode) {
    case pause_mode::paused:
    case pause_mode::clear_result:
        if (pause_flags.mode == pause_replay_view::slot_list) draw_replay_list();
        else if (pause_flags.mode == pause_replay_view::name_entry) draw_replay_name();
        break;
    case pause_mode::game_over:
        if (substate == pause_menu_state::score_name_entry) draw_score_ranking();
        if (pause_flags.mode == pause_replay_view::slot_list) draw_replay_list();
        else if (pause_flags.mode == pause_replay_view::name_entry) draw_replay_name();
        else if (substate != pause_menu_state::manual && substate != pause_menu_state::options && !session.is_spell_practice()) {
            FVector position(184.0f, 448.0f, 0.0f);
            current_ascii->render_format(position, "Credit %d", session.credits_value());
        }
        if (session.clamped_stage() >= 4 && session.clamped_stage() <= 6 &&
            !session.is_practice() && substate == pause_menu_state::selecting && !current_game_controller->replay_mode_value() &&
            progress_save_manager->continue_statistic(player_record(0)->main_stone_value()) < 9) {
            FVector position(64.0f, 400.0f, 0.0f);
            current_ascii->reset_style();
            current_ascii->set_color(0xffffff80u);
            current_ascii->set_shadow(1);
            current_ascii->JPrintf(position, "終了時、追加の異変石を取得可能です");
            current_ascii->reset_style();
        }
        break;
    }
    current_ascii->set_shadow(0);
    return chain_action::continue_chain;
}

void PauseInf::draw_name_entry(FVector position) {
    const std::int32_t character_count = std::strlen(name_entry_characters);
    current_ascii->render_format(position, "%s", replay_name);
    position.x += name_length * 9;
    if (name_length == 8) position.x -= 9.0f;
    current_ascii->set_color(0xffffff00u);
    current_ascii->render_format(position, "_");
    current_ascii->set_color(0xffffffffu);
    position.x = 48.0f;

    FVector key_position(108.0f, 320.0f, 0.0f);
    for (std::int32_t key = 0; key < character_count; ++key) {
        if (name_cursor.selected(key)) current_ascii->set_color(0xffffff00u);
        else current_ascii->set_color(0xff808080u);
        if (key < character_count - 3) {
            current_ascii->render_character(key_position, name_entry_characters[key]);
        } else {
            current_ascii->render_character(key_position,
                key == character_count - 3 ? std::uint8_t(0x81) :
                key == character_count - 2 ? std::uint8_t(0x7f) : std::uint8_t(0x80));
        }
        if (key % 13 == 12) {
            key_position.x = 108.0f;
            key_position.y += 16.0f;
        } else {
            key_position.x += 18.0f;
        }
    }
    current_ascii->set_color(0xffffffffu);
}

void PauseInf::draw_replay_list() {
    FVector position(48.0f, 64.0f, 0.0f);
    for (std::int32_t slot = 0; slot < 25; ++slot) {
        if (menu_cursor.selected(slot)) current_ascii->set_color(0xffffff00u);
        else current_ascii->set_color(0xff808080u);
        if (replay_tasks[slot]) {
            draw_replay_line(slot, position, replay_tasks[slot]->info());
        } else {
            current_ascii->render_format(position, "No.%.2d -------- --/--/-- ------ -- St-", slot + 1);
        }
        position.y += 15.0f;
    }
    current_ascii->set_font(0);
    current_ascii->set_color(0xffffffffu);
}

void PauseInf::draw_replay_line(std::int32_t slot, const FVector& position, ReplayInfo* info) {
    std::tm parts{};
    localtime_s(&parts, &info->timestamp);
    if (!info->flags.spell_practice) {
        current_ascii->render_format(position, "No.%.2d %s %.2d/%.2d/%.2d %s %s %s",
            slot + 1, info->name, parts.tm_year % 100, parts.tm_mon + 1, parts.tm_mday,
            player_names[info->character], replay_result_difficulty_names[info->difficulty],
            stage_short_names[info->stage]);
    } else {
        current_ascii->render_format(position, "No.%.2d %s %.2d/%.2d/%.2d %s Sp %3d",
            slot + 1, info->name, parts.tm_year % 100, parts.tm_mon + 1, parts.tm_mday,
            player_names[info->character], info->spell + 1);
    }
}

void PauseInf::draw_replay_name() {
    FVector position(48.0f, 64.0f, 0.0f);
    const std::int32_t slot = menu_cursor.current_value();
    if (substate_timer.less_than(10)) {
        position.y = (224.0f - (slot * 15.0f + 64.0f)) * static_cast<std::int32_t>(substate_timer)
            / 10.0f + (slot * 15.0f + 64.0f);
    } else {
        position.y = 224.0f;
    }
    position.x += 54.0f;
    draw_name_entry(position);
    position.x = 48.0f;
    strcpy_s(current_replay_record->info()->name, 9, "        ");
    draw_replay_line(slot, position, current_replay_record->info());
}

void PauseInf::draw_score_ranking() {
    FVector position(48.0f, 64.0f, 0.0f);
    std::int32_t rank = menu_cursor.current_value();
    position.y = 64.0f;
    current_ascii->render_format(position, "            Score Ranking!!");
    position.y = rank * 18.0f + 96.0f;
    position.x += 27.0f;
    if (skip_name_entry == 0) draw_name_entry(position);
    else rank = -1;
    position.x = 48.0f;
    position.y = 96.0f;
    std::tm parts{};
    for (std::int32_t i = 0; i < 10; ++i) {
        if (i == rank) current_ascii->set_color(0xffffff00u);
        else current_ascii->set_color(0xff808080u);
        auto* score = &progress_save_manager->primary_profile()->scores[session.mode()][i];
        if (score->timestamp != 0) {
            localtime_s(&parts, &score->timestamp);
            current_ascii->render_format(position, "%2d %s %9llu%d %.2d/%.2d/%.2d %s", i + 1,
                score->name, score->score, score->continues, parts.tm_year % 100,
                parts.tm_mon + 1, parts.tm_mday, stage_names[score->stage]);
        } else {
            current_ascii->render_format(position, "%2d %s %9llu%d --/--/-- Stage -",
                i + 1, score->name, score->score, score->continues);
        }
        position.y += 18.0f;
    }
    current_ascii->set_color(0xffffffffu);
}

namespace th20 {

std::int32_t __cdecl pause_draw_callback(void* owner) {
    return static_cast<PauseInf*>(owner)->draw();
}
} // namespace th20
