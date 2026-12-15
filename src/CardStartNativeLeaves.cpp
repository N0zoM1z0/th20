// Exact original CardInf start flag/record/HUD state chain. The real CardInf owner,
// borrowed HUD and record views retain their independently observed ABI.
#include "Card.hpp"
#include "HudGauge.hpp"
#include "ProgressProfile.hpp"
#include "Animation.hpp"
#include "NativeCardStartFlagsView.hpp"
#include "NativeCardFinishViews.hpp"
#include "NativeCardSpellViews.hpp"
#include "NativeCardHudAnimationView.hpp"
#include <array>
#include <cstdint>
namespace th20 {
void CardInf::clear_capture_effect_flag() {
    this->spell_flags.bits &= ~0x80u;
}
void CardInf::set_keep_stage_background(std::uint32_t value) {
    spell_flags.fields.keep_stage_background=value;
}
void ProgressSpell::increment_attempt(std::int32_t kind) {
    if (attempts[kind] < 99999)
        ++attempts[kind];
}
void SprtInf::start_stage() {
    this->activate_display(2);
}
void FrontInf::start_spell_effects() {
    (*reinterpret_cast<std::array<SprtInf*,2>*>(
        reinterpret_cast<std::uint8_t*>(this)+0x88))[0]->start_stage();
    (*reinterpret_cast<std::array<SprtInf*,2>*>(
        reinterpret_cast<std::uint8_t*>(this)+0x88))[1]->start_stage();
}
}
