#include "SystemProtocol.hpp"
#include "WindowState.hpp"
#include "GameControllerCreation.hpp"
#include "GameController.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "Graphics.hpp"
#include "ItemResourceOwners.hpp"
#include "WeaponStoneInfo.hpp"

namespace th20 {

void __cdecl load_game_controller(void*) {
    current_game_controller->load();
}

GameInf* create_game_controller(std::int32_t replay_mode) {
    auto* controller = process_allocator->allocate_object<GameInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\game.cpp:594 GameInf");
    window_state.present_sleep_profile = 0;
    process_graphics.get_device()->EvictManagedResources();
    current_game_controller = controller;
    controller->replay_mode = replay_mode;
    controller->game_flags.bits |= game_flag::loading;
    TaskInf* weapon = weapon_stone_info(0);
    weapon->disable();
    TaskInf* menu = stone_menu_info();
    menu->disable();
    process_graphics.start_background_task(load_game_controller, nullptr);
    return controller;
}

} // namespace th20
