#include "Card.hpp"

namespace th20 {
std::uint32_t Card::flag_3_value() {
    return (spell_flags.bits >> 3) & 1u;
}

bool Card::reduces_enemy_damage() {
    return active() && ((spell_flags.bits >> 5) & 1u);
}

void Card::request_phase_timeout() {
    spell_flags.bits |= 0x80u;
}
}
