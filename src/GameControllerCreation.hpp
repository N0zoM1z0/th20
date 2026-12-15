#pragma once
#include <cstdint>

namespace th20 {
class GameInf;
GameInf* create_game_controller(std::int32_t restart_mode);
}
