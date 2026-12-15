#include "WeaponStoneInfo.hpp"
namespace th20 {
WeaponStoneInf::WeaponStoneInf()
    :animation_file(nullptr),weapon_28(nullptr),weapon_2c(nullptr),weapon_30(nullptr),weapon_34(nullptr),
     mesh(nullptr),phase(0),radius(0),byte_78(0),view_index(0),context(nullptr) {}
Weapon* WeaponStoneInf::passive_weapon() {return weapon_34;}
bool WeaponStoneInf::phase_one() {return phase==1?1:0;}
void WeaponStoneInf::disable() {TaskInf::disable();}
std::uint8_t StoneEnemyCtrlInf::byte_b0_value() { return byte_b0; }
StoneEnemyCtrlInf* stone_enemy_controller() { return process_stone_enemies; }

}
