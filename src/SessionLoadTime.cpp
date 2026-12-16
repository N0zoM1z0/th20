#include "SystemProtocol.hpp"
#include "Session.hpp"
#include "GameController.hpp"
#include "WindowState.hpp"

namespace th20 {

void Session::capture_load_time() {
    if (current_game_controller->replay_mode_value() == replay_mode::recording)
        play_time_start = window_state.current_seconds();
}

} // namespace th20
