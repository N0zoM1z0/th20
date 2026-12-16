#include "AnimationProtocol.hpp"
#include "Animation.hpp"
#include "MotionMath.hpp"

namespace th20 {

FVector& SprtInf::world_position_for_spawn(FVector& output) {
    output=entity_position+base.position+base.position_offset;
    if(root && !((base.flags.state_flags>>anm_state_flag::detached_from_root_bit)&1u)) {
        if((base.flags.state_flags>>anm_state_flag::inherit_root_rotation_bit)&1u)
            rotate_xy(output,output,root->rotation_z_value());
        FVector parent_position;
        root->world_position_for_spawn(parent_position);
        output+=parent_position;
    }
    return output;
}

} // namespace th20
