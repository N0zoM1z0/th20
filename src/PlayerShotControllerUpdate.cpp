#include "GameplayProtocol.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "WeaponStoneInfo.hpp"
#include "InputInf.hpp"
#include "GameController.hpp"
namespace th20 {
extern InputInf* process_input_inf;
extern InputButtonState* process_input_views[4];
std::int32_t PlayerShotController::update() {
    if (current_game_controller->combat_frozen()) return 0;
    const std::int32_t input_view=process_input_inf->for_view(player_index);
    if (((input_view<0 || process_input_views[input_view]==nullptr) ?
        0 : process_input_views[input_view]->replay_current_bits(1))!=0)
        shot_flags.bits|=shot_controller_flag::shot_input_this_frame;
    if (context->player()->state_value()==player_state::normal) {
        if (shot_frame()<0) {
            if (((input_view<0 || process_input_views[input_view]==nullptr) ?
                0 : process_input_views[input_view]->replay_current_bits(1))!=0 &&
                ((shot_flags.bits>>shot_controller_flag::fire_repeat_blocked_bit)&1)==0) {
                if (secondary_shot_timer.less_than(0)) secondary_shot_timer=0;
                set_shot_frame(0);
                goto advance_primary;
            }
        } else {
            // Activation joins the same primary-Timer stage as an active cycle.
advance_primary:
            if (main_shot_timer.changed())
                context->weapon_stone_info()->shoot(main_shot_timer,secondary_shot_timer,
                    context->player_record()->available_option_count());
            if (main_shot_timer.at_least(14)) {
                if (((input_view<0 || process_input_views[input_view]==nullptr) ?
                    0 : process_input_views[input_view]->replay_current_bits(1))!=0 &&
                    ((shot_flags.bits>>shot_controller_flag::fire_repeat_blocked_bit)&1)==0)
                    main_shot_timer-=14;
                else
                    main_shot_timer=-1;
            } else {
                main_shot_timer++;
            }
        }
        if (secondary_shot_timer.at_least(0)) {
            if (secondary_shot_timer.at_least(119)) {
                if (((input_view<0 || process_input_views[input_view]==nullptr) ?
                    0 : process_input_views[input_view]->replay_current_bits(1))!=0 &&
                    ((shot_flags.bits>>shot_controller_flag::fire_repeat_blocked_bit)&1)==0)
                    secondary_shot_timer-=119;
                else
                    secondary_shot_timer=-1;
            } else {
                secondary_shot_timer++;
            }
        }
    } else {
        unread_shot_state=0;
        unread_shot_byte=0;
        main_shot_timer=-1;
    }
    return 0;
}
}
