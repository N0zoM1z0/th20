#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "PauseInf.hpp"

#include "ClockScalar.hpp"
#include "GameController.hpp"
#include "Graphics.hpp"
#include "InputState.hpp"
#include "CardFinish.hpp"
#include "Session.hpp"

namespace th20 {

extern InputButtonState* process_input_views[4];
extern std::int32_t achievement_stage_mode;

// This is the same guarded input dispatch used by the other menu tasks.
#define PAUSE_PRESSED(mask) \
    (!(((0 & 1) == 1) || !process_input_views[0]) ? process_input_views[0]->pressed_bits(mask) : 0)

} // namespace th20

using namespace th20;

std::int32_t PauseInf::update() {
    switch (mode) {
    case pause_mode::inactive:
        if (!session.demo_playing_value() && !(current_game_controller->game_flags.bits >> game_flag::pause_blocked_bit & 1u) &&
            achievement_stage_mode < 0 &&
            (PAUSE_PRESSED(0x100) || process_graphics.flags.device_recreated) &&
            current_game_controller->update_node_enabled() && current_game_controller->elapsed_frames() >= 30) {
            open_pause_menu();
        }
        if (achievement_stage_mode >= 0 && PAUSE_PRESSED(0x100)) {
            process_graphics.request_scene(scene::title);
            achievement_stage_mode = achievement_challenge::none;
            return chain_action::continue_chain;
        }
        break;
    case pause_mode::paused:
    case pause_mode::game_over:
    case pause_mode::clear_result:
        update_menu();
        break;
    }
    substate_timer++;
    mode_timer++;
    return chain_action::continue_chain;
}

namespace th20 {

#undef PAUSE_PRESSED

} // namespace th20

using namespace th20;

void PauseInf::change_substate(std::int32_t value) {
    substate = value;
    substate_timer = 0;
}

void PauseInf::change_mode(std::int32_t value) {
    previous_mode = mode;
    mode = value;
    substate = 0;
    substate_timer = 0;
    mode_timer = 0;
    menu_cursor.clear_exclusions();
}

void PauseInf::finish_result() {
    session.capture_load_time();
    cancel_animation_handle(secondary_animation);
    cancel_animation_handle(menu_animation);
    default_timer_clock.set(saved_game_speed);
}

namespace th20 {

std::int32_t GameInf::elapsed_frames() const {
    return frame_timer;
}

} // namespace th20
