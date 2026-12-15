// Exact original CardInf start flag/record/HUD state chain. The real CardInf owner,
// borrowed HUD and record views retain their independently observed ABI.
#include "Card.hpp"
#include "ProgressProfile.hpp"
#include "Animation.hpp"
#include "NativeCardStartFlagsView.hpp"
#include "NativeCardFinishViews.hpp"
#include "NativeCardSpellViews.hpp"
#include "NativeCardHudAnimationView.hpp"
#include <array>
#include <cstdint>
namespace th20 {
// This 4-byte view mirrors exactly the native CardInf+0x78 bit9 field. C++
// bitfield assignment preserves the original 42-byte read-modify-write ABI.
struct NativeCardBit9Field {
    std::uint32_t lower_nine:9, bit9:1, upper:22;
};
static_assert(sizeof(NativeCardBit9Field)==4);
void NativeCardStartFlagsView::clear_capture_effect_flag_4888c0() {
    reinterpret_cast<CardInf*>(this)->spell_flags.bits &= ~0x80u;
}
void NativeCardStartFlagsView::set_spell_flag9_488960(std::uint32_t value) {
    reinterpret_cast<NativeCardBit9Field*>(
        reinterpret_cast<std::uint8_t*>(this)+0x78)->bit9=value;
}
void ProgressSpell::increment_attempt(std::int32_t kind) {
    if (attempts[kind] < 99999)
        ++attempts[kind];
}
void NativeHudAnimationView::start_stage_4888e0() {
    reinterpret_cast<SprtInf*>(this)->activate_display(2);
}
void NativeCardHudView::start_spell_effects_488a60() {
    (*reinterpret_cast<std::array<NativeHudAnimationView*,2>*>(
        reinterpret_cast<std::uint8_t*>(this)+0x88))[0]->start_stage_4888e0();
    (*reinterpret_cast<std::array<NativeHudAnimationView*,2>*>(
        reinterpret_cast<std::uint8_t*>(this)+0x88))[1]->start_stage_4888e0();
}
}
