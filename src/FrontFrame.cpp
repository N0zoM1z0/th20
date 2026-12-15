#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "FloatConstants.hpp"
#include "HudGauge.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "Session.hpp"
#include "EnemyController.hpp"
#include "Enemy.hpp"
#include "Player.hpp"
#include "Card.hpp"
#include "CardTick.hpp"
#include <cstdint>
#include "CardFinish.hpp"
#include "GameController.hpp"
#include "SoundInf.hpp"
#include "DialogueText.hpp"
#include "DiagnosticAllocator.hpp"
#include "MotionMath.hpp"
#include "CollisionGeometry.hpp"
#include "ScalarMath.hpp"
#include "Angle.hpp"

namespace th20 {
void __fastcall interrupt_animation_mode5(SprtInf* animation);
void __fastcall interrupt_animation_mode4(SprtInf* animation);
void __fastcall restart_hud_animation(SprtInf* animation);
void __fastcall cancel_animation_handle_mode2(const SprtID& handle);
void __fastcall cancel_animation_handle_mode3(const SprtID& handle);


std::int32_t FrontInf::update() {
    if (front_flags.fields.tally_timer_running) tally_timer++;
    if (front_flags.fields.tally_state) {
        tally_timer++;
        if (front_flags.fields.tally_state==hud_tally_state::counting && tally_timer.at_least(90)) {
            if (tally_countdown>constants::zero) {
                if (tally_timer%4==0) process_sound.request_effect(sound_effect::bonus_tally_tick,0);
                tally_countdown-=constants::one;
                tally_total+=tally_step;
            } else {
                if (tally_timer!=90) process_sound.request_effect(sound_effect::bonus_tally_finish,0);
                tally_countdown=tally_countdown_end;
                tally_step=0;
                tally_total=tally_total_end;
                front_flags.fields.tally_state=hud_tally_state::finished;
            }
        }
        if (tally_timer.at_least(tally_duration)) {
            reset_transition();
            front_flags.fields.tally_state=hud_tally_state::idle;
        }
    }
    if (spell_time_visible!=0 && !spell_time_handle.is_valid()) spell_time_visible=0;

    if (enemy_controller(0)!=nullptr && timer_seconds>=0 &&
        enemy_controller(0)->selected(0)!=nullptr &&
        enemy_controller(0)->hud_disabled()==0 && has_dialogue()==0 &&
        current_game_controller->pause_blocked()==0) {
        (timer_digits[0])->enable_drawing_recursively();
        (timer_digits[1])->enable_drawing_recursively();
        if (front_flags.fields.timer_digits_state==hud_timer_digits_state::shown) {
            if ((card(0)->info_at_bottom()==0 &&
                 player(0)->position_ref().y<constants::one_hundred_twenty_eight) ||
                (card(0)->info_at_bottom()!=0 &&
                 player(0)->position_ref().y>constants::four_hundred_forty_eight-constants::one_hundred_twenty_eight)) {
                front_flags.fields.timer_digits_state=hud_timer_digits_state::near_player;
                interrupt_animation_mode5(timer_digits[0]);
                interrupt_animation_mode5(timer_digits[1]);
            }
        } else if (front_flags.fields.timer_digits_state==hud_timer_digits_state::near_player) {
            if ((card(0)->info_at_bottom()==0 &&
                 player(0)->position_ref().y<constants::one_hundred_sixty) ||
                (card(0)->info_at_bottom()!=0 &&
                 player(0)->position_ref().y>constants::four_hundred_forty_eight-constants::one_hundred_sixty)) {
                interrupt_animation_mode4(timer_digits[0]);
                interrupt_animation_mode4(timer_digits[1]);
                front_flags.fields.timer_digits_state=hud_timer_digits_state::shown;
            }
        } else {
            if (card(0)->active()) {
                (timer_digits[0])->start_stage();
                (timer_digits[1])->start_stage();
            } else {
                (timer_digits[0])->finish_stage();
                (timer_digits[1])->finish_stage();
            }
            restart_hud_animation(timer_digits[0]);
            restart_hud_animation(timer_digits[1]);
            front_flags.fields.timer_digits_state=hud_timer_digits_state::shown;
        }
        if (timer_seconds<shown_timer_seconds) {
            if (timer_seconds<2) {
                (timer_digits[0])->interrupt(9);
                (timer_digits[1])->interrupt(9);
                process_sound.request_effect(sound_effect::timer_countdown_final,0);
            } else if (timer_seconds<5) {
                (timer_digits[0])->interrupt(8);
                (timer_digits[1])->interrupt(8);
                process_sound.request_effect(sound_effect::timer_countdown,0);
            }
        } else if (timer_seconds>shown_timer_seconds) {
            (timer_digits[0])->interrupt(7);
            (timer_digits[1])->interrupt(7);
        }
        if (timer_seconds!=shown_timer_seconds) {
            (timer_digits[0])->set_sprite_from_previous_file(timer_seconds/10+0xef);
            (timer_digits[1])->set_sprite_from_previous_file(timer_seconds%10+0xef);
        }
        shown_timer_seconds=timer_seconds;
    } else {
        (timer_digits[0])->disable_drawing_recursively();
        (timer_digits[1])->disable_drawing_recursively();
        front_flags.fields.timer_digits_state=hud_timer_digits_state::hidden;
    }

    if (enemy_controller(0)!=nullptr && enemy_controller(0)->hud_disabled()==0) {
        FVector center, offset, rotated;
        for (std::int32_t i=0;i<2;++i) {
            EnemyInf* enemy=enemy_controller(0)->selected(i);
            if (enemy==nullptr) {
                boss_panels[i].displayed_health=0.0f;
                boss_panels[i].gauges[0].fraction=0.0f;
                boss_panels[i].gauges[1].fraction=0.0f;
                boss_panels[i].gauges[2].fraction=0.0f;
                boss_panels[i].gauges[3].fraction=0.0f;
                if (boss_panels[i].handles_spawned!=0) {
                    for (std::int32_t j=0;j<7;++j) boss_panels[i].handles[j].retire();
                    boss_panels[i].handles_spawned=0;
                }
                if (i==0) boss_profile_marker.retire();
                continue;
            }
            if (!(static_cast<std::int32_t>(enemy->health_value()->get_health())<100000 &&
                  !enemy->hud_hidden() && !has_dialogue())) {
                if (boss_panels[i].handles_spawned!=0) {
                    for (std::int32_t j=0;j<7;++j) boss_panels[i].handles[j].retire();
                    boss_panels[i].handles_spawned=0;
                }
                continue;
            }
            EnemyHealth* health=enemy->health_value();
            boss_panels[i].health=static_cast<std::int32_t>(health->get_health());
            boss_panels[i].health_fraction=static_cast<float>(boss_panels[i].health)/static_cast<float>(health->initial_health_value());
            if (boss_panels[i].displayed_health<boss_panels[i].health_fraction)
                boss_panels[i].displayed_health+=0.025f;
            if (boss_panels[i].displayed_health>boss_panels[i].health_fraction)
                boss_panels[i].displayed_health=boss_panels[i].health_fraction;
            if (boss_panels[i].handles_spawned==0) {
                boss_panels[i].handles[0]=front_animation_file()->spawn("front",0x176,-1,nullptr);
                boss_panels[i].handles[1]=front_animation_file()->spawn("front",0x177,-1,nullptr);
                boss_panels[i].handles[2]=front_animation_file()->spawn("front",0x178,-1,nullptr);
                boss_panels[i].handles[3]=front_animation_file()->spawn("front",0x179,-1,nullptr);
                boss_panels[i].handles[4]=front_animation_file()->spawn("front",0x179,-1,nullptr);
                boss_panels[i].handles[5]=front_animation_file()->spawn("front",0x179,-1,nullptr);
                boss_panels[i].handles[6]=front_animation_file()->spawn("front",0x179,-1,nullptr);
                boss_panels[i].handles_spawned=1;
            }
            ensure_boss_profile_marker();
            SprtInf* animation=boss_panels[i].handles[0].resolve();
            animation->set_rotation_x_forward(-boss_panels[i].displayed_health*(constants::pi*constants::two));
            center=enemy->position_ref();
            center.x*=constants::two;
            center.y*=constants::two;
            animation->set_position(center);
            animation=boss_panels[i].handles[1].resolve();
            animation->set_position(center);
            animation=boss_panels[i].handles[2].resolve();
            animation->set_position(center);
            offset.x=0.0f;
            offset.y=constants::fifty_six*constants::two;
            offset.z=0.0f;
            rotated.z=0.0f;
            for (std::int32_t j=0;j<4;++j) {
                animation=boss_panels[i].handles[j+3].resolve();
                if (boss_panels[i].gauges[j].fraction==constants::zero ||
                    boss_panels[i].gauges[j].fraction>=boss_panels[i].displayed_health) {
                    animation->disable_drawing_recursively();
                    continue;
                }
                animation->enable_drawing_recursively();
                const float fraction=boss_panels[i].gauges[j].fraction;
                float angle=normalize_angle(-(constants::pi*2.0f)/2.0f-
                    (constants::pi*2.0f)*fraction);
                animation->set_rotation(angle);
                rotate_xy(rotated,offset,angle);
                rotated+=center;
                animation->set_position(rotated);
            }
            if (boss_panels[i].faded_near_player!=0) {
                const FVector& player_position=player(0)->position_ref();
                const FVector& enemy_position=enemy_controller(0)->selected(i)->position_ref();
                if (constants::ninety_six*constants::ninety_six<=
                    geometry::squared_distance_xy(enemy_position,player_position)) {
                    for (std::int32_t j=0;j<7;++j) cancel_animation_handle_mode2(boss_panels[i].handles[j]);
                    boss_panels[i].faded_near_player=0;
                }
            } else {
                const FVector& player_position=player(0)->position_ref();
                const FVector& enemy_position=enemy_controller(0)->selected(i)->position_ref();
                if (constants::eighty*constants::eighty>
                    geometry::squared_distance_xy(enemy_position,player_position)) {
                    for (std::int32_t j=0;j<7;++j) cancel_animation_handle_mode3(boss_panels[i].handles[j]);
                    boss_panels[i].faded_near_player=1;
                }
            }
        }
    }
    for (std::int32_t i=0;i<10;++i) {
        if (i<boss_icon_count) {
            if (boss_icon_handles[i]==0) boss_icon_handles[i]=front_file->spawn("front",i+0x3a,-1,nullptr);
        } else {
            if (boss_icon_handles[i]!=0) {
                cancel_animation_handle(boss_icon_handles[i]);
                boss_icon_handles[i]=0;
            }
        }
    }
    if (has_dialogue() && dialogue->update()) {
        process_allocator->release_object(dialogue);
        dialogue=nullptr;
    }
    if (enemy_controller(0)!=nullptr) {
        EnemyInf* enemy=enemy_controller(0)->selected(0);
        if (enemy!=nullptr && enemy->is_tangible() && enemy->has_hurtbox()) {
            SprtInf* animation=enemy_marker_handle.resolve();
            animation->enable_drawing_recursively();
            if (card(0)->active()) {
                if (front_flags.fields.enemy_marker_level==0) {
                    if (enemy->health_value()->phase_health_value()<2000) {
                        animation->interrupt(7);front_flags.fields.enemy_marker_level=1;
                    }
                } else if (front_flags.fields.enemy_marker_level==1) {
                    if (enemy->health_value()->phase_health_value()<1000) {
                        animation->interrupt(8);front_flags.fields.enemy_marker_level=2;
                    }
                } else if (front_flags.fields.enemy_marker_level==2) {
                    if (enemy->health_value()->phase_health_value()<400) {
                        animation->interrupt(9);front_flags.fields.enemy_marker_level=3;
                    }
                } else if (front_flags.fields.enemy_marker_level==3) {
                    if (enemy->health_value()->phase_health_value()>400) {
                        animation->interrupt(10);front_flags.fields.enemy_marker_level=0;
                    }
                }
            } else if (front_flags.fields.enemy_marker_level==0) {
                if (enemy->health_value()->phase_health_value()<700) {
                    animation->interrupt(7);front_flags.fields.enemy_marker_level=1;
                }
            } else if (front_flags.fields.enemy_marker_level==1) {
                if (enemy->health_value()->phase_health_value()<400) {
                    animation->interrupt(8);front_flags.fields.enemy_marker_level=2;
                }
            } else if (front_flags.fields.enemy_marker_level==2) {
                if (enemy->health_value()->phase_health_value()<200) {
                    animation->interrupt(9);front_flags.fields.enemy_marker_level=3;
                }
            } else if (front_flags.fields.enemy_marker_level==3) {
                if (enemy->health_value()->phase_health_value()>200) {
                    animation->interrupt(10);front_flags.fields.enemy_marker_level=0;
                }
            }
            animation->entity_position_ref().x=(enemy->position_ref().x+constants::thirty_two+constants::one_hundred_ninety_two)*constants::two;
            animation->entity_position_ref().y=960.0f;
            float distance=scalar_math::absolute(enemy->position_ref().x-player(0)->position_ref().x);
            if (static_cast<double>(distance)>=64.0) animation->set_alpha(255);
            else animation->set_alpha(static_cast<std::uint8_t>(static_cast<std::int32_t>(constants::one_hundred_ninety_one*distance/constants::sixty_four))+64);
            if (enemy->position_ref().x<constants::negative_half_playfield_width || enemy->position_ref().x>constants::one_hundred_ninety_two)
                animation->set_alpha(0);
        } else {
            enemy_marker_handle.disable_drawing_recursively();
        }
    }
    stage_timer++;
    return 1;
}
}
