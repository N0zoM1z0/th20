#include "EffectPyramid.hpp"

#include "GameController.hpp"
#include "Weapon.hpp"
#include "WeaponStoneInfo.hpp"

namespace th20 {
bool WeaponStoneInf::main_phase_active() {
    return main_stone && main_stone->phase_active();
}
bool WeaponStoneInf::unfocused_shooting() {
    return unfocused_stone && unfocused_stone->unfocused_shooting();
}
bool WeaponStoneInf::focused_shooting() {
    return focused_stone && focused_stone->focused_shooting();
}
bool WeaponStoneInf::passive_active() {
    return passive_stone && passive_stone->passive_active();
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
                    markers[index].update_descendants_event(28);
                }
                --flash.frames;
            }
        } else if (flash.frames < 0) {
            markers[index].update_descendants_event(27);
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
