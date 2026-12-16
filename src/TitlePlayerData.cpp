#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "TitleInf.hpp"
#include "ItemResourceOwners.hpp"
#include "InputState.hpp"
#include "ProgressSaveManager.hpp"
#include "SoundInf.hpp"
#include <cstring>

void StoneMenuInf::set_preview_character(std::int32_t character) {
    character_preview.interrupt_from_label7(character);
}

namespace th20 {
extern InputButtonState* process_input_views[4];
std::int32_t __cdecl title_sample_keyboard(std::uint8_t* state);
void __fastcall cancel_animation_handle(const SprtID& handle);

// The player-data key sequence has its own current, previous and pressed banks.
std::uint8_t player_data_pressed_keys[256];
std::uint8_t player_data_previous_keys[256];
std::uint8_t player_data_current_keys[256];
std::uint32_t player_data_key_progress;
std::int32_t player_data_key_timeout;
const int player_data_unlock_keys[12] = {0x2e, 0x26, 0x1e, 0x1f, 0x1f, 0x17, 0x2e, 0x26, 0x1e, 0x22, 0x12, 0x13};

std::int32_t Cursor::previous_value() const { return previous; }

std::int32_t count_spells_by_kind(std::int32_t kind) {
    std::int32_t count = 0;
    for (std::int32_t i = 0; i < 113; ++i) {
        if (progress_spell_defaults[i] == kind) ++count;
    }
    return count;
}

} // namespace th20

using namespace th20;

std::int32_t TitleInf::update_unused() { return 0; }

namespace th20 {

#define PLAYER_DATA_INPUT(query, mask) \
    (!(((0 & 1) == 1) || !process_input_views[0]) ? process_input_views[0]->query(mask) : 0)

} // namespace th20

using namespace th20;

