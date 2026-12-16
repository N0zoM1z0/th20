#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "Player.hpp"
#include "GameController.hpp"
#include "WeaponStoneInfo.hpp"
#include "HudGauge.hpp"
#include "SoundInf.hpp"
namespace th20 {
extern void* current_stage_clear;
std::int32_t PlayerShotController::update_frame() {
    {
        shot_flags.bits &= ~shot_controller_flag::shot_input_this_frame;
        if (!current_front->has_dialogue() &&
            !current_game_controller->primary_enemies_empty() &&
            !current_stage_clear &&
            !current_game_controller->stage_finish_requested() &&
            startup_timer.at_least(20) && context->player()->shot_enabled() &&
            !context->player()->movement_mode() &&
            !context->player()->collision_expansion_enabled()) {
            update();
        } else {
            main_shot_timer = -1;
            secondary_shot_timer = -1;
            unread_shot_state = 0;
            unread_shot_byte = 0;
            process_sound.cancel_effect(sound_effect::shot_charge);
            process_sound.cancel_effect(sound_effect::shot_charge_loop);
        }
        context->weapon_stone_info()->update_shot_activity(main_shot_timer.equals(-1));
    }
    std::int32_t count = 0;
    {
        auto& list = active;
        auto iterator = list.begin();
        auto* end = list.end();
        for (; iterator.differs(end); iterator.advance()) {
            auto* link = iterator.get();
            link->node_access()->update();
            ++count;
        }
    }
    active_shot_count = count;
    set_options_rebuilt(0);
    startup_timer++;
    pattern_timer++;
    return 0;
}
}
