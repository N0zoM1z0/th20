#include "Session.hpp"
#include "GameController.hpp"
#include "WindowState.hpp"
#include "NativeCardClockViews.hpp"

namespace th20 {

void Session::capture_load_time() {
    if (current_game_controller->restart() == 0)
        field_2b0 = reinterpret_cast<NativeCardWindowTimeView&>(
            window_state).current_seconds_41cb10();
}

} // namespace th20
