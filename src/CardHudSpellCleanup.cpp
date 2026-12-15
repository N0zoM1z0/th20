// Finish the two HUD spell timer animations.
#include "CardFinish.hpp"
#include "HudGauge.hpp"
#include "Animation.hpp"
#include <array>
#include <cstdint>
namespace th20 {
void SprtInf::finish_stage() {
    this->activate_display(3);
}
void FrontInf::clear_spell_effects() {
    timer_digits[0]->finish_stage();
    timer_digits[1]->finish_stage();
}
// Deliver the event immediately, unlike interrupt(), which notifies the
// callback and leaves the event pending until the next update.
void SprtInf::activate_display(std::int32_t event) {
    base.pending_interrupt = event;
    update();
}
}