std::int32_t TitleInf::update_player_data() {
    switch (substate) {
    case title_screen_state::opening:
        stone_menu_info()->transition(2);
        stone_menu_info()->set_preview_character(0);
        show_spells = menu_cursor.current_value();
        if (show_spells == 1) {
            page_cursor.set_count((count_spells_by_kind(difficulty_cursor.current_value()) + 9) / 10);
            page_cursor = 0;
            page_cursor.set_wrapping(1);
        }
        {
            menu_cursor.set_count(16);
            menu_cursor = 0;
            difficulty_cursor.set_count(5);
            difficulty_cursor = 1;
            difficulty_cursor.set_wrapping(1);
            set_substate(title_screen_state::fading_in);
            spawn_handle(0x48);
            spawn_handle(difficulty_cursor.current_value() + 0x40);
            spawn_handle(0x49);
            spawn_handle(0x4a);
            spawn_handle(0x4b);
            spawn_handle(0x4c);
            spawn_handle(0x45);
            spawn_handle(0x46);
            spawn_handle(0x47);
            spawn_handle(0x27);
        }
        [[fallthrough]];
    case title_screen_state::fading_in:
        if (mode_timer.greater_than(6)) set_substate(title_screen_state::active);
        break;
    case title_screen_state::active:
        {
            menu_cursor.snapshot();
            difficulty_cursor.snapshot();
            page_cursor.snapshot();
        }
        if (PLAYER_DATA_INPUT(repeated_or_pressed, input_button::up)) {
            difficulty_cursor.prev();
            send_event_2(0x4b);
        }
        if (PLAYER_DATA_INPUT(repeated_or_pressed, input_button::down)) {
            difficulty_cursor.next();
            send_event_2(0x4c);
        }
        if (difficulty_cursor.changed()) {
            {
                process_sound.request_effect(sound_effect::menu_cursor_move, 0);
                interrupt_and_clear_handle(difficulty_cursor.previous_value() + 0x40);
                spawn_handle(difficulty_cursor.current_value() + 0x40);
            }
            if (show_spells == 1) {
                page_cursor = 0;
                update_unused();
            }
            page_cursor.set_count((count_spells_by_kind(difficulty_cursor.current_value()) + 9) / 10);
        }
        if (PLAYER_DATA_INPUT(repeated_or_pressed, input_button::left)) {
            menu_cursor.prev();
            send_event_2(0x49);
        }
        if (PLAYER_DATA_INPUT(repeated_or_pressed, input_button::right)) {
            menu_cursor.next();
            send_event_2(0x4a);
        }
        if (menu_cursor.changed()) {
            {
                process_sound.request_effect(sound_effect::menu_cursor_move, 0);
                stone_menu_info()->set_preview_character(menu_cursor % 8);
                send_event(0x48, menu_cursor / 2 + 0x25);
                mode_timer = 0;
            }
            if (show_spells == 1) update_unused();
        }
        if (show_spells == 1 && PLAYER_DATA_INPUT(pressed_bits, input_button::confirm)) {
            page_cursor.next();
            update_unused();
            process_sound.request_effect(sound_effect::menu_confirm, 0);
        }
        if (difficulty_cursor.current_value() == 3 && menu_cursor.current_value() == 7) {
            if (PLAYER_DATA_INPUT(pressed_bits, input_button::any_menu_button)) {
                player_data_key_progress = 0;
                player_data_key_timeout = 0;
            }
            std::memcpy(player_data_previous_keys, player_data_current_keys, sizeof(player_data_current_keys));
            auto keyboard_kind = title_sample_keyboard(player_data_current_keys);
            if (keyboard_kind == keyboard_sample::virtual_keys) {
                std::memset(player_data_pressed_keys, 0, sizeof(player_data_pressed_keys));
                player_data_pressed_keys[0x1e] = player_data_current_keys['A'];
                player_data_pressed_keys[0x30] = player_data_current_keys['B'];
                player_data_pressed_keys[0x2e] = player_data_current_keys['C'];
                player_data_pressed_keys[0x20] = player_data_current_keys['D'];
                player_data_pressed_keys[0x12] = player_data_current_keys['E'];
                player_data_pressed_keys[0x21] = player_data_current_keys['F'];
                player_data_pressed_keys[0x22] = player_data_current_keys['G'];
                player_data_pressed_keys[0x23] = player_data_current_keys['H'];
                player_data_pressed_keys[0x17] = player_data_current_keys['I'];
                player_data_pressed_keys[0x24] = player_data_current_keys['J'];
                player_data_pressed_keys[0x25] = player_data_current_keys['K'];
                player_data_pressed_keys[0x26] = player_data_current_keys['L'];
                player_data_pressed_keys[0x32] = player_data_current_keys['M'];
                player_data_pressed_keys[0x31] = player_data_current_keys['N'];
                player_data_pressed_keys[0x18] = player_data_current_keys['O'];
                player_data_pressed_keys[0x19] = player_data_current_keys['P'];
                player_data_pressed_keys[0x10] = player_data_current_keys['Q'];
                player_data_pressed_keys[0x13] = player_data_current_keys['R'];
                player_data_pressed_keys[0x1f] = player_data_current_keys['S'];
                player_data_pressed_keys[0x14] = player_data_current_keys['T'];
                player_data_pressed_keys[0x16] = player_data_current_keys['U'];
                player_data_pressed_keys[0x2f] = player_data_current_keys['V'];
                player_data_pressed_keys[0x11] = player_data_current_keys['W'];
                player_data_pressed_keys[0x2d] = player_data_current_keys['X'];
                player_data_pressed_keys[0x15] = player_data_current_keys['Y'];
                player_data_pressed_keys[0x2c] = player_data_current_keys['Z'];
                std::memcpy(player_data_current_keys, player_data_pressed_keys, sizeof(player_data_current_keys));
                keyboard_kind = keyboard_sample::scan_codes;
            }
            if (keyboard_kind == keyboard_sample::scan_codes) {
                for (std::int32_t i = 0; i < 256; ++i) {
                    player_data_pressed_keys[i] = (player_data_current_keys[i] ^ player_data_previous_keys[i]) & player_data_current_keys[i];
                }
                if (player_data_key_progress >= 12u) {
                    progress_save_manager->unlock_all();
                    process_sound.request_effect(sound_effect::extend, 0);
                    player_data_key_progress = 0;
                } else if (player_data_pressed_keys[player_data_unlock_keys[player_data_key_progress]] & 0x80) {
                    ++player_data_key_progress;
                    player_data_key_timeout = 0;
                } else {
                    std::uint8_t edges = 0;
                    for (std::int32_t i = 0; i < 57; ++i) edges |= player_data_pressed_keys[i];
                    if (edges & 0x80) player_data_key_progress = 0;
                }
            }
            if (++player_data_key_timeout > 300) {
                player_data_key_progress = 0;
                player_data_key_timeout = 0;
            }
        }
        if (PLAYER_DATA_INPUT(pressed_bits, input_button::cancel)) {
            {
                set_substate(title_screen_state::leaving);
                process_sound.request_effect(sound_effect::menu_cancel, 0);
                interrupt_and_clear_handle(difficulty_cursor.current_value() + 0x40);
                interrupt_and_clear_handle(0x49);
                interrupt_and_clear_handle(0x4a);
                interrupt_and_clear_handle(0x4b);
                interrupt_and_clear_handle(0x4c);
                interrupt_and_clear_handle(0x45);
                interrupt_and_clear_handle(0x46);
                interrupt_and_clear_handle(0x47);
                interrupt_and_clear_handle(0x4d);
                interrupt_and_clear_handle(0x48);
            }
            for (std::int32_t i = 0; i < 10; ++i) {
                cancel_animation_handle(entry_handles[i]);
            }
            break;
        }
        break;
    case title_screen_state::leaving:
        if (mode_timer.at_least(6)) {
            stone_menu_info()->close();
            interrupt_and_clear_handle(0x27);
            set_mode(title_mode::records_menu);
            menu_cursor.restore();
        }
    }
    return 1;
}

namespace th20 {
#undef PLAYER_DATA_INPUT
} // namespace th20
