#include "GameplayProtocol.hpp"
#include "LaserLineInf.hpp"
#include "LaserRuntimeState.hpp"
#include "MotionMath.hpp"

namespace th20 {

std::int32_t LaserLineInf::build_hit_records(LaserHitDataInf* output) {
    LaserHitDataInf* record = hit_data;
    std::int32_t count = 0;
    flags |= 0x40;
    record->flags.word &= ~8u;
    if ((state == laser_state::growing || state == laser_state::active) && length > 16.0f && width > 3.0f) {
        FVector center;
        float half_width = 32.0f > width ? width * 0.5f :
            width - (width + 16.0f) / 2.0f;
        float hit_length = ((parameters.flags >> 1) & 1u) != 0 ?
            length : length * 4.0f / 5.0f;
        polar(center, angle, length / 2.0f);
        center += position;
        record->center = center;
        record->angle = angle;
        record->motion_direction = angle;
        record->flags.word &= ~1u;
        record->flags.word &= ~2u;
        record->flags.word |= 4u;
        record->flags.word |= 8u;
        record->speed = speed;
        record->size.x = hit_length * 1.0f;
        record->size.y = half_width * 1.0f;
        if (output != nullptr)
            *output = *record;
        ++count;
    }
    return count;
}
} // namespace th20
