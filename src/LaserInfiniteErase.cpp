#include "GameplayProtocol.hpp"
#include "FloatConstants.hpp"
#include "LaserInfiniteInf.hpp"
#include "AnimationFile.hpp"
#include "Bullet.hpp"
#include "BulletScreenBounds.hpp"
#include "Context.hpp"
#include "MotionMath.hpp"

namespace th20 {


std::int32_t LaserInfiniteInf::erase(std::int32_t, std::int32_t argument) {
    if (argument!=0 && cancel_protection_frames!=0) return 0;

    std::int32_t count=0;
    FVector position;
    FVector step;
    float distance=constants::sixteen/constants::two;

    polar(step,angle,constants::sixteen/constants::two);
    step.z=0.0f;
    position=this->position+step;
    step+=step;

    while (constants::sixteen/constants::two+distance<length) {
        ++count;
        if (!bullet_position_outside_screen(position,constants::sixteen,
                                             constants::sixteen)) {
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
        position+=step;
        distance+=constants::sixteen;
    }

    state=laser_state::erasing;
    return count;
}

} // namespace th20
