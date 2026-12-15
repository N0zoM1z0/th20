#include "GameplayProtocol.hpp"
#include "WeaponStoneInfo.hpp"
namespace th20 {
WeaponStoneInf::WeaponStoneInf()
    :animation_file(nullptr),main_stone(nullptr),focused_stone(nullptr),unfocused_stone(nullptr),passive_stone(nullptr),
     mesh(nullptr),phase(0),radius(0),phase_shot_active(0),view_index(0),context(nullptr) {}
Weapon* WeaponStoneInf::passive_weapon() {return passive_stone;}
bool WeaponStoneInf::phase_one() {return phase==stone_phase::active?1:0;}
void WeaponStoneInf::disable() {TaskInf::disable();}
std::uint8_t StoneEnemyCtrlInf::stone_active_value() { return stone_active; }
StoneEnemyCtrlInf* stone_enemy_controller() { return process_stone_enemies; }

}
