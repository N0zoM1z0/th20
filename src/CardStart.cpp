// Small helpers used when a spell starts: flags, attempt counts and HUD.
#include "MenuProtocol.hpp"
#include "Card.hpp"
#include "HudGauge.hpp"
#include "ProgressProfile.hpp"
#include "Animation.hpp"
#include "CardFinish.hpp"
#include <array>
#include <cstdint>
namespace th20 {
void CardInf::clear_capture_effect_flag() {
    this->spell_flags.bits &= ~spell_flag::timed_out;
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
    timer_digits[0]->start_stage();
    timer_digits[1]->start_stage();
}
}
