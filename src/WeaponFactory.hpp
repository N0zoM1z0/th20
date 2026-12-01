#pragma once

namespace th20 {
class Weapon;
using WeaponFactory = Weapon* (__cdecl*)();
Weapon* __cdecl create_red_reimu_weapon();
Weapon* __cdecl create_red_2_reimu_weapon();
Weapon* __cdecl create_blue_reimu_weapon();
Weapon* __cdecl create_blue_2_reimu_weapon();
Weapon* __cdecl create_yellow_reimu_weapon();
Weapon* __cdecl create_yellow_2_reimu_weapon();
Weapon* __cdecl create_green_reimu_weapon();
Weapon* __cdecl create_green_2_reimu_weapon();
Weapon* __cdecl create_red_marisa_weapon();
Weapon* __cdecl create_red_2_marisa_weapon();
Weapon* __cdecl create_blue_marisa_weapon();
Weapon* __cdecl create_blue_2_marisa_weapon();
Weapon* __cdecl create_yellow_marisa_weapon();
Weapon* __cdecl create_yellow_2_marisa_weapon();
Weapon* __cdecl create_green_marisa_weapon();
Weapon* __cdecl create_green_2_marisa_weapon();
extern WeaponFactory weapon_factories[2][9];
}
