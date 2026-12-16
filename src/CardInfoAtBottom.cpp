#include "MenuProtocol.hpp"
#include "Card.hpp"
#include "CardTick.hpp"
#include <cstdint>
namespace th20 {
// Bit 8 of spell_flags (0x004888A0).
std::uint32_t CardInf::info_at_bottom() const {
    return (this->spell_flags.bits>>spell_flag::info_at_bottom_bit)&1u;
}
}
