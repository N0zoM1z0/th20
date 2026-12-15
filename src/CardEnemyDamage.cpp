#include "Card.hpp"

namespace th20 {
std::uint32_t CardInf::flag_3_value() {
    return (spell_flags.bits >> 3) & 1u;
}

bool CardInf::reduces_enemy_damage() {
    return active() && ((spell_flags.bits >> 5) & 1u);
}

void CardInf::request_phase_timeout() {
    spell_flags.bits |= 0x80u;
}
}
