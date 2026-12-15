// Native CardInf finish status helpers, whole original non-relocated contributions.
#include "NativeCardFinishViews.hpp"
#include "ReplayRecords.hpp"
#include "Card.hpp"
std::int32_t ReplayInf::is_paused_488800() const {
    return *reinterpret_cast<const std::int32_t*>(
        reinterpret_cast<const std::uint8_t*>(this)+0x10)==1;
}
namespace th20 {
std::uint32_t CardInf::requires_extra_sound_488880() {
    return (reinterpret_cast<CardInf*>(this)->spell_flags.bits>>7)&1u;
}
}
