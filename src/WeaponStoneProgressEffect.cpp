#include "FloatConstants.hpp"
#include "WeaponStoneInfo.hpp"
#include "RenderMesh.hpp"
#include "DiagnosticAllocator.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EffectParameters.hpp"
#include "ParticleEffectInfoLookup26.hpp"
#include "ItemResourceOwners.hpp"
#include "Player.hpp"
#include "SoundInf.hpp"
#include "Weapon.hpp"
#include "Animation.hpp"

namespace th20 {
// MeshResourceAccess.cpp owns this specialization and its compiler profile.
extern template RenderMeshInf* DiagnosticAllocator::allocate_object<RenderMeshInf,int,int,int,int>(
    const char*,int,int,int,int);

extern std::int32_t weapon_stone_progress_animation_callback(SprtInf*);

void WeaponStoneInf::initialize_progress_effect() {
    process_allocator->release_object(mesh);
    mesh=nullptr;
    mesh=process_allocator->allocate_object<RenderMeshInf,std::int32_t,std::int32_t,
        std::int32_t,std::int32_t>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\weaponstone.cpp:482 RenderMeshInf",
            12,12,0,view_index);
    progress_mesh_timer=0;
    mesh->set_update_callback(weapon_stone_progress_animation_callback);

    {
        EffectParameters parameters;
        Angle angle(0.0f);
        parameters.position=player(0)->position_ref();
        parameters.angle_step=constants::pi/constants::twenty;
        parameters.color=0xffffc080u;
        for (std::int32_t index=0;index<24;++index) {
            parameters.angle=angle;
            particle_effect_info_for_session(0)->spawn_effect(5,parameters,nullptr);
            angle+=(constants::pi*constants::two)/constants::twenty_four;
        }

        parameters.angle_step=constants::negative_pi/constants::twenty;
        for (std::int32_t index=0;index<24;++index) {
            parameters.angle=angle;
            particle_effect_info_for_session(0)->spawn_effect(5,parameters,nullptr);
            angle-=(constants::pi*constants::two)/constants::twenty_four;
        }
    }
}
}
