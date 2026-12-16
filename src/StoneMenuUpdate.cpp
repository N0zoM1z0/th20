#include "EclProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "ItemResourceOwners.hpp"

#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "InputState.hpp"
#include "CardFinish.hpp"
#include "ParticleEffectInfoLookup.hpp"
#include "PauseAnimationEvents.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "ProgressRanges.hpp"
#include "ProgressSaveManager.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"
#include "WeaponStoneInfo.hpp"

namespace th20 {

extern InputButtonState* process_input_views[4];
extern const std::uint32_t stone_configuration_colors[9];
std::uint32_t __fastcall animation_draw_color(SprtInf* animation);
void __fastcall interrupt_handle_label2(const SprtID& handle);

namespace {
const std::uint32_t gauge_colors[9] = {
    0xffff8080, 0xffff4040, 0xffc0c0ff, 0xff8080ff, 0xffd0d040,
    0xffd0d000, 0xff80ff80, 0xff40ff40, 0xffa0a0a0
};
}

// An unavailable input view reports no matching button bits.
#define STONE_INPUT_BITS(query, player_index, mask) \
    (!((((player_index) & 1) == 1) || !process_input_views[player_index]) \
        ? process_input_views[player_index]->query(mask) : 0)

} // namespace th20

using namespace th20;

