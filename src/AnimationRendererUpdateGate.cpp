// Renderer animation update, skipped while the game controller has updates
// suppressed and animation frozen.
#include "SystemProtocol.hpp"
#include "GameController.hpp"
#include "AnimationRendererUpdates.hpp"
namespace th20 {
extern GameInf* current_game_controller;
int __cdecl animation_renderer_update_if_running(SprtCtrlInf* pool) {
    if (current_game_controller && current_game_controller->update_suppressed() &&
        current_game_controller->animation_frozen()) return chain_action::continue_chain;
    return animation_renderer_update(pool);
}
}
