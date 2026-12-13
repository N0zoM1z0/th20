#include "EffectPyramid.hpp"

#include "GameController.hpp"
#include "Weapon.hpp"
#include "WeaponStoneInfo.hpp"

namespace th20 {
bool WeaponStoneInfo::main_phase_active() {
    return weapon_28 && weapon_28->phase_active();
}
bool WeaponStoneInfo::unfocused_shooting() {
    return weapon_30 && weapon_30->unfocused_shooting();
}
bool WeaponStoneInfo::focused_shooting() {
    return weapon_2c && weapon_2c->focused_shooting();
}
bool WeaponStoneInfo::passive_active() {
    return weapon_34 && weapon_34->passive_active();
}
}

using namespace th20;

std::int32_t EffectPyramidInf::update() {
    if (current_game_controller && !current_game_controller->update_node_enabled()) return 0;
    age++;
    if (fade_timer.greater_than(0)) {
        fade_timer--;
        if (fade_timer.at_most(0)) return 1;
    }
    flashes[0].active = weapon_stone_info(0)->main_phase_active();
    flashes[1].active = weapon_stone_info(0)->unfocused_shooting();
    flashes[2].active = weapon_stone_info(0)->focused_shooting();
    flashes[3].active = weapon_stone_info(0)->passive_active();
    int index = 0;
    for (auto& flash : flashes) {
        if (!flash.active) {
            if (flash.frames >= 0) {
                if (flash.frames == 0) {
                    markers[index].update_descendants_event_44f0d0(28);
                }
                --flash.frames;
            }
        } else if (flash.frames < 0) {
            markers[index].update_descendants_event_44f0d0(27);
            flash.frames = 10;
        }
        ++index;
    }
    for (auto& pulse : pulses) {
        if (pulse.enabled) {
            pulse.radius += 0.02f;
            if (pulse.radius >= 1.3f) pulse.radius = 0.0f;
        }
    }
    return 0;
}
