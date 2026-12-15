// Original 123B CardInf capture/bomb state update at 0x00487BB0.
#include "Card.hpp"
#include "NativeCardCaptureTimeoutView.hpp"
#include "Bomb.hpp"
namespace th20 {
void CardInf::refresh_487bb0() {
    if (reinterpret_cast<CardInf*>(this)->active()) {
        if (this->elapsed_4887d0()) {
            reinterpret_cast<CardInf*>(this)->bonus = 0;
            reinterpret_cast<CardInf*>(this)->spell_flags.bits &= ~2u;
            reinterpret_cast<CardInf*>(this)->spell_flags.bits &= ~0x20u;
        } else if (reinterpret_cast<CardInf*>(this)->context->bomb_controller()->active()) {
            reinterpret_cast<CardInf*>(this)->spell_flags.bits |= 0x20u;
        }
    }
}
}
