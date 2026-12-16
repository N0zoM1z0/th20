#include "MenuProtocol.hpp"
#include "Card.hpp"

namespace th20 {
std::uint32_t CardInf::bonus_frozen() {
    return (spell_flags.bits >> spell_flag::bonus_frozen_bit) & 1u;
}

bool CardInf::reduces_enemy_damage() {
    return active() && ((spell_flags.bits >> spell_flag::bomb_active_bit) & 1u);
}

void CardInf::request_phase_timeout() {
    spell_flags.bits |= spell_flag::timed_out;
}
}
