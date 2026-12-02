#include "StoneYellowReimu2.hpp"
#include "Player.hpp"
#include "Session.hpp"
#include "PlayerRecord.hpp"
#include "Bullet.hpp"
#include "LaserParameters.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"
namespace th20 {

int StoneYellowReimu2Inf::update_phase() {
    if (timer_14.at_most(0)) {
        return 1;
    } else {
        player_record(0)->set_field_4c(
            (player_record(0)->clamped_field_50() * static_cast<std::int32_t>(timer_14)) /
            weapon_phase_duration());
        for (std::int32_t index=0;index<player_record(0)->available_option_count();++index) {
            Vector3 position=player(0)->option(index)->previous_position_ref();
            if (yellow_reimu2_phase_animations[index]==0) {
                EffectParameters parameters;
                parameters.vector_00=player(0)->position_ref();
                yellow_reimu2_phase_animations[index].value=
                    particle_effect_info_for_session_437520(0)->spawn_effect(8,parameters,nullptr).value;
                yellow_reimu2_phase_animations[index].set_scale(32.0f,1.0f);
            }
            yellow_reimu2_phase_animations[index].set_position_forward(position);
            auto predicate=[this](Vector3& hit_position) {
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
    timer_14--;
    return 0;
}
}
