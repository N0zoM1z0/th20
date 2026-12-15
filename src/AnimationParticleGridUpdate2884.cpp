// Native particle-grid virtual update at 0x0045C360.
#include "NativeParticleGridGroup.hpp"
#include "NativeAnimationInterpolationConfig.hpp"
#include "Animation.hpp"
#include "AnimationFile.hpp"
#include "ItemResourceOwners.hpp"
#include "ParticleEffectInfoLookup26.hpp"
#include "NativeAnimationFileLoadView.hpp"
#include "NativeParticleAnimationAccess.hpp"
#include "GameRandom.hpp"
#include "MotionMath.hpp"
#include <cstdint>
namespace th20 {
extern GameRandom progress_random;
void normalize_vector3(FVector&,const FVector&);

int EffectChargePointInf::update() {
    FVector position, gradient, tangent, velocity, basis;
    int processed = 0;
    int emission_index;
    int effect_index=0;
    SprtInf* child;
    FVector center=animation->entity_position_ref();
    origin=center;
    emitter_center=center;
    waypoint_center=center;
    polar(basis,animation->rotation_z_value(),300.0f);
    basis.z=0.0f;
    emitter_center+=basis;
    polar(basis,animation->rotation_z_value()+animation->variables().particle_grid_angle_offset,150.0f);
    basis.z=0.0f;
    waypoint_center+=basis;
    if (emission_timer.changed()) {
        if (emission_timer.less_than(50)) {
            emission_index=emission_timer * 4;
            // Physical original particle handle creation 1/4.
            {
                EffectInf* effects = particle_effect_info_for_session(effect_index);
                auto* file = effects->animation_file(0);
                particles[emission_index+0]=file->spawn_with_renderer_choice("effect",0x95,nullptr,0.0f,effect_index);
            }
            // Physical original particle handle creation 2/4.
            {
                EffectInf* effects = particle_effect_info_for_session(effect_index);
                auto* file = effects->animation_file(0);
                particles[emission_index+1]=file->spawn_with_renderer_choice("effect",0x95,nullptr,0.0f,effect_index);
            }
            // Physical original particle handle creation 3/4.
            {
                EffectInf* effects = particle_effect_info_for_session(effect_index);
                auto* file = effects->animation_file(0);
                particles[emission_index+2]=file->spawn_with_renderer_choice("effect",0x95,nullptr,0.0f,effect_index);
            }
            // Physical original particle handle creation 4/4.
            {
                EffectInf* effects = particle_effect_info_for_session(effect_index);
                auto* file = effects->animation_file(0);
                particles[emission_index+3]=file->spawn_with_renderer_choice("effect",0x96,nullptr,0.0f,effect_index);
            }
            union { std::uint32_t word; struct { std::uint8_t blue, green, red, alpha; }; } initial_color;
            initial_color.word = reinterpret_cast<NativeParticleAnimationAccess*>(animation)->color_ref();
            {
                child=particles[emission_index+0].resolve();
                if(child) {
                    child->set_packed_color(initial_color.word);
                    child->variables().particle_grid_count=animation->variables().particle_grid_count;
                }
            }
            {
                child=particles[emission_index+1].resolve();
                if(child) {
                    child->set_packed_color(initial_color.word);
                    child->variables().particle_grid_count=animation->variables().particle_grid_count;
                }
            }
            {
                child=particles[emission_index+2].resolve();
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
                child=particles[emission_index+3].resolve();
                if(child) {
                    child->set_packed_color(initial_color.word);
                    child->variables().particle_grid_count=animation->variables().particle_grid_count;
                }
            }
        }
    }
    for (int index=0;index<200;++index) {
        child=particles[index].resolve();
        if (!child) continue;
        child->set_slowdown(animation->slowdown());
        if (particle_stages[index]==0) {
            position=emitter_center;
            polar(basis,progress_random.radians(),
                  progress_random.unit()*150.0f);
            basis.z=0.0f;
            position+=basis;
            gradient=waypoint_center;
            polar(basis,progress_random.radians(),
                  progress_random.unit()*50.0f);
            basis.z=0.0f;
            gradient+=basis;
            basis=gradient-position;
            normalize_vector3(velocity,basis);
            basis=origin-gradient;
            normalize_vector3(tangent,basis);
            velocity+=tangent;
            normalize_to_length(velocity,velocity,
                progress_random.unit()*200.0f+
                200.0f);
            basis=gradient-position;
            normalize_to_length(tangent,basis,
                progress_random.unit()*100.0f+
                100.0f);
            child->interpolate_position_bezier(
                static_cast<int>(animation->variables().particle_grid_count),position,tangent,gradient,velocity);
            leg_end_positions[index]=gradient;
            leg_end_tangents[index]=velocity;
            particle_stages[index]=1;
        } else {
            if (reinterpret_cast<NativeParticleAnimationAccess*>(child)->age_value()
                >= animation->variables().particle_grid_count+1 && particle_stages[index]==1) {
                gradient=animation->entity_position_ref();
                polar(basis,progress_random.radians(),
                    progress_random.unit()*20.0f);
                basis.z=0.0f;
                gradient+=basis;
                polar(tangent,progress_random.radians(),
                    progress_random.unit()*20.0f);
                tangent.z=0.0f;
                child->interpolate_position_bezier(
                    static_cast<int>(animation->variables().particle_grid_count),
                    leg_end_positions[index],leg_end_tangents[index],gradient,tangent);
                particle_stages[index]=2;
            }
        }
        ++processed;
    }
    if (!processed) return -1;
    emission_timer++;
    return 0;
}
}
