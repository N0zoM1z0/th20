#include "ItemResourceOwners.hpp"
#include "ProgressSaveManager.hpp"
#include "ProgressRanges.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "ParticleEffectInfoLookup26.hpp"
#include "Animation.hpp"

namespace th20 {
std::uint32_t __fastcall animation_draw_color_490(Animation* animation);
void __fastcall cancel_animation_handle(const AnimationHandle& handle);

} // namespace th20

using namespace th20;

char* StoneMenuInf::stone_name(std::int32_t stone) { return names[stone * 4]; }

void StoneMenuInf::close() {
    cancel_animation_handle(handle_c4);
    cancel_animation_handle(handle_cc);
    cancel_animation_handle(handle_d0);
    handle_c8.retire();
    handle_d8.retire();
    handle_e0.retire();
    handle_e4.retire();
    visible = 0;
    state = 0;
}
namespace th20 {
extern const float native_stone_effect_x_57370c, native_stone_effect_y_56f108;
extern const float popup_half_width_56e050, native_stone_exit_x_56cdb0, native_stone_exit_y_56fa3c;
extern const std::uint32_t stone_configuration_colors[9] = {
    0xffff0000, 0xffff0000, 0xff0000ff, 0xff0000ff, 0xffffff00,
    0xffffff00, 0xff00c000, 0xff00c000, 0xff808080
};

} // namespace th20

void StoneMenuInf::transition(std::int32_t mode) {
    switch (mode) {
    case 0: {
        visible = 1;
        if (session.mode() == 4) {
            while (!progress_save_manager_5c6108->configuration_available(
                    player_record(0)->field_08_value(),
                    progress_save_manager_5c6108->configuration_choice(0, player_record(0)->field_08_value()))) {
                progress_save_manager_5c6108->set_configuration_choice(0,
                    player_record(0)->field_08_value(),
                    (progress_save_manager_5c6108->configuration_choice_forward(0, player_record(0)->field_08_value()) + 1) % 8);
            }
        }
        for (auto component : ProgressComponents::all)
            player_record(0)->set_starting_configuration(component,
                progress_save_manager_5c6108->configuration_choice(component, player_record(0)->field_08_value()));
        {
            for (auto choice : ProgressProfiles::all)
                progress_save_manager_5c6108->set_used_stones(choice, 0);
            progress_save_manager_5c6108->register_used_stone(
                progress_save_manager_5c6108->configuration_choice(1, player_record(0)->field_08_value()));
            progress_save_manager_5c6108->register_used_stone(
                progress_save_manager_5c6108->configuration_choice(2, player_record(0)->field_08_value()));
            progress_save_manager_5c6108->register_used_stone(
                progress_save_manager_5c6108->configuration_choice(3, player_record(0)->field_08_value()));
        }
        EffectParameters parameters;
        parameters.vector_00 = Vector3(native_stone_effect_x_57370c, native_stone_effect_y_56f108, 0);
        parameters.scalar_18 = 0;
        parameters.scalar_1c = 0;
        parameters.color = 0xffff0000;
        parameters.scalar_24 = popup_half_width_56e050;
        handle_c4 = particle_effect_info_for_session_437520(0)->spawn_effect(12, parameters, nullptr);
        age = 0;
        category.set_count(5);
        handle_c4.interrupt(7);
        category = 0;
        handle_c4.set_packed_color(stone_configuration_colors[
            progress_save_manager_5c6108->configuration_choice_forward(0, player_record(0)->field_08_value())]);
        handle_c4.resolve()->interpolate_color(20, 0,
            animation_draw_color_490(handle_c4.resolve()),
            stone_configuration_colors[player_record(0)->starting_configuration(0)]);
        handle_dc = file->spawn("stone", 27, -1, nullptr);
        state = 1;
        break;
    }
    case 1:
        age = 0;
        state = 6;
        break;
    case 2:
        age = 0;
        state = 8;
        handle_e4 = animation_file()->spawn_flag4("stone", 1,
            Vector3(native_stone_exit_x_56cdb0, native_stone_exit_y_56fa3c, 0), nullptr);
        handle_e4.update_descendants_event4();
        break;
    }
}
