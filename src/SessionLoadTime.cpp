#include "Session.hpp"
#include "GameController.hpp"
#include "WindowState.hpp"

namespace th20 {

void Session::capture_load_time() {
    if (current_game_controller->restart() == 0)
        play_time_start = window_state.current_seconds();
}

} // namespace th20
