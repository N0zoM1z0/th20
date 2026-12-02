#include "StoneYellowReimu2.hpp"
#include "Player.hpp"
#include "Bullet.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"
namespace th20 {
void StoneYellowReimu2Inf::update_unfocused_options(std::int32_t count) {
    for (std::int32_t index=0;index<count;++index) {
        const Vector3 position=player(0)->option(index)->previous_position_ref();
        if (yellow_reimu2_phase_animations[index]==0) {
            EffectParameters parameters;
            parameters.vector_00=player(0)->position_ref();
            yellow_reimu2_phase_animations[index].value=
                particle_effect_info_for_session_437520(0)->spawn_effect(8,parameters,nullptr).value;
            yellow_reimu2_phase_animations[index].set_scale(32.0f,1.0f);
        }
        yellow_reimu2_phase_animations[index].set_position_forward(position);
        if (cancel_delay!=0)
            --cancel_delay;
        if (cancel_delay==0)
            cancel_delay+=bullet_controller(0)->cancel_near_limited(position,2.0f,0,99999,0);
    }
    for (std::int32_t index=count;index<4;++index) {
        yellow_reimu2_phase_animations[index].retire();
        yellow_reimu2_damage_handles[index].retire();
    }
}
}
