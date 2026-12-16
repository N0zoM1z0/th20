#include "GameplayProtocol.hpp"
#include "FloatConstants.hpp"
#include "LaserLineInf.hpp"
#include "AnimationFile.hpp"
#include "Bullet.hpp"
#include "Context.hpp"
#include "CollisionGeometry.hpp"
#include "MotionMath.hpp"
#include <cstdint>
#include <cstring>

namespace th20 {


std::int32_t LaserLineInf::cancel_rectangle(
    const FVector& rectangle_center, const FVector& rectangle_size,
    float rectangle_direction, std::int32_t, std::int32_t argument) {
    if (argument!=0 && cancel_protection_frames!=0) return 0;

    struct SegmentCounts { std::int32_t segment_count; std::int32_t hit_count; } counters;
    counters.hit_count=0;
    counters.segment_count=0;
    FVector position;
    FVector step;
    const FVector base_position_snapshot=this->position;
    float distance=constants::sixteen/constants::two;
    std::uint8_t segment_mask[512];
    std::memset(segment_mask,0,sizeof(segment_mask));

    polar(step,angle,constants::sixteen/constants::two);
    step.z=0.0f;
    position=this->position+step;
    position.z=0.0f;
    step+=step;

    while (constants::sixteen/constants::two+distance<=length) {
        if (geometry::rectangle_rectangle(
                rectangle_center.x,rectangle_center.y,
                rectangle_size.x,rectangle_size.y,rectangle_direction,
                position.x,position.y,step.x,step.y,angle)) {
            segment_mask[counters.segment_count]=1;
            ++counters.hit_count;
            ++context->bullet_controller()->cancel_counter;

            if (bullet_type<=0x11 || bullet_type==0x22 || bullet_type==0x26) {
                context->bullet_controller()->animation_file()->spawn(
                    "bullet",static_cast<std::int32_t>(parameters.color*2u+0xd4u),
                    position,0.0f,-1,nullptr);
            } else if (bullet_type<=0x1e) {
                context->bullet_controller()->animation_file()->spawn(
                    "bullet",static_cast<std::int32_t>(parameters.color*2u+0x104u),
                    position,0.0f,-1,nullptr);
            } else if (bullet_type<=0x21) {
                context->bullet_controller()->animation_file()->spawn(
                    "bullet",static_cast<std::int32_t>(parameters.color*2u+0x11cu),
                    position,0.0f,-1,nullptr);
            }
        }
        position+=step;
        distance+=constants::sixteen;
        ++counters.segment_count;
    }

    if (counters.hit_count!=0) {
        if (counters.hit_count>=counters.segment_count) {
            flags=(flags&~laser_flag::retirement_phase)|2u;
            return counters.hit_count;
        }
        cancel_segments(segment_mask,counters.segment_count);
    }
    return counters.hit_count;
}

} // namespace th20
