#include "ItemResourceOwners.hpp"

#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "InputState.hpp"
#include "NativeCardFinishViews.hpp"
#include "ParticleEffectInfoLookup26.hpp"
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
std::uint32_t __fastcall animation_draw_color_490(Animation* animation);
void __fastcall cancel_animation_handle_mode2(const AnimationHandle& handle);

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
    case 2:
        if (age.less_than(20)) {
            return 1;
        }
        {
            state = 3;
            age = 0;
            handle_c4.interrupt(category.current_value() + 7);
            cancel_animation_handle(handle_cc);
            cancel_animation_handle(handle_d0);
        }
        if (category.current_value() > 0) {
            handle_cc = file->spawn("stone", category.current_value() + 15, -1, nullptr);
            handle_d0 = file->spawn("stone", category.current_value() + 19, -1, nullptr);
        }
        goto category_input;
    case 1:
        if (age.less_than(20)) {
            return 1;
        }
        {
            state = 3;
            age = 0;
        }
        [[fallthrough]];
    case 3:
    category_input:
        { category.snapshot(); }
        if (STONE_INPUT_BITS(pressed_bits, 0, 0x10)) {
            category = category.selected(4) ? 0 : 1;
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, 0x20)) {
            category = category.selected(1) ? 0 : 4;
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, 0x40)) {
            category = category.selected(3) ? 0 : 2;
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, 0x80)) {
            category = category.selected(2) ? 0 : 3;
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, 0x106)) {
            if (category.selected(0)) {
                { close(); }
                break;
            } else {
                category = 0;
            }
        }
        if (category.changed()) {
            process_sound.request_effect(10, 0);
            handle_c4.interrupt(category.current_value() + 7);
            cancel_animation_handle(handle_cc);
            cancel_animation_handle(handle_d0);
            cancel_animation_handle(handle_d4);
            if (category.current_value() > 0) {
                handle_cc = file->spawn("stone", category.current_value() + 15, -1, nullptr);
                handle_d0 = file->spawn("stone", category.current_value() + 19, -1, nullptr);
                handle_d4 = file->spawn("stone", 30, -1, nullptr);
            }
            age = 0;
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, 0x80001)) {
            if (category.current_value() == 0) {
                process_sound.request_effect(7, 0);
                state = 5;
                age = 0;
                handle_c4.interrupt(27);
            } else {
                process_sound.request_effect(7, 0);
                EffectParameters parameters;
                handle_dc.update_descendants_event_44f0d0(category.current_value() + 6);
                selection_position = handle_dc.render_position();
                parameters.vector_00 = handle_dc.script_position();
                parameters.vector_0c = Vector3(1.0f, 1.0f, 0.0f);
                parameters.scalar_18 = 0.0f;
                parameters.scalar_1c = 0.0f;
                parameters.color = 0x80202020u;
                parameters.scalar_24 = 192.0f;
                Vector2 scale;
                if (category.selected(1)) {
                    scale = {500.0f, 400.0f};
                } else {
                    scale = {500.0f, 480.0f};
                }
                handle_c8 = particle_effect_info_for_session_437520(0)->spawn_effect(13, parameters, nullptr);
                {
                    handle_c8.resolve()->interpolate_scale_range(20, 1, {1.0f, 1.0f}, scale);
                }
                handle_c8.resolve()->interpolate_position(20, 1, handle_dc.script_position(), handle_dc.render_position());
                Vector3 position = handle_dc.render_position();
                if (category.selected(1)) {
                    position.y += 20.0f;
                }
                handle_d8 = file->spawn("stone", 26, position, 0.0f, -1, nullptr);
                selection.set_count(category.selected(1) ? 8 : 9);
                selection.set_wrapping(1);
                saved_selection = progress_save_manager_5c6108->configuration_choice_forward(
                    category.minus(1), player_record(0)->field_08_value());
                selection = saved_selection;
                handle_d8.interrupt(selection.current_value() + 7);
                state = 4;
                age = 0;
                cancel_animation_handle(handle_d4);
            }
        }
        break;
    case 4:
        selection.snapshot();
        if (STONE_INPUT_BITS(repeated_or_pressed, 0, 0x10)) {
            selection.prev();
        }
        if (STONE_INPUT_BITS(repeated_or_pressed, 0, 0x20)) {
            selection.next();
        }
        if (selection.changed()) {
            process_sound.request_effect(10, 0);
            handle_d8.interrupt(selection.current_value() + 7);
            if (session.mode() == 4 && category.selected(1) &&
                !progress_save_manager_5c6108->configuration_available(
                    player_record(0)->field_08_value(), selection.current_value())) {
                // Leave the preview unchanged for a locked choice.
            } else {
                progress_save_manager_5c6108->set_configuration_choice(category.current_value() - 1,
                    player_record(0)->field_08_value(), selection.current_value());
                player_record(0)->set_starting_configuration(category.current_value() - 1, selection.current_value());
                weapon_stone_info(0)->configure_from_record(player_record(0)->field_08_value());
                handle_c4.interrupt_plus_7(category.current_value() + 5);
                handle_c4.resolve()->interpolate_color(20, 0, animation_draw_color_490(handle_c4.resolve()),
                    stone_configuration_colors[player_record(0)->field_0c_value()]);
            }
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, 0x80001)) {
            int available = progress_save_manager_5c6108->continue_statistic(selection.current_value()) -
                            progress_save_manager_5c6108->used_stone_count(selection.current_value());
            if (session.mode() == 4 && category.selected(1) &&
                !progress_save_manager_5c6108->configuration_available(
                    player_record(0)->field_08_value(), selection.current_value())) {
                process_sound.request_effect(16, 0);
            } else if (available > 0 || category.current_value() == 1) {
                process_sound.request_effect(7, 0);
                goto finish_selection;
            } else {
                process_sound.request_effect(16, 0);
            }
        }
        if (STONE_INPUT_BITS(pressed_bits, 0, 0x106)) {
            {
                process_sound.request_effect(9, 0);
                selection = saved_selection;
                progress_save_manager_5c6108->set_configuration_choice(category.current_value() - 1,
                    player_record(0)->field_08_value(), saved_selection);
                player_record(0)->set_field_1c(progress_save_manager_5c6108->configuration_choice(0, player_record(0)->field_08_value()));
                player_record(0)->set_field_24(progress_save_manager_5c6108->configuration_choice(1, player_record(0)->field_08_value()));
                player_record(0)->set_field_20(progress_save_manager_5c6108->configuration_choice(2, player_record(0)->field_08_value()));
                player_record(0)->set_field_28(progress_save_manager_5c6108->configuration_choice(3, player_record(0)->field_08_value()));
                weapon_stone_info(0)->configure_from_record(player_record(0)->field_08_value());
                cancel_animation_handle_mode2(handle_c4);
            }
        finish_selection:
            // Confirmation and rollback both rebuild the component usage counts.
            for (auto stone : ProgressProfiles::all) {
                progress_save_manager_5c6108->set_used_stones(stone, 0);
            }
            progress_save_manager_5c6108->register_used_stone(progress_save_manager_5c6108->configuration_choice(1, player_record(0)->field_08_value()));
            progress_save_manager_5c6108->register_used_stone(progress_save_manager_5c6108->configuration_choice(2, player_record(0)->field_08_value()));
            progress_save_manager_5c6108->register_used_stone(progress_save_manager_5c6108->configuration_choice(3, player_record(0)->field_08_value()));
            cancel_animation_handle(handle_c8);
            state = 1;
            age = 0;
            cancel_animation_handle(handle_d8);
            handle_c4.interrupt(category.current_value() + 7);
            if (category.current_value() > 0) {
                handle_d4 = file->spawn("stone", 30, -1, nullptr);
            }
        }
        break;
    case 5:
        if (age.at_least(8)) {
            visible = 3;
        }
        if (age.at_least(40)) {
            close();
        }
        break;
    case 6: {
        if (age.less_than(20)) {
            return 1;
        }
        {
            visible = 2;
            EffectParameters parameters;
            parameters.vector_00 = Vector3(528.0f, 350.0f, 0.0f);
            parameters.scalar_18 = 0.0f;
            parameters.scalar_1c = 0.0f;
            parameters.color = 0xffff0000u;
            parameters.scalar_24 = 96.0f;
            handle_c4 = particle_effect_info_for_session_437520(0)->spawn_effect_variant(12, &parameters, nullptr);
            handle_c4.interrupt_plus_7(10);
        }
        {
            category.set_count(5);
            category = 0;
            handle_c4.interrupt(category.current_value() + 7);
            handle_c4.set_packed_color(stone_configuration_colors[player_record(0)->field_0c_value()]);
            handle_c4.resolve()->interpolate_color(20, 0, animation_draw_color_490(handle_c4.resolve()),
                stone_configuration_colors[progress_save_manager_5c6108->configuration_choice_forward(0, player_record(0)->field_08_value())]);
            handle_dc = file->spawn("stone", 27, -1, nullptr);
            handle_e0 = file->spawn("stone", 31, -1, nullptr);
            Animation* filled = handle_e0.find_child(33, 0);
            Animation* empty = handle_e0.find_child(35, 0);
            float ratio = static_cast<float>(player_record(0)->clamped_field_54()) / 200.0f;
            filled->crop_sprite(480.0f - 480.0f * ratio, 0.0f, 480.0f * ratio, 16.0f);
            empty->crop_sprite(480.0f - 480.0f * ratio, 0.0f, 480.0f * ratio, 16.0f);
            filled->set_packed_color(gauge_colors[player_record(0)->field_0c_value()]);
            filled = handle_e0.find_child(34, 0);
            empty = handle_e0.find_child(36, 0);
            ratio = static_cast<float>(player_record(0)->clamped_field_60()) / player_record(0)->stone_gauge_limit();
            filled->crop_sprite(480.0f - 480.0f * ratio, 0.0f, 480.0f * ratio, 16.0f);
            empty->crop_sprite(480.0f - 480.0f * ratio, 0.0f, 480.0f * ratio, 16.0f);
            filled->set_packed_color(gauge_colors[player_record(0)->field_0c_value()]);
            filled = handle_e0.find_child(32, 0);
            filled->set_packed_color(gauge_colors[player_record(0)->field_0c_value()]);
        }
        state = 7;
        age = 0;
        [[fallthrough]];
    }
    case 7: {
        const std::uint32_t spark_colors[4] = {0xf0ff1010, 0xf04040ff, 0xf0d0d000, 0xf020ff20};
        Animation* gauge = handle_e0.find_child(33, 0);
        float fraction = static_cast<float>(player_record(0)->clamped_field_4c()) / player_record(0)->clamped_field_50();
        gauge->set_beam_fraction(fraction);
        gauge->set_scale_x(fraction);
        if (weapon_stone_info(0)->phase_one() && (age % 4) == 0) {
            EffectParameters spark;
            fraction = static_cast<float>(player_record(0)->clamped_field_54()) / 200.0f * fraction;
            spark.vector_00.x = fraction * 480.0f + 80.0f;
            spark.vector_00.y = 920.0f;
            spark.vector_2c.x = -fraction * 480.0f;
            spark.vector_2c.y = 0.0f;
            spark.color = spark_colors[player_record(0)->field_0c_value() / 2];
            particle_effect_info_for_session_437520(0)->spawn_effect(14, spark, nullptr);
        }
        {
            gauge = handle_e0.find_child(34, 0);
            fraction = static_cast<float>(player_record(0)->clamped_field_5c()) / player_record(0)->clamped_field_60();
            gauge->set_beam_fraction(fraction);
            gauge->set_scale_x(fraction);
            gauge->set_rgb(gauge_colors[stone_enemy_controller()->dominant_stone_class() * 2]);
        }
        Animation* filled = handle_e0.find_child(34, 0);
        Animation* empty = handle_e0.find_child(36, 0);
        const float ratio = static_cast<float>(player_record(0)->clamped_field_60()) / player_record(0)->stone_gauge_limit();
        filled->crop_sprite(480.0f - 480.0f * ratio, 0.0f, 480.0f * ratio, 16.0f);
        empty->crop_sprite(480.0f - 480.0f * ratio, 0.0f, 480.0f * ratio, 16.0f);
        if (stone_enemy_controller()->byte_b0_value() && (age % 4) == 0) {
            EffectParameters spark;
            spark.vector_00.x = 80.0f;
            spark.vector_00.y = 912.0f - fraction * 480.0f * player_record(0)->clamped_field_60() / player_record(0)->stone_gauge_limit();
            spark.vector_2c.x = 0.0f;
            spark.vector_2c.y = fraction * 480.0f * player_record(0)->clamped_field_60() / player_record(0)->stone_gauge_limit();
            spark.color = spark_colors[stone_enemy_controller()->dominant_stone_class()];
            particle_effect_info_for_session_437520(0)->spawn_effect(14, spark, nullptr);
        }
        if (field_210f8 == 0) {
            if (player(0)->position_ref().x < -168.0f && player(0)->position_ref().y > 320.0f) {
                field_210f8 = 1;
                pause_child_event5(static_cast<AnimationHandle&&>(handle_e0));
            }
        } else if (!(player(0)->position_ref().x < -160.0f && player(0)->position_ref().y > 304.0f)) {
            field_210f8 = 0;
            handle_e0.interrupt_event4();
        }
        break;
    }
    }
    return 1;
}

#undef STONE_INPUT_BITS

std::int32_t __cdecl th20::stone_menu_update_callback(void* owner) {
    return static_cast<StoneMenuInf*>(owner)->update();
}
