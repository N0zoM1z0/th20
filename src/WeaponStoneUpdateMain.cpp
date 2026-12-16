#include "GameplayProtocol.hpp"
#include "SystemProtocol.hpp"
#include "WeaponStoneInfo.hpp"
#include "GameController.hpp"
#include "HudGauge.hpp"
#include "Player.hpp"
#include "AnimationFile.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "Identifier32.hpp"
#include "Weapon.hpp"
#include "Bullet.hpp"
#include "BulletCollisionHandle.hpp"
#include "LaserParameters.hpp"

namespace th20 {
extern GameInf* current_game_controller;

std::int32_t WeaponStoneInf::update_main() {
    if (current_game_controller!=nullptr &&
        current_game_controller->stage_clearing()!=0 && phase!=stone_phase::charging) {
        aura.interrupt(1);
        aura=0u;
        phase=stone_phase::charging;
        main_stone->end_phase();
    }

    if (current_game_controller!=nullptr &&
        current_game_controller->update_node_enabled()!=0 &&
        current_front!=nullptr && current_front->has_dialogue()==0) {
        bool allow_cancellation = (player_record(0)->main_stone_value()==5 ||
            player_record(0)->main_stone_value()==7) ? false : true;
        if (phase==stone_phase::guard_broken) {
            if (main_stone->end_phase()==0) {
                radius=128.0f;
                if (allow_cancellation) bullet_cancel_timer=60;
                goto phase_complete;
            }
            phase=stone_phase::active;
        }

        if (phase==stone_phase::active) {
            if (!bullet_animation_handle_valid(aura)) {
                aura=animation_file->spawn(
                    "aura",0x1d,player(0)->position_ref(),0.0f,-1,nullptr);
            }
            aura.set_position_forward(player(0)->position_ref());

            if (main_stone->OnStoneAttack()!=0) {
                main_stone->end_phase();
                if (player_record(0)->main_stone_value()==6)
                    allow_cancellation=false;
                if (allow_cancellation) bullet_cancel_timer=4;
                radius=24.0f;

            phase_complete:

                aura.interrupt(1);
                aura=0u;
                phase=stone_phase::charging;
                initialize_phase_effect();
                player_record(0)->set_weapon_gauge(0);
            }
        }

        if (bullet_cancel_timer.greater_than(0) && allow_cancellation) {
            bullet_controller(0)->cancel_near_limited(
                player(0)->position_ref(),radius,0,99999,0);
            laser_controller(0)->cancel_near(player(0)->position_ref(),radius,0,1);
            bullet_cancel_timer--;
        }

        main_stone->CalcMain();
        focused_stone->update_focused();
        unfocused_stone->update_unfocused();
        passive_stone->CalcSub();
        active_frames++;
    } else if (current_front!=nullptr && current_front->has_dialogue()!=0) {
        aura.retire();
        main_stone->cancel_phase();
    }
    return chain_action::continue_chain;
}
}
