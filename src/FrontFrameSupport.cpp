#include "AnimationProtocol.hpp"
#include "GameplayProtocol.hpp"
#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "HudGauge.hpp"
#include "Animation.hpp"
#include "CardFinish.hpp"
#include "Enemy.hpp"
#include "EnemyController.hpp"
#include "EnemyHealth.hpp"
#include "GameController.hpp"
#include "DialogueText.hpp"

namespace th20 {

void FrontInf::reset_transition() {
    cancel_animation_handle(tally_animation);
    front_flags.fields.tally_state=hud_tally_state::counting;
    tally_timer=0;
}
SprtGroupInf* FrontInf::front_animation_file() { return front_file; }

} // namespace th20

using namespace th20;

std::uint32_t EnemyCtrlInf::hud_disabled() { return data.hud_flags.value&1u; }

namespace th20 {
std::uint32_t GameInf::pause_blocked() { return game_flags.bits>>game_flag::pause_blocked_bit&1u; }
} // namespace th20

using namespace th20;

bool EnemyInf::hud_hidden() {
    return ((state.flags.script_word>>enemy_script_flag::intangible_bit&1u)==0 && (state.flags.script_word&enemy_script_flag::hurtbox_disabled)==0 &&
            (state.flags.script_word>>enemy_script_flag::invincible_bit&1u)==0 && !state.invulnerable_timer.greater_than(0)) ? 0 : 1;
}

std::int32_t EnemyInf::is_tangible() { return (state.flags.script_word>>enemy_script_flag::intangible_bit&1u)==0 ? 1 : 0; }

std::int32_t EnemyInf::has_hurtbox() { return (state.flags.script_word&enemy_script_flag::hurtbox_disabled)==0 ? 1 : 0; }

namespace th20 {
std::int32_t EnemyHealth::initial_health_value() { return static_cast<std::int32_t>(initial_health); }
std::int32_t EnemyHealth::phase_health_value() { return static_cast<std::int32_t>(phase_health); }

void __fastcall interrupt_sprite_label4(SprtInf* animation) { animation->interrupt(4); }
void __fastcall restart_hud_animation(SprtInf* animation) {
    animation->activate_display(4);
}
void SprtInf::set_rotation_x(float angle) {
    base.rotation.x=angle;
    base.flags.state_flags|=anm_state_flag::rotation_dirty;
}
void SprtInf::set_rotation_x_forward(float angle) { set_rotation_x(angle); }
std::int32_t SprtGroupInf::apply_sprite_forward(SprtInf* animation,std::int32_t script) {
    return apply_sprite(animation,script);
}
void SprtInf::set_sprite_from_previous_file(std::int32_t script) {
    if (this->previous_file())
        this->previous_file()->apply_sprite_forward(this,script);
}
std::int32_t MsgInf::update() {
    if (execute_frame()) return 1;
    age++;
    return 0;
}
}
