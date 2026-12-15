#include "Card.hpp"
#include "NativeCardTickViews.hpp"
#include <cstdint>
namespace th20 {
// Original 23B CardInf bit-8 getter at 0x004888A0. The two native game
// callers (875B CardInf tick, 6,073B battle controller) pass actual CardInf*
// receivers. A borrowed view preserves the real CardInf+0x78 flag ABI;
// this is not allocated and introduces no extra object storage.
std::uint32_t NativeCardBit8GetterView::flag8_value_4888a0() const {
    return (reinterpret_cast<const CardInf*>(this)->spell_flags.bits>>8)&1u;
}
}
