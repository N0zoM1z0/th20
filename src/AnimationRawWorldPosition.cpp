#include "Animation.hpp"
#include "MotionMath.hpp"

namespace th20 {

FVector& SprtInf::raw_world_position(FVector& output) {
    output = vector_5bc + base.vector_2c + base.vector_484;
    transform_raw_position(output);
    return output;
}

FVector& SprtInf::transform_raw_position(FVector& value) {
    if (parent_558 && !((base.flags.word_04 >> 12) & 1u)) {
        if ((base.flags.word_04 >> 5) & 1u)
            rotate_xy(value, value, parent_558->rotation_z_value());
        FVector parent_position;
        parent_558->raw_world_position(parent_position);
        value += parent_position;
    }
    return value;
}

} // namespace th20
