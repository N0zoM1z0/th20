#include "GameplayProtocol.hpp"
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

std::int32_t PlayerRecord::main_stone_choice_value() { return main_stone_choice; }
std::int32_t PlayerRecord::unfocused_stone_choice_value() { return unfocused_stone_choice; }
std::int32_t PlayerRecord::focused_stone_choice_value() { return focused_stone_choice; }
std::int32_t PlayerRecord::passive_stone_choice_value() { return passive_stone_choice; }

std::int32_t PlayerRecord::component_weapon_choice(std::int32_t component) {
    switch (component) {
    default:
    case stone_role::main: return main_stone_choice_value();
    case stone_role::unfocused: return unfocused_stone_choice_value();
    case stone_role::focused: return focused_stone_choice_value();
    case stone_role::passive: return passive_stone_choice_value();
    }
}

} // namespace th20

void StoneBaseInf::set_role(std::int32_t value) { role = value; }
void StoneBaseInf::set_stone_id(std::int32_t value) { stone_id = value; }

namespace th20 {

void WeaponStoneInf::configure_from_record(std::int32_t kind) {
    configure_main_weapon(kind, player_record(0)->main_stone_choice_value());
    configure_unfocused_weapon(kind, player_record(0)->unfocused_stone_choice_value());
    configure_focused_weapon(kind, player_record(0)->focused_stone_choice_value());
    configure_passive_weapon(kind, player_record(0)->passive_stone_choice_value());
}

void WeaponStoneInf::configure_main_weapon(std::int32_t character, std::int32_t choice) {
    process_allocator->release_object(main_stone);
    main_stone = nullptr;
    player_record(0)->set_main_stone(choice);
    main_stone = weapon_factories[character][choice]();
    main_stone->set_role(0);
    main_stone->set_stone_id(choice);
}

void WeaponStoneInf::configure_unfocused_weapon(std::int32_t character, std::int32_t choice) {
    process_allocator->release_object(unfocused_stone);
    unfocused_stone = nullptr;
    player_record(0)->set_unfocused_uses_main_stone(0);
    if (choice == 8) {
        choice = player_record(0)->component_weapon_choice(0);
        player_record(0)->set_unfocused_uses_main_stone(1);
    }
    player_record(0)->set_unfocused_stone(choice);
    unfocused_stone = weapon_factories[character][choice]();
    unfocused_stone->set_role(1);
    unfocused_stone->set_stone_id(choice);
}

void WeaponStoneInf::configure_focused_weapon(std::int32_t character, std::int32_t choice) {
    process_allocator->release_object(focused_stone);
    focused_stone = nullptr;
    player_record(0)->set_focused_uses_main_stone(0);
    if (choice == 8) {
        choice = player_record(0)->component_weapon_choice(0);
        player_record(0)->set_focused_uses_main_stone(1);
    }
    player_record(0)->set_focused_stone(choice);
    focused_stone = weapon_factories[character][choice]();
    focused_stone->set_role(2);
    focused_stone->set_stone_id(choice);
}

void WeaponStoneInf::configure_passive_weapon(std::int32_t character, std::int32_t choice) {
    process_allocator->release_object(passive_stone);
    passive_stone = nullptr;
    player_record(0)->set_passive_uses_main_stone(0);
    if (choice == 8) {
        choice = player_record(0)->component_weapon_choice(0);
        player_record(0)->set_passive_uses_main_stone(1);
    }
    player_record(0)->set_passive_stone(choice);
    passive_stone = weapon_factories[character][choice]();
    passive_stone->set_role(3);
    passive_stone->set_stone_id(choice);
}
}
