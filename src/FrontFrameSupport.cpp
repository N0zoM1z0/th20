#include "HudGauge.hpp"
#include "Animation.hpp"
#include "NativeAnimationLegacyFileView.hpp"
#include "NativeCardFinishViews.hpp"
#include "Enemy.hpp"
#include "EnemyController.hpp"
#include "EnemyHealth.hpp"
#include "GameController.hpp"
#include "DialogueText.hpp"

namespace th20 {

void FrontInf::reset_transition() {
    cancel_animation_handle(handle_118);
    front_flags.fields.field_11=1;
    timer_1a8=0;
}
AnimationFile* FrontInf::front_animation_file() { return front_file; }

} // namespace th20

using namespace th20;

std::uint32_t EnemyCtrlInf::hud_disabled() { return data.field_84.value&1u; }

namespace th20 {
std::uint32_t GameController::flag16_value() { return game_flags.bits>>16&1u; }
} // namespace th20

using namespace th20;

bool EnemyInf::hud_hidden() {
    return ((state.flags.word_00>>5&1u)==0 && (state.flags.word_00&1u)==0 &&
            (state.flags.word_00>>4&1u)==0 && !state.timer_288.greater_than(0)) ? 0 : 1;
}

std::int32_t EnemyInf::hud_flag5_clear() { return (state.flags.word_00>>5&1u)==0 ? 1 : 0; }

std::int32_t EnemyInf::hud_flag0_clear() { return (state.flags.word_00&1u)==0 ? 1 : 0; }

namespace th20 {
std::int32_t EnemyHealth::initial_health_value() { return static_cast<std::int32_t>(field_04); }
std::int32_t EnemyHealth::phase_health_value() { return static_cast<std::int32_t>(phase_health); }

void __fastcall interrupt_animation_mode4(Animation* animation) { animation->interrupt(4); }
void __fastcall restart_hud_animation(Animation* animation) {
    animation->activate_display(4);
}
void Animation::set_rotation_x(float angle) {
    base.vector_38.x=angle;
    base.flags.word_04|=2u;
}
void Animation::set_rotation_x_forward(float angle) { set_rotation_x(angle); }
std::int32_t AnimationFile::apply_sprite_forward(Animation* animation,std::int32_t script) {
    return apply_sprite(animation,script);
}
void Animation::set_sprite_from_previous_file(std::int32_t script) {
    if (static_cast<NativeAnimationLegacyFileView*>(this)->previous_file_437470())
        static_cast<NativeAnimationLegacyFileView*>(this)->previous_file_437470()->apply_sprite_forward(this,script);
}
std::int32_t Dialogue::update() {
    if (execute_frame()) return 1;
    timer_04++;
    return 0;
}
}
