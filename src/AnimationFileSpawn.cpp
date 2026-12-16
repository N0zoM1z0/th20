// SprtGroupInf spawn. The RAII scopes, mode-bit writes and the unreachable
// zero-position branch are intentional. SprtCtrlInf::choose_renderer and
// prefer_alternate are descriptive names; the original names are unknown.
#include "AnimationProtocol.hpp"
#include "FloatConstants.hpp"
#include "AnimationFile.hpp"
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include "LockRegistry.hpp"
#include "EclDiagnostic.hpp"
#include <mutex>
#include <cstdint>
namespace th20 {
extern const char sprite_group_mismatch_hint[];
SprtID SprtGroupInf::spawn(const char* expected_stem,std::int32_t script,
    const FVector* position,float rotation,std::int32_t layer,
    std::uint32_t flags,SprtInf** output) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    ++spawn_count;
    SprtInf* anim=current_animation_pool->allocate_animation();
    if (output) *output=anim;
    if (expected_stem && stem != expected_stem)
        ecl_diagnostic_hint(sprite_group_mismatch_hint);
    auto* renderer=current_animation_pool->choose_renderer(0);
    int secondary=0;
    if ((flags&anm_spawn_flag::alternate_renderer) || current_animation_pool->prefer_alternate()) {
        secondary=1;
        renderer=current_animation_pool->choose_renderer(1);
    }
    apply_template(anim,script);
    anim->renderer_group=reinterpret_cast<std::uintptr_t>(renderer);
    anim->base.flags.state_flags |= anm_state_flag::random_mode;
    if (layer>=0) {
        anim->base.layer=layer;
        if (layer<=23) anim->base.flags.placement_bits.viewport_placement_mode=anm_viewport_placement::centered_playfield;
    }
    if (position != nullptr || (flags&anm_spawn_flag::entity_positioned)!=0) {
        if ((flags&anm_spawn_flag::playfield_coordinates)!=0) {
            if (position) {
                anim->entity_position.x=(6.4e+02f-constants::playfield_width)/2.0f
                                    +constants::playfield_width/2.0f+position->x;
                anim->entity_position.y=position->y+16.0f;
                anim->entity_position.z=position->z;
            }
        } else {
            if (position) anim->entity_position=*position;
        }
    } else {
        anim->entity_position=FVector(0.0f,0.0f,0.0f);
        if (position) anim->base.position=*position;
    }
    anim->base.rotation.z=rotation;
    if ((flags&anm_spawn_flag::secondary_list)!=0) anim->base.flags.state_flags |= anm_state_flag::spawned_in_secondary_list;
    else anim->base.flags.state_flags &= ~anm_state_flag::spawned_in_secondary_list;
    anim->update();
    FVector world;
    anim->position(world);
    SprtID result;
    anim->spawn_flags=flags;
    if ((flags&anm_spawn_flag::secondary_list)!=0 && (flags&anm_spawn_flag::in_front)!=0) {
        result=renderer->spawn_secondary_front(anim);
        anim->base.flags.render_bits.mode = anm_update_mode::ignores_game_freeze;
    } else if ((flags&anm_spawn_flag::secondary_list)!=0) {
        result=renderer->spawn_secondary_back(anim);
        anim->base.flags.render_bits.mode = anm_update_mode::ignores_game_freeze;
    } else if ((flags&anm_spawn_flag::in_front)!=0) {
        result=renderer->spawn_main_front(anim);
    } else {
        result=renderer->spawn_normal(anim);
    }
    return result;
}
}
