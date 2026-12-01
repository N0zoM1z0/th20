#pragma once
#include <cstdint>

namespace th20 {
class GameController;
GameController* create_game_controller(std::int32_t restart_mode);
}
