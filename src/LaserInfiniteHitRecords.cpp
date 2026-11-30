#include "LaserInfiniteInf.hpp"
#include "LaserRuntimeState.hpp"
#include "MotionMath.hpp"

namespace th20 {
extern const float native_16, native_32, native_half, native_three, native_four;
extern const float native_one_56c8cc, native_screen_half_2_56c8d0;

std::int32_t LaserInfiniteInf::build_hit_records(LaserRuntimeState* output) {
    LaserRuntimeState* record = runtime_state_6d8;
    std::int32_t count = 0;
    flags |= 0x40;
    record->flags.word &= ~8u;
    if ((state == 4 || state == 2) && field_74 > native_16) {
        Vector3 center;
        float half_width = native_32 > speed ? speed * native_half :
            speed - (speed + native_16) / native_three;
        float length = field_74 * 0.95f;
        if (((flags >> 7) & 1u) != 0)
            half_width = speed - (native_32 > speed ? native_screen_half_2_56c8d0 : native_four);
        polar(center, angle, field_74 / native_screen_half_2_56c8d0);
        center += position;
        record->vector_00 = center;
        record->field_24 = angle;
        record->field_28 = angle;
        record->flags.word &= ~1u;
        record->flags.word &= ~2u;
        record->flags.word |= 4u;
        record->flags.word |= 8u;
        record->field_2c = 0;
        record->vector_18.x = length * native_one_56c8cc;
        record->vector_18.y = half_width * native_one_56c8cc;
        if (output != nullptr)
            *output = *record;
        ++count;
    }
    return count;
}
} // namespace th20
