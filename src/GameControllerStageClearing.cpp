#include "GameController.hpp"

namespace th20 {

std::uint8_t GameInf::stage_clearing() const {
    return (game_flags.bits>>6)&1u;
}

}
