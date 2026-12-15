// Original 123B CardInf capture/bomb state update at 0x00487BB0.
#include "Card.hpp"
#include "NativeCardCaptureTimeoutView.hpp"
#include "Bomb.hpp"
namespace th20 {
void CardInf::refresh_487bb0() {
    if (this->active()) {
        if (this->elapsed_4887d0()) {
            this->bonus = 0;
            this->spell_flags.bits &= ~2u;
            this->spell_flags.bits &= ~0x20u;
        } else if (this->context->bomb_controller()->active()) {
            this->spell_flags.bits |= 0x20u;
        }
    }
}
}
