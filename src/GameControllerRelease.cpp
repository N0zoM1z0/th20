#include "WindowState.hpp"
#include "GameControllerRelease.hpp"
#include "GameController.hpp"
#include "DiagnosticAllocator.hpp"

namespace th20 {

void destroy_game_controller_4bd3d0(GameInf* controller) {
    auto* owner = controller;
    window_state.present_sleep_profile = 0;
    if (owner) {
        process_allocator->release_object<TaskInf>(owner);
        owner = nullptr;
    }
}
} // namespace th20
