// Update the spell capture/bomb flags (0x00487BB0).
#include "MenuProtocol.hpp"
#include "Card.hpp"
#include <cstdint>
#include "Bomb.hpp"
namespace th20 {
void CardInf::refresh() {
    if (this->active()) {
        if (this->bonus_grace_elapsed()) {
            this->bonus = 0;
            this->spell_flags.bits &= ~spell_flag::bonus_available;
            this->spell_flags.bits &= ~spell_flag::bomb_active;
        } else if (this->context->bomb_controller()->active()) {
            this->spell_flags.bits |= spell_flag::bomb_active;
        }
    }
}
}
