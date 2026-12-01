#include "GameControllerRelease.hpp"
#include "GameController.hpp"
#include "DiagnosticAllocator.hpp"

namespace th20 {
extern std::uint32_t native_input_latch_5b8858;

void destroy_game_controller_4bd3d0(GameController* controller) {
    auto* owner = controller;
    native_input_latch_5b8858 = 0;
    if (owner) {
        process_allocator->release_object<TaskInfo>(owner);
        owner = nullptr;
    }
}
} // namespace th20
