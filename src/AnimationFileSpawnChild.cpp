#include "AnimationProtocol.hpp"
#include "AnimationFile.hpp"
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include "LockRegistry.hpp"
#include <mutex>

namespace th20 {

SprtID SprtGroupInf::spawn_child(std::int32_t script,SprtInf* parent,std::uint32_t flags) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    ++spawn_count;
    SprtInf* const animation=current_animation_pool->allocate_animation();
    const std::uint32_t renderer_value=parent->renderer_group;
    animation->base.layer=parent->base.layer;
    animation->base.flags.state_flags|=anm_state_flag::random_mode;
    animation->entity_position=FVector(0.0f,0.0f,0.0f);
    animation->renderer_group=renderer_value;
    if((flags&anm_spawn_flag::secondary_list)!=0) animation->base.flags.state_flags|=anm_state_flag::spawned_in_secondary_list;
    else animation->base.flags.state_flags&=~anm_state_flag::spawned_in_secondary_list;
    bind_animation(animation,script,parent);
    SprtID result;
    animation->spawn_flags=flags;
    if(renderer_value!=0) {
        if((flags&anm_spawn_flag::secondary_list)!=0 && (flags&anm_spawn_flag::in_front)!=0) {
            result=reinterpret_cast<RendererGroup*>(renderer_value)->spawn_secondary_front(animation);
            animation->base.flags.render_bits.mode=anm_update_mode::ignores_game_freeze;
        } else if((flags&anm_spawn_flag::secondary_list)!=0) {
            result=reinterpret_cast<RendererGroup*>(renderer_value)->spawn_secondary_back(animation);
            animation->base.flags.render_bits.mode=anm_update_mode::ignores_game_freeze;
        } else if((flags&anm_spawn_flag::in_front)!=0) {
            result=reinterpret_cast<RendererGroup*>(renderer_value)->spawn_main_front(animation);
        } else {
            result=reinterpret_cast<RendererGroup*>(renderer_value)->spawn_normal(animation);
        }
    }
    parent->child_links[1].insert_after(&animation->child_links[0]);
    return result;
}

} // namespace th20
