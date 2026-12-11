// Original 2,884B particle-grid virtual Update at 0x0045C360.
// Full game-owned C++ logic, SOURCE-PRESENT NONEXACT. Current /Od /Ob0
// candidate is 2,888B/770 instructions with the native 0x19C stack frame.
// It preserves 99/99 E8 targets and 25/25 DIR32 targets; 6/99 E8 sites
// physically align and the total absolute E8 displacement delta is 430.
// The five Vector3 local roles remain four bytes below their native homes.
// Four emitter child updates and the 200-slot loop reuse one Animation*
// local. Each owner access reloads the current animation member from the
// group, matching the original repeated this+4 loads rather than caching it.
// The native early ESI lifetime is recovered by comparing the actual child age
// directly against the current animation member, without a saved int.
// The emission slot is assigned by the Timer before its first use. The two
// polar-angle getters retain their effectful order and share one reused angle;
// the terminal Timer update is the original postfix increment (`timer_1930++`).
// Native vector dataflow reuses `basis` as the polar-output/difference
// temporary. `tangent` is the separately normalized second direction; it is
// not the first polar scratch. Native EBP locals map basis/gradient/position/
// velocity/tangent to -0x10/-0x1c/-0x40/-0x34/-0x4c respectively. The current
// compiler assigns those same roles four bytes lower; frame size itself matches.
// The remaining frontier is local-slot coloring and two extra instructions,
// not missing call/data roles. Keep the implementation natural C++; no padding.
// Session -> Context -> EffectInfo -> AnimationFile -> spawn is the actual
// resource chain, with the original four independently observed calls.
// The native loop stage words are int32_t at +0x15E8; the 200 handles
// and stage values use their real C++ array owners. The candidate frame is
// 0x194 versus native 0x19C; x87/SSE argument lifetimes and some source/ABI
// details remain.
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
extern const float native_particle_radius_300, native_particle_radius_150;
extern const float native_particle_radius_50, native_particle_radius_200;
extern const float native_particle_radius_20, native_particle_radius_100;
void normalize_vector3_45cf10(Vector3&,const Vector3&);

int NativeParticleGridGroup::update() {
    Vector3 basis, gradient, position, velocity, tangent;
    int processed = 0;
    int emission_index;
    int effect_index=0;
    Animation* child;
    Vector3 center=animation->vector_5bc_ref();
    extra_1920=center;
    extra_1914=center;
    extra_1908=center;
    float angle=animation->rotation_z_value();
    polar(basis,angle,native_particle_radius_300);
    basis.z=0.0f;
    extra_1914+=basis;
    angle=animation->rotation_z_value();
    angle+=animation->variables().particle_grid_angle_offset;
    polar(basis,angle,native_particle_radius_150);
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
            union { std::uint32_t word; AnimationColorChannels channels; } initial_color;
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
            initial_color.channels.red = static_cast<std::uint8_t>(300 - initial_color.channels.red);
            initial_color.channels.green = static_cast<std::uint8_t>(300 - initial_color.channels.green);
            initial_color.channels.blue = static_cast<std::uint8_t>(300 - initial_color.channels.blue);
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
                  progress_random.unit()*native_particle_radius_150);
            basis.z=0.0f;
            position+=basis;
            gradient=extra_1908;
            polar(basis,progress_random.radians(),
                  progress_random.unit()*native_particle_radius_50);
            basis.z=0.0f;
            gradient+=basis;
            basis=gradient-position;
            normalize_vector3_45cf10(velocity,basis);
            basis=extra_1920-gradient;
            normalize_vector3_45cf10(tangent,basis);
            velocity+=tangent;
            normalize_to_length(velocity,velocity,
                progress_random.unit()*native_particle_radius_200+
                native_particle_radius_200);
            basis=gradient-position;
            normalize_to_length(tangent,basis,
                progress_random.unit()*native_particle_radius_100+
                native_particle_radius_100);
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
                    progress_random.unit()*native_particle_radius_20);
                basis.z=0.0f;
                gradient+=basis;
                polar(tangent,progress_random.radians(),
                    progress_random.unit()*native_particle_radius_20);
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
