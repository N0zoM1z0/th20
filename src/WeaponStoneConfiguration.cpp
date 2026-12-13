#include "WeaponStoneInfo.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "Weapon.hpp"
#include "WeaponFactory.hpp"
#include "DiagnosticAllocator.hpp"

namespace th20 {
WeaponFactory weapon_factories[2][9] = {
    {create_red_reimu_weapon, create_red_2_reimu_weapon, create_blue_reimu_weapon, create_blue_2_reimu_weapon, create_yellow_reimu_weapon, create_yellow_2_reimu_weapon, create_green_reimu_weapon, create_green_2_reimu_weapon, create_red_reimu_weapon},
    {create_red_marisa_weapon, create_red_2_marisa_weapon, create_blue_marisa_weapon, create_blue_2_marisa_weapon, create_yellow_marisa_weapon, create_yellow_2_marisa_weapon, create_green_marisa_weapon, create_green_2_marisa_weapon, create_red_marisa_weapon},
};

std::int32_t PlayerRecord::field_1c_value() { return field_1c; }
std::int32_t PlayerRecord::field_24_value() { return field_24; }
std::int32_t PlayerRecord::field_20_value() { return field_20; }
std::int32_t PlayerRecord::field_28_value() { return field_28; }

std::int32_t PlayerRecord::component_weapon_choice(std::int32_t component) {
    switch (component) {
    default:
    case 0: return field_1c_value();
    case 1: return field_24_value();
    case 2: return field_20_value();
    case 3: return field_28_value();
    }
}

} // namespace th20

void StoneBaseInf::set_role(std::int32_t value) { role = value; }
void StoneBaseInf::set_stone_id(std::int32_t value) { stone_id = value; }

namespace th20 {

void WeaponStoneInfo::configure_from_record(std::int32_t kind) {
    configure_main_weapon(kind, player_record(0)->field_1c_value());
    configure_unfocused_weapon(kind, player_record(0)->field_24_value());
    configure_focused_weapon(kind, player_record(0)->field_20_value());
    configure_passive_weapon(kind, player_record(0)->field_28_value());
}

void WeaponStoneInfo::configure_main_weapon(std::int32_t character, std::int32_t choice) {
    process_allocator->release_object(weapon_28);
    weapon_28 = nullptr;
    player_record(0)->set_field_0c(choice);
    weapon_28 = weapon_factories[character][choice]();
    weapon_28->set_role(0);
    weapon_28->set_stone_id(choice);
}

void WeaponStoneInfo::configure_unfocused_weapon(std::int32_t character, std::int32_t choice) {
    process_allocator->release_object(weapon_30);
    weapon_30 = nullptr;
    player_record(0)->set_field_2e(0);
    if (choice == 8) {
        choice = player_record(0)->component_weapon_choice(0);
        player_record(0)->set_field_2e(1);
    }
    player_record(0)->set_field_14(choice);
    weapon_30 = weapon_factories[character][choice]();
    weapon_30->set_role(1);
    weapon_30->set_stone_id(choice);
}

void WeaponStoneInfo::configure_focused_weapon(std::int32_t character, std::int32_t choice) {
    process_allocator->release_object(weapon_2c);
    weapon_2c = nullptr;
    player_record(0)->set_field_2d(0);
    if (choice == 8) {
        choice = player_record(0)->component_weapon_choice(0);
        player_record(0)->set_field_2d(1);
    }
    player_record(0)->set_field_10(choice);
    weapon_2c = weapon_factories[character][choice]();
    weapon_2c->set_role(2);
    weapon_2c->set_stone_id(choice);
}

void WeaponStoneInfo::configure_passive_weapon(std::int32_t character, std::int32_t choice) {
    process_allocator->release_object(weapon_34);
    weapon_34 = nullptr;
    player_record(0)->set_field_2f(0);
    if (choice == 8) {
        choice = player_record(0)->component_weapon_choice(0);
        player_record(0)->set_field_2f(1);
    }
    player_record(0)->set_field_18(choice);
    weapon_34 = weapon_factories[character][choice]();
    weapon_34->set_role(3);
    weapon_34->set_stone_id(choice);
}
}