std::int32_t StoneMenuInf::update() {
    { age++; }
    // The category initializer and its age gate share the state-3 input path.
    switch (state) {
    case stone_menu_state::returning_to_categories:
        if (age.less_than(20)) {
            return chain_action::continue_chain;
        }
        {
            state = stone_menu_state::choosing_category;
            age = 0;
            category_highlight.interrupt(category.current_value() + 7);
            cancel_animation_handle(category_banner);
            cancel_animation_handle(description_anchor);
        }
        if (category.current_value() > 0) {
            category_banner = file->spawn("stone", category.current_value() + 15, -1, nullptr);
            description_anchor = file->spawn("stone", category.current_value() + 19, -1, nullptr);
        }
        goto category_input;
    case stone_menu_state::entering_categories:
        if (age.less_than(20)) {
            return chain_action::continue_chain;
        }
        {
            state = stone_menu_state::choosing_category;
            age = 0;
        }
        [[fallthrough]];
    case stone_menu_state::choosing_category:
    category_input:
        { category.snapshot(); }
        if (STONE_INPUT_BITS(pressed_bits, 0, input_button::up)) {
            category = category.selected(4) ? 0 : 1;
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, input_button::down)) {
            category = category.selected(1) ? 0 : 4;
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, input_button::left)) {
            category = category.selected(3) ? 0 : 2;
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, input_button::right)) {
            category = category.selected(2) ? 0 : 3;
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, input_button::cancel)) {
            if (category.selected(0)) {
                { close(); }
                break;
            } else {
                category = 0;
            }
        }
        if (category.changed()) {
            process_sound.request_effect(sound_effect::menu_cursor_move, 0);
            category_highlight.interrupt(category.current_value() + 7);
            cancel_animation_handle(category_banner);
            cancel_animation_handle(description_anchor);
            cancel_animation_handle(description_panel);
            if (category.current_value() > 0) {
                category_banner = file->spawn("stone", category.current_value() + 15, -1, nullptr);
                description_anchor = file->spawn("stone", category.current_value() + 19, -1, nullptr);
                description_panel = file->spawn("stone", 30, -1, nullptr);
            }
            age = 0;
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, input_button::confirm)) {
            if (category.current_value() == 0) {
                process_sound.request_effect(sound_effect::menu_confirm, 0);
                state = stone_menu_state::confirmed;
                age = 0;
                category_highlight.interrupt(27);
            } else {
                process_sound.request_effect(sound_effect::menu_confirm, 0);
                EffectParameters parameters;
                category_selector.update_descendants_event(category.current_value() + 6);
                selection_position = category_selector.render_position();
                parameters.position = category_selector.script_position();
                parameters.size = FVector(1.0f, 1.0f, 0.0f);
                parameters.angle = 0.0f;
                parameters.angle_step = 0.0f;
                parameters.color = 0x80202020u;
                parameters.length = 192.0f;
                Vector2 scale;
                if (category.selected(1)) {
                    scale = {500.0f, 400.0f};
                } else {
                    scale = {500.0f, 480.0f};
                }
                selection_backdrop = particle_effect_info_for_session(0)->spawn_effect(13, parameters, nullptr);
                {
                    selection_backdrop.resolve()->interpolate_scale_range(20, 1, {1.0f, 1.0f}, scale);
                }
                selection_backdrop.resolve()->interpolate_position(20, 1, category_selector.script_position(), category_selector.render_position());
                FVector position = category_selector.render_position();
                if (category.selected(1)) {
                    position.y += 20.0f;
                }
                selection_cursor = file->spawn("stone", 26, position, 0.0f, -1, nullptr);
                selection.set_count(category.selected(1) ? 8 : 9);
                selection.set_wrapping(1);
                saved_selection = progress_save_manager->configuration_choice_forward(
                    category.minus(1), player_record(0)->character_value());
                selection = saved_selection;
                selection_cursor.interrupt(selection.current_value() + 7);
                state = stone_menu_state::choosing_stone;
                age = 0;
                cancel_animation_handle(description_panel);
            }
        }
        break;
    case stone_menu_state::choosing_stone:
        selection.snapshot();
        if (STONE_INPUT_BITS(repeated_or_pressed, 0, input_button::up)) {
            selection.prev();
        }
        if (STONE_INPUT_BITS(repeated_or_pressed, 0, input_button::down)) {
            selection.next();
        }
        if (selection.changed()) {
            process_sound.request_effect(sound_effect::menu_cursor_move, 0);
            selection_cursor.interrupt(selection.current_value() + 7);
            if (session.mode() == difficulty::extra && category.selected(1) &&
                !progress_save_manager->configuration_available(
                    player_record(0)->character_value(), selection.current_value())) {
                // Leave the preview unchanged for a locked choice.
            } else {
                progress_save_manager->set_configuration_choice(category.current_value() - 1,
                    player_record(0)->character_value(), selection.current_value());
                player_record(0)->set_starting_configuration(category.current_value() - 1, selection.current_value());
                weapon_stone_info(0)->configure_from_record(player_record(0)->character_value());
                category_highlight.interrupt_plus_7(category.current_value() + 5);
                category_highlight.resolve()->interpolate_color(20, 0, animation_draw_color(category_highlight.resolve()),
                    stone_configuration_colors[player_record(0)->main_stone_value()]);
            }
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, input_button::confirm)) {
            int available = progress_save_manager->continue_statistic(selection.current_value()) -
                            progress_save_manager->used_stone_count(selection.current_value());
            if (session.mode() == difficulty::extra && category.selected(1) &&
                !progress_save_manager->configuration_available(
                    player_record(0)->character_value(), selection.current_value())) {
                process_sound.request_effect(sound_effect::menu_invalid, 0);
            } else if (available > 0 || category.current_value() == 1) {
                process_sound.request_effect(sound_effect::menu_confirm, 0);
                goto finish_selection;
            } else {
                process_sound.request_effect(sound_effect::menu_invalid, 0);
            }
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, input_button::cancel)) {
            {
                process_sound.request_effect(sound_effect::menu_cancel, 0);
                selection = saved_selection;
                progress_save_manager->set_configuration_choice(category.current_value() - 1,
                    player_record(0)->character_value(), saved_selection);
                player_record(0)->set_main_stone_choice(progress_save_manager->configuration_choice(0, player_record(0)->character_value()));
                player_record(0)->set_unfocused_stone_choice(progress_save_manager->configuration_choice(1, player_record(0)->character_value()));
                player_record(0)->set_focused_stone_choice(progress_save_manager->configuration_choice(2, player_record(0)->character_value()));
                player_record(0)->set_passive_stone_choice(progress_save_manager->configuration_choice(3, player_record(0)->character_value()));
                weapon_stone_info(0)->configure_from_record(player_record(0)->character_value());
                interrupt_handle_label2(category_highlight);
            }
        finish_selection:
            // Confirmation and rollback both rebuild the component usage counts.
            for (auto stone : ProgressProfiles::all) {
                progress_save_manager->set_used_stones(stone, 0);
            }
            progress_save_manager->register_used_stone(progress_save_manager->configuration_choice(1, player_record(0)->character_value()));
            progress_save_manager->register_used_stone(progress_save_manager->configuration_choice(2, player_record(0)->character_value()));
            progress_save_manager->register_used_stone(progress_save_manager->configuration_choice(3, player_record(0)->character_value()));
            cancel_animation_handle(selection_backdrop);
            state = stone_menu_state::entering_categories;
            age = 0;
            cancel_animation_handle(selection_cursor);
            category_highlight.interrupt(category.current_value() + 7);
            if (category.current_value() > 0) {
                description_panel = file->spawn("stone", 30, -1, nullptr);
            }
        }
        break;
    case stone_menu_state::confirmed:
        if (age.at_least(8)) {
            visible = 3;
        }
        if (age.at_least(40)) {
            close();
        }
        break;
    case stone_menu_state::opening_gauge: {
        if (age.less_than(20)) {
            return chain_action::continue_chain;
        }
        {
            visible = 2;
            EffectParameters parameters;
            parameters.position = FVector(528.0f, 350.0f, 0.0f);
            parameters.angle = 0.0f;
            parameters.angle_step = 0.0f;
            parameters.color = 0xffff0000u;
            parameters.length = 96.0f;
            category_highlight = particle_effect_info_for_session(0)->spawn_effect_variant(12, &parameters, nullptr);
            category_highlight.interrupt_plus_7(10);
        }
        {
            category.set_count(5);
            category = 0;
            category_highlight.interrupt(category.current_value() + 7);
            category_highlight.set_packed_color(stone_configuration_colors[player_record(0)->main_stone_value()]);
            category_highlight.resolve()->interpolate_color(20, 0, animation_draw_color(category_highlight.resolve()),
                stone_configuration_colors[progress_save_manager->configuration_choice_forward(0, player_record(0)->character_value())]);
            category_selector = file->spawn("stone", 27, -1, nullptr);
            stone_gauge = file->spawn("stone", 31, -1, nullptr);
            SprtInf* filled = stone_gauge.find_child(33, 0);
            SprtInf* empty = stone_gauge.find_child(35, 0);
            float ratio = static_cast<float>(player_record(0)->clamped_weapon_phase_length()) / 200.0f;
            filled->crop_sprite(480.0f - 480.0f * ratio, 0.0f, 480.0f * ratio, 16.0f);
            empty->crop_sprite(480.0f - 480.0f * ratio, 0.0f, 480.0f * ratio, 16.0f);
            filled->set_packed_color(gauge_colors[player_record(0)->main_stone_value()]);
            filled = stone_gauge.find_child(34, 0);
            empty = stone_gauge.find_child(36, 0);
            ratio = static_cast<float>(player_record(0)->clamped_stone_gauge_threshold()) / player_record(0)->stone_gauge_limit();
            filled->crop_sprite(480.0f - 480.0f * ratio, 0.0f, 480.0f * ratio, 16.0f);
            empty->crop_sprite(480.0f - 480.0f * ratio, 0.0f, 480.0f * ratio, 16.0f);
            filled->set_packed_color(gauge_colors[player_record(0)->main_stone_value()]);
            filled = stone_gauge.find_child(32, 0);
            filled->set_packed_color(gauge_colors[player_record(0)->main_stone_value()]);
        }
        state = stone_menu_state::showing_gauge;
        age = 0;
        [[fallthrough]];
    }
    case stone_menu_state::showing_gauge: {
        const std::uint32_t spark_colors[4] = {0xf0ff1010, 0xf04040ff, 0xf0d0d000, 0xf020ff20};
        SprtInf* gauge = stone_gauge.find_child(33, 0);
        float fraction = static_cast<float>(player_record(0)->clamped_weapon_gauge()) / player_record(0)->clamped_weapon_gauge_max();
        gauge->set_beam_fraction(fraction);
        gauge->set_scale_x(fraction);
        if (weapon_stone_info(0)->phase_one() && (age % 4) == 0) {
            EffectParameters spark;
            fraction = static_cast<float>(player_record(0)->clamped_weapon_phase_length()) / 200.0f * fraction;
            spark.position.x = fraction * 480.0f + 80.0f;
            spark.position.y = 920.0f;
            spark.displacement.x = -fraction * 480.0f;
            spark.displacement.y = 0.0f;
            spark.color = spark_colors[player_record(0)->main_stone_value() / 2];
            particle_effect_info_for_session(0)->spawn_effect(14, spark, nullptr);
        }
        {
            gauge = stone_gauge.find_child(34, 0);
            fraction = static_cast<float>(player_record(0)->clamped_stone_gauge()) / player_record(0)->clamped_stone_gauge_threshold();
            gauge->set_beam_fraction(fraction);
            gauge->set_scale_x(fraction);
            gauge->set_rgb(gauge_colors[stone_enemy_controller()->dominant_stone_class() * 2]);
        }
        SprtInf* filled = stone_gauge.find_child(34, 0);
        SprtInf* empty = stone_gauge.find_child(36, 0);
        const float ratio = static_cast<float>(player_record(0)->clamped_stone_gauge_threshold()) / player_record(0)->stone_gauge_limit();
        filled->crop_sprite(480.0f - 480.0f * ratio, 0.0f, 480.0f * ratio, 16.0f);
        empty->crop_sprite(480.0f - 480.0f * ratio, 0.0f, 480.0f * ratio, 16.0f);
        if (stone_enemy_controller()->stone_active_value() && (age % 4) == 0) {
            EffectParameters spark;
            spark.position.x = 80.0f;
            spark.position.y = 912.0f - fraction * 480.0f * player_record(0)->clamped_stone_gauge_threshold() / player_record(0)->stone_gauge_limit();
            spark.displacement.x = 0.0f;
            spark.displacement.y = fraction * 480.0f * player_record(0)->clamped_stone_gauge_threshold() / player_record(0)->stone_gauge_limit();
            spark.color = spark_colors[stone_enemy_controller()->dominant_stone_class()];
            particle_effect_info_for_session(0)->spawn_effect(14, spark, nullptr);
        }
        if (gauge_faded == 0) {
            if (player(0)->position_ref().x < -168.0f && player(0)->position_ref().y > 320.0f) {
                gauge_faded = 1;
                pause_child_event5(static_cast<SprtID&&>(stone_gauge));
            }
        } else if (!(player(0)->position_ref().x < -160.0f && player(0)->position_ref().y > 304.0f)) {
            gauge_faded = 0;
            stone_gauge.interrupt_event4();
        }
        break;
    }
    }
    return chain_action::continue_chain;
}

#undef STONE_INPUT_BITS

std::int32_t __cdecl th20::stone_menu_update_callback(void* owner) {
    return static_cast<StoneMenuInf*>(owner)->update();
}
