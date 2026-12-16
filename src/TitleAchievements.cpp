#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "TitleInf.hpp"
#include "EffectParameters.hpp"
#include "EndingMessage.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup.hpp"
#include "ProgressSaveManager.hpp"
#include "SoundInf.hpp"
#include "TextLine.hpp"
#include "TrophyText.hpp"
#include <cstring>

namespace th20 {
extern InputButtonState* process_input_views[4];
extern std::int32_t ending_override_index;
extern std::int32_t achievement_stage_mode, title_return_menu;
extern std::int32_t title_saved_character, title_saved_shot;

std::int32_t achievement_last_selection;
std::uint8_t achievement_pressed_keys[256];
std::uint8_t achievement_previous_keys[256];
std::uint8_t achievement_current_keys[256];
std::uint32_t achievement_key_progress;
std::int32_t achievement_key_timeout;
const int achievement_unlock_keys[8] = {0x1f, 0x16, 0x19, 0x12, 0x13, 0x20, 0x13, 0x15};

#define ACHIEVEMENT_INPUT(query, mask) \
    (!(((0 & 1) == 1) || !process_input_views[0]) ? process_input_views[0]->query(mask) : 0)

} // namespace th20

using namespace th20;

std::int32_t TitleInf::update_achievements() {
    switch (substate) {
    case achievements_state::opening:
        if (submenu_animation == 0) {
            submenu_animation = current_ascii->current_animation_file()->spawn(nullptr, 19, -1, nullptr);
        }
        set_substate(achievements_state::selecting);
        menu_cursor.set_count(41);
        menu_cursor.set_wrapping(1);
        menu_cursor = achievement_last_selection;
        spawn_handle(0x2f);
        if (trophy_text::title(menu_cursor.current_value())) {
            trophy_display_frames = 0;
            selected_trophy = menu_cursor.current_value();
        }
        break;
    case achievements_state::selecting:
        menu_cursor.snapshot();
        if (ACHIEVEMENT_INPUT(repeated_or_pressed, input_button::up)) menu_cursor -= 10;
        if (ACHIEVEMENT_INPUT(repeated_or_pressed, input_button::down)) menu_cursor += 10;
        if (ACHIEVEMENT_INPUT(repeated_or_pressed, input_button::left)) {
            if (menu_cursor.current_value() % 10 == 0) menu_cursor += 9;
            else menu_cursor.prev();
        }
        if (ACHIEVEMENT_INPUT(repeated_or_pressed, input_button::right)) {
            if (menu_cursor.current_value() % 10 == 9) menu_cursor -= 9;
            else menu_cursor.next();
        }
        if (menu_cursor.changed()) {
            process_sound.request_effect(sound_effect::menu_cursor_move, 0);
            if (trophy_text::title(menu_cursor.current_value())) {
                trophy_display_frames = 0;
                selected_trophy = menu_cursor.current_value();
            }
        }
        if (ACHIEVEMENT_INPUT(pressed_bits, input_button::confirm)) {
            if (menu_cursor.at_most(17)) {
                if (progress_save_manager->trophy_unlocked(menu_cursor.current_value())) {
                    ending_override_index = menu_cursor.current_value();
                    process_sound.request_effect(sound_effect::menu_confirm, 0);
                    process_graphics.fade_music(0.5f);
                    create_ending();
                    return 1;
                }
            } else if (menu_cursor.at_most(33)) {
                if (progress_save_manager->trophy_unlocked(menu_cursor.current_value())) {
                    process_sound.request_effect(sound_effect::menu_confirm, 0);
                    process_graphics.fade_music(0.5f);
                    set_substate(achievements_state::starting_challenge);
                    break;
                }
            }
        }
        if (ACHIEVEMENT_INPUT(pressed_bits, input_button::cancel)) {
            set_substate(achievements_state::leaving);
            process_sound.request_effect(sound_effect::menu_cancel, 0);
            interrupt_and_clear_handle(0x2f);
        }
        if (menu_cursor.current_value() == 13) {
            if (ACHIEVEMENT_INPUT(pressed_bits, input_button::any_menu_button)) {
                achievement_key_progress = 0;
                achievement_key_timeout = 0;
            }
            std::memcpy(achievement_previous_keys, achievement_current_keys, sizeof(achievement_current_keys));
            auto keyboard_kind = title_sample_keyboard(achievement_current_keys);
            if (keyboard_kind == keyboard_sample::virtual_keys) {
                std::memset(achievement_pressed_keys, 0, sizeof(achievement_pressed_keys));
                achievement_pressed_keys[0x1e] = achievement_current_keys['A'];
                achievement_pressed_keys[0x30] = achievement_current_keys['B'];
                achievement_pressed_keys[0x2e] = achievement_current_keys['C'];
                achievement_pressed_keys[0x20] = achievement_current_keys['D'];
                achievement_pressed_keys[0x12] = achievement_current_keys['E'];
                achievement_pressed_keys[0x21] = achievement_current_keys['F'];
                achievement_pressed_keys[0x22] = achievement_current_keys['G'];
                achievement_pressed_keys[0x23] = achievement_current_keys['H'];
                achievement_pressed_keys[0x17] = achievement_current_keys['I'];
                achievement_pressed_keys[0x24] = achievement_current_keys['J'];
                achievement_pressed_keys[0x25] = achievement_current_keys['K'];
                achievement_pressed_keys[0x26] = achievement_current_keys['L'];
                achievement_pressed_keys[0x32] = achievement_current_keys['M'];
                achievement_pressed_keys[0x31] = achievement_current_keys['N'];
                achievement_pressed_keys[0x18] = achievement_current_keys['O'];
                achievement_pressed_keys[0x19] = achievement_current_keys['P'];
                achievement_pressed_keys[0x10] = achievement_current_keys['Q'];
                achievement_pressed_keys[0x13] = achievement_current_keys['R'];
                achievement_pressed_keys[0x1f] = achievement_current_keys['S'];
                achievement_pressed_keys[0x14] = achievement_current_keys['T'];
                achievement_pressed_keys[0x16] = achievement_current_keys['U'];
                achievement_pressed_keys[0x2f] = achievement_current_keys['V'];
                achievement_pressed_keys[0x11] = achievement_current_keys['W'];
                achievement_pressed_keys[0x2d] = achievement_current_keys['X'];
                achievement_pressed_keys[0x15] = achievement_current_keys['Y'];
                achievement_pressed_keys[0x2c] = achievement_current_keys['Z'];
                std::memcpy(achievement_current_keys, achievement_pressed_keys, sizeof(achievement_current_keys));
                keyboard_kind = keyboard_sample::scan_codes;
            }
            if (keyboard_kind == keyboard_sample::scan_codes) {
                for (std::int32_t i = 0; i < 256; ++i) {
                    achievement_pressed_keys[i] = (achievement_current_keys[i] ^ achievement_previous_keys[i]) & achievement_current_keys[i];
                }
                if (achievement_key_progress >= 8u) {
                    progress_save_manager->unlock_all();
                    process_sound.request_effect(sound_effect::extend, 0);
                    achievement_key_progress = 0;
                } else if (achievement_pressed_keys[achievement_unlock_keys[achievement_key_progress]] & 0x80) {
                    ++achievement_key_progress;
                    achievement_key_timeout = 0;
                } else {
                    std::uint8_t edges = 0;
                    for (std::int32_t i = 0; i < 57; ++i) edges |= achievement_pressed_keys[i];
                    if (edges & 0x80) achievement_key_progress = 0;
                }
            }
            if (++achievement_key_timeout > 300) {
                achievement_key_progress = 0;
                achievement_key_timeout = 0;
            }
        }
        break;
    case achievements_state::starting_challenge:
        if (!particle_effect_info_for_session(0)->ready_value()) {
            mode_timer--;
            return 1;
        }
        if (mode_timer.equals(10)) {
            current_ascii->create_transition_animation(480.0f, 392.0f);
            process_graphics.title_transition_effect = particle_effect_info_for_session(0)->spawn_effect_variant(0, nullptr, nullptr);
            process_graphics.title_transition_effect.interrupt_plus_7(0);
        }
        if (mode_timer.at_least(40)) {
            title_return_menu = 6;
            title_saved_character = session.primary_profile_kind();
            title_saved_shot = session.primary_character_index();
            session.set_primary_character(menu_cursor.minus(18) / 8);
            session.set_primary_main_stone(menu_cursor.minus(18) % 8);
            progress_save_manager->set_configuration_choice(0, player_record(0)->character_value(), session.primary_character_index());
            session.set_practice_spell(-1);
            achievement_stage_mode = achievement_challenge::extra_stage;
            session.set_stage(stage_number::extra);
            set_mode(title_mode::leaving_title);
            achievement_last_selection = menu_cursor.current_value();
            process_graphics.set_next_scene(scene::game);
        }
        break;
    case achievements_state::leaving:
        if (mode_timer.at_least(20)) {
            achievement_last_selection = menu_cursor.current_value();
            set_mode(title_mode::records_menu);
            menu_cursor.restore();
        }
    }
    ++trophy_display_frames;
    return 1;
}

namespace th20 {
#undef ACHIEVEMENT_INPUT
} // namespace th20
