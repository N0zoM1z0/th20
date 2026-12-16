#include "AnimationProtocol.hpp"
#include "FloatConstants.hpp"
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

void SprtInf::set_keep_on_file_detach(std::uint8_t value) {
    base.flags.lifetime_bits.keep_on_file_detach = value;
}
}

std::int32_t EffectPyramidInf::initialize(const EffectParameters& parameters, std::int32_t) {
    Angle direction(parameters.angle);
    radius = parameters.length;
    int vertex = 0;
    for (int face = 0; face < 4; ++face) {
        points[vertex++] = Vector2(0.0f, 0.0f);
        polar2(points[vertex++], static_cast<float>(direction), parameters.length);
        direction += constants::pi / 2.0f;
        polar2(points[vertex++], static_cast<float>(direction), parameters.length);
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
        animation->set_position(parameters.position);
        animation->set_layer(30);
        animation->set_keep_on_file_detach(1);
    }
    int component = 0;
    for (auto& marker : markers) {
        marker = stone_menu_info()->animation_file()->spawn_secondary(stone_stem, 1, FVector(0.0f, 0.0f, 0.0f), nullptr);
        marker.update_descendants_event(player_record(0)->starting_configuration(component) + 7);
        ++component;
    }
    center_marker = stone_menu_info()->animation_file()->spawn_secondary(stone_stem, 15, FVector(0.0f, 0.0f, 0.0f), nullptr);
    driver = stone_menu_info()->animation_file()->spawn_secondary(stone_stem, 0, FVector(0.0f, 0.0f, 0.0f), nullptr);
    age = 0;
    fade_timer = -1;
    highlighted = 0;
    return 0;
}

std::int32_t EffectPyramidInf::interrupt(std::int32_t event) {
    driver.interrupt(event);
    switch (event) {
    case effect_pyramid_event::confirm_center:
        pause_child_event6(static_cast<SprtID&&>(center_marker));
        break;
    case effect_pyramid_event::close:
        animation->interpolate_alpha(20, 0, 0);
        fade_timer = 20;
        for (auto& marker : markers) marker.interrupt(event);
        center_marker.interrupt(event);
        break;
    case effect_pyramid_event::confirm:
        for (auto& marker : markers) marker.interrupt(event);
        break;
    case effect_pyramid_event::restore:
        for (int component : ProgressComponents::all) {
            markers[component].update_descendants_event(
                progress_save_manager->configuration_choice(component, player_record(0)->character_value()) + 7);
        }
        animation->interpolate_alpha(20, 0, 255);
        for (auto& marker : markers) marker.interrupt(event);
        break;
    case effect_pyramid_event::cursor_center:
    case effect_pyramid_event::commit_center:
        for (auto& marker : markers) marker.interrupt(3);
        center_marker.interrupt(2);
        highlighted = 0;
        break;
    case effect_pyramid_event::commit_main_stone:
        markers[0].update_descendants_event(
            progress_save_manager->configuration_choice(0, player_record(0)->character_value()) + 7);
        [[fallthrough]];
    case effect_pyramid_event::cursor_main_stone:
        markers[0].interrupt(2);
        markers[1].interrupt(3);
        markers[2].interrupt(3);
        markers[3].interrupt(3);
        center_marker.interrupt(3);
        highlighted = 1;
        break;
    case effect_pyramid_event::commit_unfocused_stone:
        markers[1].update_descendants_event(
            progress_save_manager->configuration_choice(1, player_record(0)->character_value()) + 7);
        [[fallthrough]];
    case effect_pyramid_event::cursor_unfocused_stone:
        markers[0].interrupt(3);
        markers[1].interrupt(2);
        markers[2].interrupt(3);
        markers[3].interrupt(3);
        center_marker.interrupt(3);
        highlighted = 2;
        break;
    case effect_pyramid_event::commit_focused_stone:
        markers[2].update_descendants_event(
            progress_save_manager->configuration_choice(2, player_record(0)->character_value()) + 7);
        [[fallthrough]];
    case effect_pyramid_event::cursor_focused_stone:
        markers[0].interrupt(3);
        markers[1].interrupt(3);
        markers[2].interrupt(2);
        markers[3].interrupt(3);
        center_marker.interrupt(3);
        highlighted = 3;
        break;
    case effect_pyramid_event::commit_passive_stone:
        markers[3].update_descendants_event(
            progress_save_manager->configuration_choice(3, player_record(0)->character_value()) + 7);
        [[fallthrough]];
    case effect_pyramid_event::cursor_passive_stone:
        markers[0].interrupt(3);
        markers[1].interrupt(3);
        markers[2].interrupt(3);
        markers[3].interrupt(2);
        center_marker.interrupt(3);
        highlighted = 4;
        break;
    case effect_pyramid_event::dim:
        animation->interpolate_alpha(20, 0, 96);
        for (auto& marker : markers) marker.interrupt(event);
        break;
    case effect_pyramid_event::show_overview:
        draw_center = 1;
        center_marker.retire();
        driver.retire();
        driver = stone_menu_info()->animation_file()->spawn_secondary(stone_stem, 4, FVector(0.0f, 0.0f, 0.0f), nullptr);
        for (auto& marker : markers) {
            marker.retire();
            marker = stone_menu_info()->animation_file()->spawn_secondary(stone_stem, 5, FVector(0.0f, 0.0f, 0.0f), nullptr);
        }
        for (int component : ProgressComponents::all) {
            if (!player_record(0)->component_state(component)) {
                markers[component].interrupt_from_label7(player_record(0)->starting_configuration(component));
            } else {
                markers[component].interrupt_from_label7(player_record(0)->starting_configuration(component) + 10);
            }
        }
        break;
    }
    return 0;
}
