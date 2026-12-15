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
    animation->base.flags.state_flags|=0x200u;
    animation->entity_position=FVector(0.0f,0.0f,0.0f);
    animation->renderer_group=renderer_value;
    if((flags&4u)!=0) animation->base.flags.state_flags|=0x40000u;
    else animation->base.flags.state_flags&=~0x40000u;
    bind_animation(animation,script,parent);
    SprtID result;
    animation->spawn_flags=flags;
    if(renderer_value!=0) {
        if((flags&4u)!=0 && (flags&2u)!=0) {
            result=reinterpret_cast<RendererGroup*>(renderer_value)->spawn_secondary_front(animation);
            animation->base.flags.render_bits.mode=anm_update_mode::ignores_game_freeze;
        } else if((flags&4u)!=0) {
            result=reinterpret_cast<RendererGroup*>(renderer_value)->spawn_secondary_back(animation);
            animation->base.flags.render_bits.mode=anm_update_mode::ignores_game_freeze;
        } else if((flags&2u)!=0) {
            result=reinterpret_cast<RendererGroup*>(renderer_value)->spawn_main_front(animation);
        } else {
            result=reinterpret_cast<RendererGroup*>(renderer_value)->spawn_normal(animation);
        }
    }
    parent->child_links[1].insert_after(&animation->child_links[0]);
    return result;
}

} // namespace th20
