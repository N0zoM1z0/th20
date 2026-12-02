#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "WeaponStoneInfo.hpp"
#include "InputInf.hpp"
#include "GameController.hpp"
namespace th20 {
extern InputInf* process_input_inf;
extern InputButtonState* process_input_views[4];
std::int32_t PlayerShotController::update() {
    if (current_game_controller->flag_19_set()) return 0;
    const std::int32_t input_view=process_input_inf->for_view(player_index);
    if (((input_view<0 || process_input_views[input_view]==nullptr) ?
        0 : process_input_views[input_view]->replay_current_bits(1))!=0)
        flags_1255c.bits|=2;
    if (context->player()->state_value()==1) {
        if (shot_frame()<0) {
            if (((input_view<0 || process_input_views[input_view]==nullptr) ?
                0 : process_input_views[input_view]->replay_current_bits(1))!=0 &&
                ((flags_1255c.bits>>2)&1)==0) {
                if (timer_12410.less_than(0)) timer_12410=0;
                reset_timer_12400(0);
                goto advance_primary;
            }
        } else {
            // Activation joins the same primary-Timer stage as an active cycle.
advance_primary:
            if (timer_12400.changed())
                context->weapon_stone_info()->shoot(timer_12400,timer_12410,
                    context->player_record()->available_option_count());
            if (timer_12400.at_least(14)) {
                if (((input_view<0 || process_input_views[input_view]==nullptr) ?
                    0 : process_input_views[input_view]->replay_current_bits(1))!=0 &&
                    ((flags_1255c.bits>>2)&1)==0)
                    timer_12400-=14;
                else
                    timer_12400=-1;
            } else {
                timer_12400++;
            }
        }
        if (timer_12410.at_least(0)) {
            if (timer_12410.at_least(119)) {
                if (((input_view<0 || process_input_views[input_view]==nullptr) ?
                    0 : process_input_views[input_view]->replay_current_bits(1))!=0 &&
                    ((flags_1255c.bits>>2)&1)==0)
                    timer_12410-=119;
                else
                    timer_12410=-1;
            } else {
                timer_12410++;
            }
        }
    } else {
        field_12578=0;
        byte_1257c=0;
        timer_12400=-1;
    }
    return 0;
}
}
