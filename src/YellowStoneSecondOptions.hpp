#pragma once

// Shared protocol for the two concrete Yellow second-variant weapons.
#if !defined(TH20_YELLOW_STONE_OWNER) || !defined(TH20_YELLOW_STONE_ANIMATIONS) || !defined(TH20_YELLOW_STONE_DAMAGE_HANDLES)
#error Define the concrete Yellow weapon owner and handle arrays before inclusion.
#endif

#include "Player.hpp"
#include "Bullet.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"
using namespace th20;
void TH20_YELLOW_STONE_OWNER::update_unfocused_options(std::int32_t count) {
    for (std::int32_t index=0;index<count;++index) {
        const Vector3 position=player(0)->option(index)->previous_position_ref();
        if (TH20_YELLOW_STONE_ANIMATIONS[index]==0) {
            EffectParameters parameters;
            parameters.vector_00=player(0)->position_ref();
            TH20_YELLOW_STONE_ANIMATIONS[index].value=
                particle_effect_info_for_session_437520(0)->spawn_effect(8,parameters,nullptr).value;
            TH20_YELLOW_STONE_ANIMATIONS[index].set_scale(32.0f,1.0f);
        }
        TH20_YELLOW_STONE_ANIMATIONS[index].set_position_forward(position);
        if (cancel_delay!=0)
            --cancel_delay;
        if (cancel_delay==0)
            cancel_delay+=bullet_controller(0)->cancel_near_limited(position,2.0f,0,99999,0);
    }
    for (std::int32_t index=count;index<4;++index) {
        TH20_YELLOW_STONE_ANIMATIONS[index].retire();
        TH20_YELLOW_STONE_DAMAGE_HANDLES[index].retire();
    }
}
