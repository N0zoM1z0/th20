#pragma once

// Shared protocol for the two concrete Yellow second-variant weapons.
#if !defined(TH20_YELLOW_STONE_OWNER) || !defined(TH20_YELLOW_STONE_ANIMATIONS)
#error Define the concrete Yellow weapon owner and handle arrays before inclusion.
#endif

#include "Player.hpp"
#include "Session.hpp"
#include "PlayerRecord.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"
using namespace th20;

int TH20_YELLOW_STONE_OWNER::OnStoneAttack() {
    if (phase_timer.at_most(0)) {
        return 1;
    } else {
        player_record(0)->set_weapon_gauge(
            (player_record(0)->clamped_weapon_gauge_max() * static_cast<std::int32_t>(phase_timer)) /
            weapon_phase_duration());
        for (std::int32_t index=0;index<player_record(0)->available_option_count();++index) {
            FVector position=player(0)->option(index)->previous_position_ref();
            if (TH20_YELLOW_STONE_ANIMATIONS[index]==0) {
                EffectParameters parameters;
                parameters.position=player(0)->position_ref();
                TH20_YELLOW_STONE_ANIMATIONS[index].value=
                    particle_effect_info_for_session(0)->spawn_effect(8,parameters,nullptr).value;
                TH20_YELLOW_STONE_ANIMATIONS[index].set_scale(32.0f,1.0f);
            }
            TH20_YELLOW_STONE_ANIMATIONS[index].set_position_forward(position);
            auto predicate=[this](FVector& hit_position) {
                player(0)->shot_controller()->fire_at_position(stone_id*20+15,0,0,hit_position);
                return 1;
            };
            if (cancel_delay!=0)
                --cancel_delay;
            if (cancel_delay==0) {
                cancel_delay+=bullet_controller(0)->cancel_near_if(
                    position,8.0f,predicate);
                cancel_delay<<=1;
                laser_controller(0)->cancel_near(position,8.0f,0,1);
            }
        }
    }
    phase_timer--;
    return 0;
}
