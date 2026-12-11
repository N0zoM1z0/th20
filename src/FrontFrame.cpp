#include "HudGauge.hpp"
#include "NativeCardGlyphView.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "Session.hpp"
#include "EnemyController.hpp"
#include "Enemy.hpp"
#include "Player.hpp"
#include "Card.hpp"
#include "NativeCardTickViews.hpp"
#include "NativeCardHudAnimationView.hpp"
#include "NativeCardFinishViews.hpp"
#include "GameController.hpp"
#include "SoundInf.hpp"
#include "DialogueText.hpp"
#include "DiagnosticAllocator.hpp"
#include "MotionMath.hpp"
#include "CollisionGeometry.hpp"
#include "ScalarMath.hpp"
#include "Angle.hpp"

namespace th20 {
extern const float native_one, native_two, native_zero_56e0e8, native_pi, native_32;
extern const float native_card_y_edge_128_56cd98;
extern const float native_card_screen_height_448_56d7c0;
extern const float popup_half_width_56e050;
extern const float native_laser_weight_width_span_56fa30;
extern const float native_card_y_edge_96_56fe7c;
extern const float front_hide_y_56fb80, front_marker_radius_56fc04;
extern const float front_alpha_gain_570ae0;
extern const float front_fade_span_56fa28;
extern const float front_left_edge_56fa6c;
void __fastcall interrupt_animation_mode5(Animation* animation);
void __fastcall interrupt_animation_mode4(Animation* animation);
void __fastcall restart_hud_animation(Animation* animation);
void __fastcall cancel_animation_handle_mode2(const AnimationHandle& handle);
void __fastcall cancel_animation_handle_mode3(const AnimationHandle& handle);


std::int32_t FrontInf::update() {
    if (front_flags.fields.bit_8) timer_1a8++;
    if (front_flags.fields.field_11) {
        timer_1a8++;
        if (front_flags.fields.field_11==1 && timer_1a8.at_least(90)) {
            if (field_120>native_zero_56e0e8) {
                if (timer_1a8%4==0) process_sound.request_effect(0x27,0);
                field_120-=native_one;
                field_12c+=field_130;
            } else {
                if (timer_1a8!=90) process_sound.request_effect(0x2f,0);
                field_120=field_124;
                field_130=0;
                field_12c=field_128;
                front_flags.fields.field_11=2;
            }
        }
        if (timer_1a8.at_least(field_1b8)) {
            reset_transition();
            front_flags.fields.field_11=0;
        }
    }
    if (field_138!=0 && !handle_114.is_valid()) field_138=0;

    if (enemy_controller(0)!=nullptr && field_1c4>=0 &&
        enemy_controller(0)->selected(0)!=nullptr &&
        enemy_controller(0)->hud_disabled()==0 && has_dialogue()==0 &&
        current_game_controller->flag16_value()==0) {
        (*animations_88.slot(0))->set_flag0_recursively();
        (*animations_88.slot(1))->set_flag0_recursively();
        if (front_flags.fields.field_9==0) {
            if ((reinterpret_cast<NativeCardBit8GetterView*>(card(0))->flag8_value_4888a0()==0 &&
                 player(0)->position_ref().y<native_card_y_edge_128_56cd98) ||
                (reinterpret_cast<NativeCardBit8GetterView*>(card(0))->flag8_value_4888a0()!=0 &&
                 player(0)->position_ref().y>native_card_screen_height_448_56d7c0-native_card_y_edge_128_56cd98)) {
                front_flags.fields.field_9=1;
                interrupt_animation_mode5(*animations_88.slot(0));
                interrupt_animation_mode5(*animations_88.slot(1));
            }
        } else if (front_flags.fields.field_9==1) {
            if ((reinterpret_cast<NativeCardBit8GetterView*>(card(0))->flag8_value_4888a0()==0 &&
                 player(0)->position_ref().y<front_hide_y_56fb80) ||
                (reinterpret_cast<NativeCardBit8GetterView*>(card(0))->flag8_value_4888a0()!=0 &&
                 player(0)->position_ref().y>native_card_screen_height_448_56d7c0-front_hide_y_56fb80)) {
                interrupt_animation_mode4(*animations_88.slot(0));
                interrupt_animation_mode4(*animations_88.slot(1));
                front_flags.fields.field_9=0;
            }
        } else {
            if (card(0)->active()) {
                reinterpret_cast<NativeHudAnimationView*>(*animations_88.slot(0))->start_stage_4888e0();
                reinterpret_cast<NativeHudAnimationView*>(*animations_88.slot(1))->start_stage_4888e0();
            } else {
                reinterpret_cast<NativeHudAnimationView*>(*animations_88.slot(0))->finish_stage_488900();
                reinterpret_cast<NativeHudAnimationView*>(*animations_88.slot(1))->finish_stage_488900();
            }
            restart_hud_animation(*animations_88.slot(0));
            restart_hud_animation(*animations_88.slot(1));
            front_flags.fields.field_9=0;
        }
        if (field_1c4<field_1cc) {
            if (field_1c4<2) {
                (*animations_88.slot(0))->interrupt(9);
                (*animations_88.slot(1))->interrupt(9);
                process_sound.request_effect(0xc,0);
            } else if (field_1c4<5) {
                (*animations_88.slot(0))->interrupt(8);
                (*animations_88.slot(1))->interrupt(8);
                process_sound.request_effect(0xb,0);
            }
        } else if (field_1c4>field_1cc) {
            (*animations_88.slot(0))->interrupt(7);
            (*animations_88.slot(1))->interrupt(7);
        }
        if (field_1c4!=field_1cc) {
            (*animations_88.slot(0))->set_sprite_from_previous_file(field_1c4/10+0xef);
            (*animations_88.slot(1))->set_sprite_from_previous_file(field_1c4%10+0xef);
        }
        field_1cc=field_1c4;
    } else {
        (*animations_88.slot(0))->clear_flag0_recursively();
        (*animations_88.slot(1))->clear_flag0_recursively();
        front_flags.fields.field_9=2;
    }

    if (enemy_controller(0)!=nullptr && enemy_controller(0)->hud_disabled()==0) {
        Vector3 center, offset, rotated;
        for (std::int32_t i=0;i<2;++i) {
            Enemy* enemy=enemy_controller(0)->selected(i);
            if (enemy==nullptr) {
                boss_panels[i].field_00=0.0f;
                boss_panels[i].gauges[0].fraction=0.0f;
                boss_panels[i].gauges[1].fraction=0.0f;
                boss_panels[i].gauges[2].fraction=0.0f;
                boss_panels[i].gauges[3].fraction=0.0f;
                if (boss_panels[i].field_4c!=0) {
                    for (std::int32_t j=0;j<7;++j) boss_panels[i].handles[j].retire();
                    boss_panels[i].field_4c=0;
                }
                if (i==0) handle_cc.retire();
                continue;
            }
            if (!(static_cast<std::int32_t>(enemy->health_value()->get_health())<100000 &&
                  !enemy->hud_hidden() && !has_dialogue())) {
                if (boss_panels[i].field_4c!=0) {
                    for (std::int32_t j=0;j<7;++j) boss_panels[i].handles[j].retire();
                    boss_panels[i].field_4c=0;
                }
                continue;
            }
            EnemyHealth* health=enemy->health_value();
            boss_panels[i].field_08=static_cast<std::int32_t>(health->get_health());
            boss_panels[i].field_04=static_cast<float>(boss_panels[i].field_08)/static_cast<float>(health->initial_health_value());
            if (boss_panels[i].field_00<boss_panels[i].field_04)
                boss_panels[i].field_00+=0.025f;
            if (boss_panels[i].field_00>boss_panels[i].field_04)
                boss_panels[i].field_00=boss_panels[i].field_04;
            if (boss_panels[i].field_4c==0) {
                boss_panels[i].handles[0]=front_animation_file()->spawn("front",0x176,-1,nullptr);
                boss_panels[i].handles[1]=front_animation_file()->spawn("front",0x177,-1,nullptr);
                boss_panels[i].handles[2]=front_animation_file()->spawn("front",0x178,-1,nullptr);
                boss_panels[i].handles[3]=front_animation_file()->spawn("front",0x179,-1,nullptr);
                boss_panels[i].handles[4]=front_animation_file()->spawn("front",0x179,-1,nullptr);
                boss_panels[i].handles[5]=front_animation_file()->spawn("front",0x179,-1,nullptr);
                boss_panels[i].handles[6]=front_animation_file()->spawn("front",0x179,-1,nullptr);
                boss_panels[i].field_4c=1;
            }
            ensure_boss_profile_marker();
            Animation* animation=boss_panels[i].handles[0].resolve();
            animation->set_rotation_x_forward(-boss_panels[i].field_00*(native_pi*native_two));
            center=enemy->position_ref();
            center.x*=native_two;
            center.y*=native_two;
            animation->set_position(center);
            animation=boss_panels[i].handles[1].resolve();
            animation->set_position(center);
            animation=boss_panels[i].handles[2].resolve();
            animation->set_position(center);
            offset.x=0.0f;
            offset.y=front_marker_radius_56fc04*native_two;
            offset.z=0.0f;
            rotated.z=0.0f;
            for (std::int32_t j=0;j<4;++j) {
                animation=boss_panels[i].handles[j+3].resolve();
                if (boss_panels[i].gauges[j].fraction==native_zero_56e0e8 ||
                    boss_panels[i].gauges[j].fraction>=boss_panels[i].field_00) {
                    animation->clear_flag0_recursively();
                    continue;
                }
                animation->set_flag0_recursively();
                const float fraction=boss_panels[i].gauges[j].fraction;
                float angle=normalize_angle(-(native_pi*2.0f)/2.0f-
                    (native_pi*2.0f)*fraction);
                animation->set_rotation(angle);
                rotate_xy(rotated,offset,angle);
                rotated+=center;
                animation->set_position(rotated);
            }
            if (boss_panels[i].field_50!=0) {
                const Vector3& player_position=player(0)->position_ref();
                const Vector3& enemy_position=enemy_controller(0)->selected(i)->position_ref();
                if (native_card_y_edge_96_56fe7c*native_card_y_edge_96_56fe7c<=
                    geometry::squared_distance_xy(enemy_position,player_position)) {
                    for (std::int32_t j=0;j<7;++j) cancel_animation_handle_mode2(boss_panels[i].handles[j]);
                    boss_panels[i].field_50=0;
                }
            } else {
                const Vector3& player_position=player(0)->position_ref();
                const Vector3& enemy_position=enemy_controller(0)->selected(i)->position_ref();
                if (native_laser_weight_width_span_56fa30*native_laser_weight_width_span_56fa30>
                    geometry::squared_distance_xy(enemy_position,player_position)) {
                    for (std::int32_t j=0;j<7;++j) cancel_animation_handle_mode3(boss_panels[i].handles[j]);
                    boss_panels[i].field_50=1;
                }
            }
        }
    }
    for (std::int32_t i=0;i<10;++i) {
        if (i<field_180) {
            if (handles_d0[i]==0) handles_d0[i]=front_file->spawn("front",i+0x3a,-1,nullptr);
        } else {
            if (handles_d0[i]!=0) {
                cancel_animation_handle(handles_d0[i]);
                handles_d0[i]=0;
            }
        }
    }
    if (has_dialogue() && dialogue->update()) {
        process_allocator->release_object(dialogue);
        dialogue=nullptr;
    }
    if (enemy_controller(0)!=nullptr) {
        Enemy* enemy=enemy_controller(0)->selected(0);
        if (enemy!=nullptr && enemy->hud_flag5_clear() && enemy->hud_flag0_clear()) {
            Animation* animation=handle_90.resolve();
            animation->set_flag0_recursively();
            if (card(0)->active()) {
                if (front_flags.fields.field_1==0) {
                    if (enemy->health_value()->phase_health_value()<2000) {
                        animation->interrupt(7);front_flags.fields.field_1=1;
                    }
                } else if (front_flags.fields.field_1==1) {
                    if (enemy->health_value()->phase_health_value()<1000) {
                        animation->interrupt(8);front_flags.fields.field_1=2;
                    }
                } else if (front_flags.fields.field_1==2) {
                    if (enemy->health_value()->phase_health_value()<400) {
                        animation->interrupt(9);front_flags.fields.field_1=3;
                    }
                } else if (front_flags.fields.field_1==3) {
                    if (enemy->health_value()->phase_health_value()>400) {
                        animation->interrupt(10);front_flags.fields.field_1=0;
                    }
                }
            } else if (front_flags.fields.field_1==0) {
                if (enemy->health_value()->phase_health_value()<700) {
                    animation->interrupt(7);front_flags.fields.field_1=1;
                }
            } else if (front_flags.fields.field_1==1) {
                if (enemy->health_value()->phase_health_value()<400) {
                    animation->interrupt(8);front_flags.fields.field_1=2;
                }
            } else if (front_flags.fields.field_1==2) {
                if (enemy->health_value()->phase_health_value()<200) {
                    animation->interrupt(9);front_flags.fields.field_1=3;
                }
            } else if (front_flags.fields.field_1==3) {
                if (enemy->health_value()->phase_health_value()>200) {
                    animation->interrupt(10);front_flags.fields.field_1=0;
                }
            }
            animation->vector_5bc_ref().x=(enemy->position_ref().x+native_32+popup_half_width_56e050)*native_two;
            animation->vector_5bc_ref().y=960.0f;
            float distance=scalar_math::absolute(enemy->position_ref().x-player(0)->position_ref().x);
            if (static_cast<double>(distance)>=64.0) animation->set_alpha(255);
            else animation->set_alpha(static_cast<std::uint8_t>(static_cast<std::int32_t>(front_alpha_gain_570ae0*distance/front_fade_span_56fa28))+64);
            if (enemy->position_ref().x<front_left_edge_56fa6c || enemy->position_ref().x>popup_half_width_56e050)
                animation->set_alpha(0);
        } else {
            reinterpret_cast<NativeCardGlyphView*>(&handle_90)->hide_leading_450120();
        }
    }
    timer_140++;
    return 1;
}
}
