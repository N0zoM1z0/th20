#include "LaserLineInf.hpp"
#include "LaserRuntimeState.hpp"
#include "MotionMath.hpp"

namespace th20 {

std::int32_t LaserLineInf::build_hit_records(LaserRuntimeState* output) {
    LaserRuntimeState* record = runtime_state_6d8;
    std::int32_t count = 0;
    flags |= 0x40;
    record->flags.word &= ~8u;
    if ((state == 4 || state == 2) && field_74 > 16.0f && speed > 3.0f) {
        Vector3 center;
        float half_width = 32.0f > speed ? speed * 0.5f :
            speed - (speed + 16.0f) / 2.0f;
        float length = ((parameters.flags >> 1) & 1u) != 0 ?
            field_74 : field_74 * 4.0f / 5.0f;
        polar(center, angle, field_74 / 2.0f);
        center += position;
        record->vector_00 = center;
        record->field_24 = angle;
        record->field_28 = angle;
        record->flags.word &= ~1u;
        record->flags.word &= ~2u;
        record->flags.word |= 4u;
        record->flags.word |= 8u;
        record->field_2c = field_7c;
        record->vector_18.x = length * 1.0f;
        record->vector_18.y = half_width * 1.0f;
        if (output != nullptr)
            *output = *record;
        ++count;
    }
    return count;
}
} // namespace th20
