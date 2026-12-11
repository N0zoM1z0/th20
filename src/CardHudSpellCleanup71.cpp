// Complete original 71B Card HUD two-animation closure, real 22B event bridge
// and the shared 34B Animation VM event/update method.
#include "NativeCardFinishViews.hpp"
#include "NativeCardHudAnimationView.hpp"
#include "Animation.hpp"
#include <array>
#include <cstdint>
namespace th20 {
void NativeHudAnimationView::finish_stage_488900() {
    reinterpret_cast<Animation*>(this)->activate_display(3);
}
void NativeCardHudView::clear_spell_effects_488ab0() {
    (*reinterpret_cast<std::array<NativeHudAnimationView*,2>*>(
        reinterpret_cast<std::uint8_t*>(this)+0x88))[0]->finish_stage_488900();
    (*reinterpret_cast<std::array<NativeHudAnimationView*,2>*>(
        reinterpret_cast<std::uint8_t*>(this)+0x88))[1]->finish_stage_488900();
}
// This is the immediate VM event path, unlike interrupt(), which also
// notifies the callback and leaves the event pending until an update.
void Animation::activate_display(std::int32_t event) {
    base.field_438 = event;
    update();
}
}
