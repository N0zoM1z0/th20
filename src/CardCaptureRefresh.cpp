// Update the spell capture/bomb flags (0x00487BB0).
#include "Card.hpp"
#include <cstdint>
#include "Bomb.hpp"
namespace th20 {
void CardInf::refresh() {
    if (this->active()) {
        if (this->bonus_grace_elapsed()) {
            this->bonus = 0;
            this->spell_flags.bits &= ~2u;
            this->spell_flags.bits &= ~0x20u;
        } else if (this->context->bomb_controller()->active()) {
            this->spell_flags.bits |= 0x20u;
        }
    }
}
}
