#include "EffectPyramid.hpp"

#include "Angle.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "ItemResourceOwners.hpp"
#include "PauseAnimationEvents.hpp"
#include "ProgressRanges.hpp"
#include "ProgressSaveManager.hpp"
#include "Session.hpp"

using namespace th20;

namespace {
constexpr char stone_stem[] = "stone";
}

namespace th20 {
void polar2(Vector2& destination, float direction, float length);
extern const float native_pi;

void Animation::set_flag_4b0_bit1(std::uint8_t value) {
    base.flags.bits_18.bit_1 = value;
}
}

std::int32_t EffectPyramidInf::initialize(const EffectParameters& parameters, std::int32_t) {
    Angle direction(parameters.scalar_18);
    radius = parameters.scalar_24;
    int vertex = 0;
    for (int face = 0; face < 4; ++face) {
        points[vertex++] = Vector2(0.0f, 0.0f);
        polar2(points[vertex++], static_cast<float>(direction), parameters.scalar_24);
        direction += native_pi / 2.0f;
        polar2(points[vertex++], static_cast<float>(direction), parameters.scalar_24);
    }
    colors[0] = 0xff202020u;
    colors[1] = 0x80202020u;
    colors[2] = 0x80202020u;
    colors[3] = 0xff808080u;
    colors[4] = 0x80808080u;
    colors[5] = 0x80808080u;
    colors[6] = 0xfff0f0f0u;
    colors[7] = 0x80f0f0f0u;
    colors[8] = 0x80f0f0f0u;
    colors[9] = 0xff808080u;
    colors[10] = 0x80808080u;
    colors[11] = 0x80808080u;
    base_color = parameters.color;
    {
        animation->set_packed_color(base_color.get());
        animation->set_position(parameters.vector_00);
        animation->set_layer(30);
        animation->set_flag_4b0_bit1(1);
    }
    int component = 0;
    for (auto& marker : markers) {
        marker = stone_menu_info()->animation_file()->spawn_flag4(stone_stem, 1, Vector3(0.0f, 0.0f, 0.0f), nullptr);
        marker.update_descendants_event_44f0d0(player_record(0)->starting_configuration(component) + 7);
        ++component;
    }
    center_marker = stone_menu_info()->animation_file()->spawn_flag4(stone_stem, 15, Vector3(0.0f, 0.0f, 0.0f), nullptr);
    driver = stone_menu_info()->animation_file()->spawn_flag4(stone_stem, 0, Vector3(0.0f, 0.0f, 0.0f), nullptr);
    age = 0;
    fade_timer = -1;
    highlighted = 0;
    return 0;
}

std::int32_t EffectPyramidInf::interrupt(std::int32_t event) {
    driver.interrupt(event);
    switch (event) {
    case 27:
        pause_child_event6(static_cast<AnimationHandle&&>(center_marker));
        break;
    case 1:
        animation->interpolate_alpha(20, 0, 0);
        fade_timer = 20;
        for (auto& marker : markers) marker.interrupt(event);
        center_marker.interrupt(event);
        break;
    case 6:
        for (auto& marker : markers) marker.interrupt(event);
        break;
    case 2:
        for (int component : ProgressComponents::all) {
            markers[component].update_descendants_event_44f0d0(
                progress_save_manager_5c6108->configuration_choice(component, player_record(0)->field_08_value()) + 7);
        }
        animation->interpolate_alpha(20, 0, 255);
        for (auto& marker : markers) marker.interrupt(event);
        break;
    case 7:
    case 12:
        for (auto& marker : markers) marker.interrupt(3);
        center_marker.interrupt(2);
        highlighted = 0;
        break;
    case 13:
        markers[0].update_descendants_event_44f0d0(
            progress_save_manager_5c6108->configuration_choice(0, player_record(0)->field_08_value()) + 7);
        [[fallthrough]];
    case 8:
        markers[0].interrupt(2);
        markers[1].interrupt(3);
        markers[2].interrupt(3);
        markers[3].interrupt(3);
        center_marker.interrupt(3);
        highlighted = 1;
        break;
    case 14:
        markers[1].update_descendants_event_44f0d0(
            progress_save_manager_5c6108->configuration_choice(1, player_record(0)->field_08_value()) + 7);
        [[fallthrough]];
    case 9:
        markers[0].interrupt(3);
        markers[1].interrupt(2);
        markers[2].interrupt(3);
        markers[3].interrupt(3);
        center_marker.interrupt(3);
        highlighted = 2;
        break;
    case 15:
        markers[2].update_descendants_event_44f0d0(
            progress_save_manager_5c6108->configuration_choice(2, player_record(0)->field_08_value()) + 7);
        [[fallthrough]];
    case 10:
        markers[0].interrupt(3);
        markers[1].interrupt(3);
        markers[2].interrupt(2);
        markers[3].interrupt(3);
        center_marker.interrupt(3);
        highlighted = 3;
        break;
    case 16:
        markers[3].update_descendants_event_44f0d0(
            progress_save_manager_5c6108->configuration_choice(3, player_record(0)->field_08_value()) + 7);
        [[fallthrough]];
    case 11:
        markers[0].interrupt(3);
        markers[1].interrupt(3);
        markers[2].interrupt(3);
        markers[3].interrupt(2);
        center_marker.interrupt(3);
        highlighted = 4;
        break;
    case 3:
        animation->interpolate_alpha(20, 0, 96);
        for (auto& marker : markers) marker.interrupt(event);
        break;
    case 17:
        draw_center = 1;
        center_marker.retire();
        driver.retire();
        driver = stone_menu_info()->animation_file()->spawn_flag4(stone_stem, 4, Vector3(0.0f, 0.0f, 0.0f), nullptr);
        for (auto& marker : markers) {
            marker.retire();
            marker = stone_menu_info()->animation_file()->spawn_flag4(stone_stem, 5, Vector3(0.0f, 0.0f, 0.0f), nullptr);
        }
        for (int component : ProgressComponents::all) {
            if (!player_record(0)->component_state(component)) {
                markers[component].interrupt_offset_7(player_record(0)->starting_configuration(component));
            } else {
                markers[component].interrupt_offset_7(player_record(0)->starting_configuration(component) + 10);
            }
        }
        break;
    }
    return 0;
}
