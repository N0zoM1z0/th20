// Native particle-grid virtual update at 0x0045C360.
#include "NativeParticleGridGroup.hpp"
#include "NativeAnimationInterpolationConfig.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"
#include "NativeParticleSpawnFileView.hpp"
#include "NativeParticleAnimationAccess.hpp"
#include "GameRandom.hpp"
#include "MotionMath.hpp"
#include <cstdint>
namespace th20 {
extern GameRandom progress_random;
void normalize_vector3_45cf10(Vector3&,const Vector3&);

int NativeParticleGridGroup::update() {
    Vector3 position, gradient, tangent, velocity, basis;
    int processed = 0;
    int emission_index;
    int effect_index=0;
    Animation* child;
    Vector3 center=animation->vector_5bc_ref();
    extra_1920=center;
    extra_1914=center;
    extra_1908=center;
    polar(basis,animation->rotation_z_value(),300.0f);
    basis.z=0.0f;
    extra_1914+=basis;
    polar(basis,animation->rotation_z_value()+animation->variables().particle_grid_angle_offset,150.0f);
    basis.z=0.0f;
    extra_1908+=basis;
    if (timer_1930.changed()) {
        if (timer_1930.less_than(50)) {
            emission_index=timer_1930 * 4;
            // Physical original particle handle creation 1/4.
            {
                EffectInfo* effects = particle_effect_info_for_session_437520(effect_index);
                auto* file = reinterpret_cast<NativeParticleSpawnFileView*>(effects->animation_file(0));
                colors_08[emission_index+0]=file->spawn_45d210("effect",0x95,nullptr,0.0f,effect_index);
            }
            // Physical original particle handle creation 2/4.
            {
                EffectInfo* effects = particle_effect_info_for_session_437520(effect_index);
                auto* file = reinterpret_cast<NativeParticleSpawnFileView*>(effects->animation_file(0));
                colors_08[emission_index+1]=file->spawn_45d210("effect",0x95,nullptr,0.0f,effect_index);
            }
            // Physical original particle handle creation 3/4.
            {
                EffectInfo* effects = particle_effect_info_for_session_437520(effect_index);
                auto* file = reinterpret_cast<NativeParticleSpawnFileView*>(effects->animation_file(0));
                colors_08[emission_index+2]=file->spawn_45d210("effect",0x95,nullptr,0.0f,effect_index);
            }
            // Physical original particle handle creation 4/4.
            {
                EffectInfo* effects = particle_effect_info_for_session_437520(effect_index);
                auto* file = reinterpret_cast<NativeParticleSpawnFileView*>(effects->animation_file(0));
                colors_08[emission_index+3]=file->spawn_45d210("effect",0x96,nullptr,0.0f,effect_index);
            }
            union { std::uint32_t word; struct { std::uint8_t blue, green, red, alpha; }; } initial_color;
            initial_color.word = reinterpret_cast<NativeParticleAnimationAccess*>(animation)->color_ref_45d0e0();
            {
                child=colors_08[emission_index+0].resolve();
                if(child) {
                    child->set_packed_color(initial_color.word);
                    child->variables().particle_grid_count=animation->variables().particle_grid_count;
                }
            }
            {
                child=colors_08[emission_index+1].resolve();
                if(child) {
                    child->set_packed_color(initial_color.word);
                    child->variables().particle_grid_count=animation->variables().particle_grid_count;
                }
            }
            {
                child=colors_08[emission_index+2].resolve();
                if(child) {
                    child->set_packed_color(initial_color.word);
                    child->variables().particle_grid_count=animation->variables().particle_grid_count;
                }
            }
            // Original immutable native fourth-emitter color transform:
            // three low-order channels receive unsigned byte(300-channel).
            initial_color.red = static_cast<std::uint8_t>(300 - initial_color.red);
            initial_color.green = static_cast<std::uint8_t>(300 - initial_color.green);
            initial_color.blue = static_cast<std::uint8_t>(300 - initial_color.blue);
            {
                child=colors_08[emission_index+3].resolve();
                if(child) {
                    child->set_packed_color(initial_color.word);
                    child->variables().particle_grid_count=animation->variables().particle_grid_count;
                }
            }
        }
    }
    for (int index=0;index<200;++index) {
        child=colors_08[index].resolve();
        if (!child) continue;
        child->set_slowdown(animation->slowdown());
        if (stages_15e8[index]==0) {
            position=extra_1914;
            polar(basis,progress_random.radians(),
                  progress_random.unit()*150.0f);
            basis.z=0.0f;
            position+=basis;
            gradient=extra_1908;
            polar(basis,progress_random.radians(),
                  progress_random.unit()*50.0f);
            basis.z=0.0f;
            gradient+=basis;
            basis=gradient-position;
            normalize_vector3_45cf10(velocity,basis);
            basis=extra_1920-gradient;
            normalize_vector3_45cf10(tangent,basis);
            velocity+=tangent;
            normalize_to_length(velocity,velocity,
                progress_random.unit()*200.0f+
                200.0f);
            basis=gradient-position;
            normalize_to_length(tangent,basis,
                progress_random.unit()*100.0f+
                100.0f);
            reinterpret_cast<NativeAnimationInterpolationForwardView*>(child)->configure_45d150(
                static_cast<int>(animation->variables().particle_grid_count),position,tangent,gradient,velocity);
            positions_328[index]=gradient;
            vectors_c88[index]=velocity;
            stages_15e8[index]=1;
        } else {
            if (reinterpret_cast<NativeParticleAnimationAccess*>(child)->age_45d0a0()
                >= animation->variables().particle_grid_count+1 && stages_15e8[index]==1) {
                gradient=animation->vector_5bc_ref();
                polar(basis,progress_random.radians(),
                    progress_random.unit()*20.0f);
                basis.z=0.0f;
                gradient+=basis;
                polar(tangent,progress_random.radians(),
                    progress_random.unit()*20.0f);
                tangent.z=0.0f;
                reinterpret_cast<NativeAnimationInterpolationForwardView*>(child)->configure_45d150(
                    static_cast<int>(animation->variables().particle_grid_count),
                    positions_328[index],vectors_c88[index],gradient,tangent);
                stages_15e8[index]=2;
            }
        }
        ++processed;
    }
    if (!processed) return -1;
    timer_1930++;
    return 0;
}
}
