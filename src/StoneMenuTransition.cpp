#include "EclProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "ItemResourceOwners.hpp"
#include "ProgressSaveManager.hpp"
#include "ProgressRanges.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "ParticleEffectInfoLookup.hpp"
#include "Animation.hpp"

namespace th20 {
std::uint32_t __fastcall animation_draw_color(SprtInf* animation);
void __fastcall cancel_animation_handle(const SprtID& handle);

} // namespace th20

using namespace th20;

char* StoneMenuInf::stone_name(std::int32_t stone) { return names[stone * 4]; }

void StoneMenuInf::close() {
    cancel_animation_handle(category_highlight);
    cancel_animation_handle(category_banner);
    cancel_animation_handle(description_anchor);
    selection_backdrop.retire();
    selection_cursor.retire();
    stone_gauge.retire();
    character_preview.retire();
    visible = 0;
    state = stone_menu_state::closed;
}
namespace th20 {
extern const std::uint32_t stone_configuration_colors[9] = {
    0xffff0000, 0xffff0000, 0xff0000ff, 0xff0000ff, 0xffffff00,
    0xffffff00, 0xff00c000, 0xff00c000, 0xff808080
};

} // namespace th20

void StoneMenuInf::transition(std::int32_t mode) {
    switch (mode) {
    case stone_menu_transition::open_loadout: {
        visible = 1;
        if (session.mode() == difficulty::extra) {
            while (!progress_save_manager->configuration_available(
                    player_record(0)->character_value(),
                    progress_save_manager->configuration_choice(0, player_record(0)->character_value()))) {
                progress_save_manager->set_configuration_choice(0,
                    player_record(0)->character_value(),
                    (progress_save_manager->configuration_choice_forward(0, player_record(0)->character_value()) + 1) % 8);
            }
        }
        for (auto component : ProgressComponents::all)
            player_record(0)->set_starting_configuration(component,
                progress_save_manager->configuration_choice(component, player_record(0)->character_value()));
        {
            for (auto choice : ProgressProfiles::all)
                progress_save_manager->set_used_stones(choice, 0);
            progress_save_manager->register_used_stone(
                progress_save_manager->configuration_choice(1, player_record(0)->character_value()));
            progress_save_manager->register_used_stone(
                progress_save_manager->configuration_choice(2, player_record(0)->character_value()));
            progress_save_manager->register_used_stone(
                progress_save_manager->configuration_choice(3, player_record(0)->character_value()));
        }
        EffectParameters parameters;
        parameters.position = FVector(4.5e+02f, 2.4e+02f, 0);
        parameters.angle = 0;
        parameters.angle_step = 0;
        parameters.color = 0xffff0000;
        parameters.length = 192.0f;
        category_highlight = particle_effect_info_for_session(0)->spawn_effect(12, parameters, nullptr);
        age = 0;
        category.set_count(5);
        category_highlight.interrupt(7);
        category = 0;
        category_highlight.set_packed_color(stone_configuration_colors[
            progress_save_manager->configuration_choice_forward(0, player_record(0)->character_value())]);
        category_highlight.resolve()->interpolate_color(20, 0,
            animation_draw_color(category_highlight.resolve()),
            stone_configuration_colors[player_record(0)->starting_configuration(0)]);
        category_selector = file->spawn("stone", 27, -1, nullptr);
        state = stone_menu_state::entering_categories;
        break;
    }
    case stone_menu_transition::show_gauge:
        age = 0;
        state = stone_menu_state::opening_gauge;
        break;
    case stone_menu_transition::show_character_preview:
        age = 0;
        state = stone_menu_state::character_preview;
        character_preview = animation_file()->spawn_secondary("stone", 1,
            FVector(1e+03f, 8e+02f, 0), nullptr);
        character_preview.update_descendants_event4();
        break;
    }
}
