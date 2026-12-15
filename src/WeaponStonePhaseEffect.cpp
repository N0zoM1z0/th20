#include "FloatConstants.hpp"
#include "WeaponStoneInfo.hpp"
#include "RenderMesh.hpp"
#include "DiagnosticAllocator.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include "ParticleEffectInfoLookup26.hpp"
#include "ItemResourceOwners.hpp"
#include "Player.hpp"
#include "PlayerRecord.hpp"
#include "Session.hpp"
#include "Weapon.hpp"
#include "Animation.hpp"
#include "Angle.hpp"

namespace th20 {
// MeshResourceAccess.cpp owns this specialization and its compiler profile.
extern template RenderMeshInf* DiagnosticAllocator::allocate_object<RenderMeshInf,int,int,int,int>(
    const char*,int,int,int,int);
extern std::int32_t weapon_stone_progress_animation_callback(SprtInf*);

void WeaponStoneInf::initialize_phase_effect() {
    const FVector* source_position;
    if (player_record(0)->main_stone_value()!=7)
        source_position=&player(0)->position_ref();
    else
        source_position=main_stone->phase_position();
    const FVector* selected_position=source_position;
    const FVector position=*selected_position;

    process_allocator->release_object(mesh);
    mesh=nullptr;
    mesh=process_allocator->allocate_object<RenderMeshInf,std::int32_t,std::int32_t,
        std::int32_t,std::int32_t>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponstone.cpp:652 RenderMeshInf",
            12,12,0,view_index);
    progress_mesh_timer=0;
    mesh->set_update_callback(weapon_stone_progress_animation_callback);

    {
        EffectParameters parameters;
        Angle angle(0.0f);
        parameters.position=position;
        parameters.enabled=player_record(0)->main_stone_value()!=7;
        parameters.angle_step=constants::pi/constants::twenty;
        parameters.color=0xffffc080u;
        for (std::int32_t index=0;index<24;++index) {
            parameters.angle=angle;
            particle_effect_info_for_session(0)->spawn_effect(6,parameters,nullptr);
            angle+=(constants::pi*constants::two)/constants::twenty_four;
        }

        parameters.angle_step=constants::negative_pi/constants::twenty;
        for (std::int32_t index=0;index<24;++index) {
            parameters.angle=angle;
            particle_effect_info_for_session(0)->spawn_effect(6,parameters,nullptr);
            angle-=(constants::pi*constants::two)/constants::twenty_four;
        }
    }
}
}
