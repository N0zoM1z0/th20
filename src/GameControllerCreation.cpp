#include "GameControllerCreation.hpp"
#include "GameController.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "Graphics.hpp"
#include "ItemResourceOwners.hpp"
#include "WeaponStoneInfo.hpp"

namespace th20 {
extern std::uint32_t native_input_latch_5b8858;

void __cdecl load_game_controller(void*) {
    current_game_controller->load();
}

GameController* create_game_controller(std::int32_t restart_mode) {
    auto* controller = process_allocator->allocate_object<GameController>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\game.cpp:594 GameInf");
    native_input_latch_5b8858 = 0;
    process_graphics.get_device()->EvictManagedResources();
    current_game_controller = controller;
    controller->restart_mode = restart_mode;
    controller->game_flags.bits |= 4u;
    TaskInfo* weapon = weapon_stone_info(0);
    weapon->disable();
    TaskInfo* menu = stone_menu_info();
    menu->disable();
    process_graphics.start_background_task(load_game_controller, nullptr);
    return controller;
}

} // namespace th20
