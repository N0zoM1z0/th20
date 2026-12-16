#include "SystemProtocol.hpp"
#include "GameController.hpp"

namespace th20 {

std::uint8_t GameInf::stage_clearing() const {
    return (game_flags.bits>>game_flag::stage_clearing_bit)&1u;
}

}
