#include "MenuProtocol.hpp"
#include "Card.hpp"
#include "CardTick.hpp"
#include <cstdint>
namespace th20 {
// Spell flag bit 8 (CardInf+0x78), 0x004888A0.
std::uint32_t CardInf::info_at_bottom() const {
    return (this->spell_flags.bits>>spell_flag::info_at_bottom_bit)&1u;
}
}
