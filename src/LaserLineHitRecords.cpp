#include "LaserLineInf.hpp"
#include "LaserRuntimeState.hpp"
#include "MotionMath.hpp"

namespace th20 {
extern const float native_16, native_32, native_half, native_four, native_five;
extern const float native_one_56c8cc, native_screen_half_2_56c8d0, native_three;

std::int32_t LaserLineInf::build_hit_records(LaserRuntimeState* output) {
    LaserRuntimeState* record = runtime_state_6d8;
    std::int32_t count = 0;
    flags |= 0x40;
    record->flags.word &= ~8u;
    if ((state == 4 || state == 2) && field_74 > native_16 && speed > native_three) {
        Vector3 center;
        float half_width = native_32 > speed ? speed * native_half :
            speed - (speed + native_16) / native_screen_half_2_56c8d0;
        float length = ((parameters.flags >> 1) & 1u) != 0 ?
            field_74 : field_74 * native_four / native_five;
        polar(center, angle, field_74 / native_screen_half_2_56c8d0);
        center += position;
        record->vector_00 = center;
        record->field_24 = angle;
        record->field_28 = angle;
        record->flags.word &= ~1u;
        record->flags.word &= ~2u;
        record->flags.word |= 4u;
        record->flags.word |= 8u;
        record->field_2c = field_7c;
        record->vector_18.x = length * native_one_56c8cc;
        record->vector_18.y = half_width * native_one_56c8cc;
        if (output != nullptr)
            *output = *record;
        ++count;
    }
    return count;
}
} // namespace th20
