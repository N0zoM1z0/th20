#include "HudGauge.hpp"
#include "Graphics.hpp"
#include "Player.hpp"
#include "Session.hpp"
#include "Card.hpp"
#include "TextLine.hpp"
#include "EnemyController.hpp"
#include "FrontInfDialogueCommand626.hpp"
#include "NativeParticleAnimationAccess.hpp"

namespace th20 {

std::uint32_t current_progress_threshold();
std::uint32_t __fastcall animation_draw_color(SprtInf* animation);

std::int32_t FrontInf::draw() {
    process_graphics.set_clip(4);
    player(0)->feedback_value()->draw();
    return 1;
}

std::int32_t FrontInf::draw_secondary() {
    if (spell_time_visible!=0) {
        FVector spell_position(224.0f,144.0f,0.0f);
        SprtInf* effect=spell_time_handle.resolve();
        if (card(0)==nullptr) {
            spell_time_visible=0;
            spell_time_handle.retire();
        } else if (effect==nullptr) {
            spell_time_visible=0;
        } else {
            current_ascii->set_alpha(reinterpret_cast<AnimationColorChannels&>(
                static_cast<NativeParticleAnimationAccess*>(effect)->color_ref()).alpha);
            current_ascii->set_layer(2);
            current_ascii->set_font(4);
            std::int32_t seconds=card(0)->last_frames_value()/60;
            if (seconds>=1000) seconds=999;
            current_ascii->render_format(spell_position,"%3d.",seconds);
            current_ascii->set_scale(0.6f,0.6f);
            spell_position.x+=44.0f;
            spell_position.y+=6.0f;
            current_ascii->render_format(spell_position,"%.2ds",card(0)->last_frames_value()%60*100/60);
            spell_position.x=224.0f;
            spell_position.y=160.0f;
            current_ascii->set_color(0xff808080);
            current_ascii->set_alpha(reinterpret_cast<AnimationColorChannels&>(
                static_cast<NativeParticleAnimationAccess*>(effect)->color_ref()).alpha);
            current_ascii->set_scale(1.0f,1.0f);
            std::int32_t saved_seconds,saved_hundredths;
            card(0)->decode_time(&saved_seconds,&saved_hundredths);
            current_ascii->render_format(spell_position,"%3d.",saved_seconds);
            current_ascii->set_scale(0.6f,0.6f);
            spell_position.x+=44.0f;
            spell_position.y+=6.0f;
            current_ascii->render_format(spell_position,"%.2ds",saved_hundredths);
            current_ascii->set_scale(1.0f,1.0f);
            current_ascii->set_alpha(255);
            current_ascii->set_font(0);
            current_ascii->set_layer(0);
            current_ascii->set_color(0xffffffff);
        }
    }

    current_ascii->set_font(10);
    current_ascii->set_color(0xff000000);
    current_ascii->set_shadow_color(0xffffffff);
    current_ascii->set_layer(3);
    FVector position(620.0f,42.0f,0.0f);
    current_ascii->set_color(0xff707070);
    current_ascii->set_shadow_color(0x80ffffff);
    current_ascii->set_alpha(reinterpret_cast<AnimationColorChannels&>(
        static_cast<NativeParticleAnimationAccess*>(*life_icons.slot(0))->color_ref()).alpha);
    current_ascii->set_shadow_alpha(reinterpret_cast<AnimationColorChannels&>(
        static_cast<NativeParticleAnimationAccess*>(*life_icons.slot(0))->color_ref()).alpha);
    const std::uint64_t saved_score=session.high_score_value();
    const std::int64_t saved_continues=session.high_score_continues_value();
    current_ascii->set_alignment(2,1);
    current_ascii->render_score(position,static_cast<std::int32_t>(saved_score),static_cast<std::int32_t>(saved_continues));
    position.y=64.0f;
    current_ascii->set_color(0xff001080);
    current_ascii->set_shadow_color(0xd0ffffff);
    current_ascii->set_alpha(reinterpret_cast<AnimationColorChannels&>(
        static_cast<NativeParticleAnimationAccess*>(*life_icons.slot(0))->color_ref()).alpha);
    current_ascii->set_shadow_alpha(reinterpret_cast<AnimationColorChannels&>(
        static_cast<NativeParticleAnimationAccess*>(*life_icons.slot(0))->color_ref()).alpha);
    current_ascii->render_score(position,static_cast<std::uint32_t>(displayed_score),session.clamped_continue_count());
    current_ascii->set_alignment(1,1);
    float shift;
    if (current_progress_threshold()>=100) shift=7.0f;
    else shift=0.0f;
    position=FVector{576.0f-shift,120.0f,0.0f};
    current_ascii->set_scale(0.6f,0.6f);
    current_ascii->set_color(0xff000000);
    current_ascii->set_shadow_color(0xffffffff);
    current_ascii->set_alpha(reinterpret_cast<AnimationColorChannels&>(
        static_cast<NativeParticleAnimationAccess*>(*life_icons.slot(0))->color_ref()).alpha);
    current_ascii->set_shadow_alpha(reinterpret_cast<AnimationColorChannels&>(
        static_cast<NativeParticleAnimationAccess*>(*life_icons.slot(0))->color_ref()).alpha);
    if (current_progress_threshold()<999999) {
        current_ascii->render_number(position,player_record(0)->clamped_life_pieces(),3,' ');
        position.x+=21.0f;
        current_ascii->render_number(position,"/",current_progress_threshold());
    } else {
        current_ascii->render_format(position,"-/-");
    }
    position=FVector(576.0f,158.0f,0.0f);
    current_ascii->set_alpha(reinterpret_cast<AnimationColorChannels&>(
        static_cast<NativeParticleAnimationAccess*>(*life_icons.slot(0))->color_ref()).alpha);
    current_ascii->set_shadow_alpha(reinterpret_cast<AnimationColorChannels&>(
        static_cast<NativeParticleAnimationAccess*>(*life_icons.slot(0))->color_ref()).alpha);
    current_ascii->set_scale(0.6f,0.6f);
    current_ascii->render_number(position,player_record(0)->clamped_bomb_pieces(),3,' ');
    position.x+=21.0f;
    current_ascii->render_number(position,"/",3);
    current_ascii->set_scale(1.0f,1.0f);
    position=FVector(540.0f,182.0f,0.0f);
    current_ascii->set_color(0xff800000);
    current_ascii->set_shadow_color(0x80ffd0d0);
    current_ascii->set_alpha(reinterpret_cast<AnimationColorChannels&>(
        static_cast<NativeParticleAnimationAccess*>(*life_icons.slot(0))->color_ref()).alpha);
    current_ascii->set_shadow_alpha(reinterpret_cast<AnimationColorChannels&>(
        static_cast<NativeParticleAnimationAccess*>(*life_icons.slot(0))->color_ref()).alpha);
    current_ascii->render_number(position,player_record(0)->available_option_count(),".");
    current_ascii->set_scale(0.6f,0.6f);
    position.x+=20.0f;
    position.y+=7.0f;
    current_ascii->render_number(position,
        player_record(0)->clamped_option_units()%player_record(0)->starting_power()*100/player_record(0)->starting_power(),2,'0');
    current_ascii->set_scale(1.0f,1.0f);
    position.y-=7.0f;
    position.x+=14.0f;
    current_ascii->render_number(position,"/",player_record(0)->clamped_option_cap()/player_record(0)->starting_power(),".");
    position.x+=32.0f;
    position.y+=7.0f;
    current_ascii->set_scale(0.6f,0.6f);
    current_ascii->render_text(position,"00");
    current_ascii->set_scale(1.0f,1.0f);
    current_ascii->set_alignment(2,1);
    current_ascii->set_color(0xff701070);
    current_ascii->set_shadow_color(0x80f0c0f0);
    current_ascii->set_alpha(reinterpret_cast<AnimationColorChannels&>(
        static_cast<NativeParticleAnimationAccess*>(*life_icons.slot(0))->color_ref()).alpha);
    current_ascii->set_shadow_alpha(reinterpret_cast<AnimationColorChannels&>(
        static_cast<NativeParticleAnimationAccess*>(*life_icons.slot(0))->color_ref()).alpha);
    position=FVector(608.0f,204.0f,0.0f);
    current_ascii->render_number(position,player_record(0)->clamped_point_value_bonus()/player_record(0)->clamped_point_value_bonus_scale(),".");
    current_ascii->set_scale(0.6f,0.6f);
    position.x+=12.0f;
    position.y+=7.0f;
    current_ascii->render_number(position,
        player_record(0)->clamped_point_value_bonus()%player_record(0)->clamped_point_value_bonus_scale()*100/player_record(0)->clamped_point_value_bonus_scale(),2,'0');
    current_ascii->set_scale(1.0f,1.0f);
    position.y-=7.0f;
    position.x+=14.0f;
    current_ascii->set_alignment(1,1);
    current_ascii->set_scale(1.0f,1.0f);
    current_ascii->set_color(0xffffffff);
    current_ascii->set_shadow_color(0xff000000);
    current_ascii->set_alpha(255);
    current_ascii->set_font(0);
    current_ascii->set_layer(0);

    if (enemy_controller(0)!=nullptr && timer_seconds>=0 &&
        enemy_controller(0)->selected(0)!=nullptr && enemy_controller(0)->hud_disabled()==0 &&
        has_dialogue()==0 && current_pause->hud_hidden_value()==0 &&
        current_game_controller->flag16_value()==0) {
        FVector timer_position((*timer_digits.slot(0))->position_ref().x+16.0f,
                               (*timer_digits.slot(0))->position_ref().y-7.0f,0.0f);
        current_ascii->set_color(animation_draw_color(*timer_digits.slot(0)));
        current_ascii->set_font(4);
        current_ascii->set_layer(2);
        current_ascii->render_format(timer_position,".");
        timer_position.x+=8.0f;
        timer_position.y+=6.0f;
        current_ascii->set_scale(0.6f,0.6f);
        current_ascii->render_format(timer_position,"%.2d",timer_hundredths);
        current_ascii->set_scale(1.0f,1.0f);
        current_ascii->set_color(0xffffffff);
        current_ascii->set_layer(0);
        current_ascii->set_font(0);
    }
    return 1;
}

}
