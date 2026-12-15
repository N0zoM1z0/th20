// Complete original 71B CardInf HUD two-animation closure, real 22B event bridge
// and the shared 34B SprtInf VM event/update method.
#include "NativeCardFinishViews.hpp"
#include "HudGauge.hpp"
#include "NativeCardHudAnimationView.hpp"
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
// This is the immediate VM event path, unlike interrupt(), which also
// notifies the callback and leaves the event pending until an update.
void SprtInf::activate_display(std::int32_t event) {
    base.pending_interrupt = event;
    update();
}
}
