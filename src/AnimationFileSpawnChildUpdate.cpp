#include "AnimationProtocol.hpp"
#include "AnimationFile.hpp"
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include "LockRegistry.hpp"
#include <mutex>

namespace th20 {

SprtID SprtGroupInf::spawn_child_and_update(
    std::int32_t script,SprtInf* parent,std::uint32_t flags) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    ++spawn_count;
    SprtInf* const animation=current_animation_pool->allocate_animation();
    const std::uint32_t renderer_value=parent->renderer_group;
    apply_template(animation,script);
    animation->renderer_group=renderer_value;
    animation->base.layer=parent->base.layer;
    animation->base.flags.state_flags|=anm_state_flag::random_mode;
    animation->base.flags.state_bits.inherit_parent_color=parent->base.flags.state_bits.inherit_parent_color;
    if((flags&anm_spawn_flag::secondary_list)!=0) animation->base.flags.state_flags|=anm_state_flag::spawned_in_secondary_list;
    else animation->base.flags.state_flags&=~anm_state_flag::spawned_in_secondary_list;
    parent->world_position_for_spawn(animation->entity_position);
    animation->base.rotation.x=parent->base.rotation.x;
    animation->base.rotation.y=parent->base.rotation.y;
    animation->base.rotation.z=parent->base.rotation.z;
    animation->base.position_offset=parent->base.position;
    animation->update();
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
    return result;
}

} // namespace th20
