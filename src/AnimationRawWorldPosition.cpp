#include "Animation.hpp"
#include "MotionMath.hpp"

namespace th20 {

FVector& SprtInf::raw_world_position(FVector& output) {
    output = entity_position + base.position + base.position_offset;
    transform_raw_position(output);
    return output;
}

FVector& SprtInf::transform_raw_position(FVector& value) {
    if (root && !((base.flags.state_flags >> 12) & 1u)) {
        if ((base.flags.state_flags >> 5) & 1u)
            rotate_xy(value, value, root->rotation_z_value());
        FVector parent_position;
        root->raw_world_position(parent_position);
        value += parent_position;
    }
    return value;
}

} // namespace th20
