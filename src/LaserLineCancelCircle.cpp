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

std::int32_t LaserLineInf::cancel_circle(const FVector& center, float radius,
                                         std::int32_t mode, std::int32_t argument) {
    if (argument!=0 && cancel_protection_frames!=0) return 0;

    std::int32_t hit_count=0;
    std::int32_t segment_count=0;
    FVector position;
    FVector step;
    // The native body also materializes a separate copy of the base position.
    const FVector base_position_snapshot=this->position;
    float distance=constants::sixteen/constants::two;
    std::uint8_t segment_mask[512];
    std::memset(segment_mask,0,sizeof(segment_mask));

    step.z=0.0f;
    polar(step,angle,constants::sixteen/constants::two);
    position=this->position+step;
    position.z=0.0f;
    step+=step;

    radius*=radius;
    std::int32_t hit_index=0;
    while (constants::sixteen/constants::two+distance<=length) {
        float squared_distance=geometry::squared_distance_xy(center,position);
        // Keep the native forward miss edge as ordinary C++ control flow.
        // Under the locked MSVC /Od profile this also preserves the original
        // JBE/two-JMP layout without inline assembly or synthetic padding.
        if (squared_distance>radius) goto line_iteration_tail;
        {
            segment_mask[segment_count]=1;
            ++hit_count;
            ++context->bullet_controller()->cancel_counter;

            if (hit_index%4==0) {
                if (bullet_type<=0x11 || bullet_type==0x22 || bullet_type==0x26) {
                    context->bullet_controller()->animation_file()->spawn(
                        "bullet",static_cast<std::int32_t>(parameters.color*2u+0xd4u),
                        position,0.0f,-1,nullptr);
                } else if (bullet_type<=0x1f || bullet_type==0x1b) {
                    context->bullet_controller()->animation_file()->spawn(
                        "bullet",static_cast<std::int32_t>(parameters.color*2u+0x104u),
                        position,0.0f,-1,nullptr);
                } else if (bullet_type<=0x21) {
                    context->bullet_controller()->animation_file()->spawn(
                        "bullet",static_cast<std::int32_t>(parameters.color*2u+0x11cu),
                        position,0.0f,-1,nullptr);
                }
            }
            ++hit_index;
        }

line_iteration_tail:
        position+=step;
        distance+=constants::sixteen;
        ++segment_count;
    }

    if (hit_count!=0) {
        if (hit_count>=segment_count) {
            flags=(flags&0xfffffff9u)|2u;
            return hit_count;
        }
        cancel_segments(segment_mask,segment_count);
    }
    return hit_count;
}

} // namespace th20
