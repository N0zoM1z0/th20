#include "Player.hpp"
#include "GameController.hpp"
#include "WeaponStoneInfo.hpp"
#include "HudGauge.hpp"
#include "SoundInf.hpp"
namespace th20 {
extern void* current_stage_clear;
std::int32_t PlayerShotController::update_frame() {
    {
        shot_flags.bits &= ~2u;
        if (!current_front->has_dialogue() &&
            !current_game_controller->primary_enemies_empty() &&
            !current_stage_clear &&
            !current_game_controller->stage_finish_requested() &&
            timer_12420.at_least(20) && context->player()->shot_enabled() &&
            !context->player()->movement_mode() &&
            !context->player()->collision_expansion_enabled()) {
            update();
        } else {
            timer_12400 = -1;
            timer_12410 = -1;
            field_12578 = 0;
            byte_1257c = 0;
            process_sound.cancel_effect(30);
            process_sound.cancel_effect(55);
        }
        context->weapon_stone_info()->update_shot_activity(timer_12400.equals(-1));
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
    field_12464 = count;
    set_options_rebuilt(0);
    timer_12420++;
    timer_12580++;
    return 0;
}
}
