#include "Animation.hpp"
#include "MotionMath.hpp"

namespace th20 {

Vector3& Animation::raw_world_position(Vector3& output) {
    output = vector_5bc + base.vector_2c + base.vector_484;
    transform_raw_position(output);
    return output;
}

Vector3& Animation::transform_raw_position(Vector3& value) {
    if (parent_558 && !((base.flags.word_04 >> 12) & 1u)) {
        if ((base.flags.word_04 >> 5) & 1u)
            rotate_xy(value, value, parent_558->rotation_z_value());
        Vector3 parent_position;
        parent_558->raw_world_position(parent_position);
        value += parent_position;
    }
    return value;
}

} // namespace th20
