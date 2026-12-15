#include "LaserInfiniteInf.hpp"
#include "LaserRuntimeState.hpp"
#include "MotionMath.hpp"

namespace th20 {

std::int32_t LaserInfiniteInf::build_hit_records(LaserRuntimeState* output) {
    LaserRuntimeState* record = runtime_state_6d8;
    std::int32_t count = 0;
    flags |= 0x40;
    record->flags.word &= ~8u;
    if ((state == 4 || state == 2) && field_74 > 16.0f) {
        Vector3 center;
        float half_width = 32.0f > speed ? speed * 0.5f :
            speed - (speed + 16.0f) / 3.0f;
        float length = field_74 * 0.95f;
        if (((flags >> 7) & 1u) != 0)
            half_width = speed - (32.0f > speed ? 2.0f : 4.0f);
        polar(center, angle, field_74 / 2.0f);
        center += position;
        record->vector_00 = center;
        record->field_24 = angle;
        record->field_28 = angle;
        record->flags.word &= ~1u;
        record->flags.word &= ~2u;
        record->flags.word |= 4u;
        record->flags.word |= 8u;
        record->field_2c = 0;
        record->vector_18.x = length * 1.0f;
        record->vector_18.y = half_width * 1.0f;
        if (output != nullptr)
            *output = *record;
        ++count;
    }
    return count;
}
} // namespace th20
