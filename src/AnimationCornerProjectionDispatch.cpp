#include "AnimationProtocol.hpp"
#include "AnimationCornerProjectionOwner.hpp"
#include "SprtCtrlInf.hpp"

namespace th20 {

using AnimationCornerArray = FVector[4];

static_assert(offsetof(AnimationBase, flags) == 0x498);
static_assert(sizeof(FVector) == 12);

void SprtInf::project_corners(FVector* corners) {
    switch (base.flags.modes.animation_mode) {
    case anm_draw_mode::quad:
        current_animation_pool->project_axis_aligned_corners(
            this,
            &(*reinterpret_cast<AnimationCornerArray*>(corners))[0],
            &(*reinterpret_cast<AnimationCornerArray*>(corners))[1],
            &(*reinterpret_cast<AnimationCornerArray*>(corners))[2],
            &(*reinterpret_cast<AnimationCornerArray*>(corners))[3]);
        break;
    case anm_draw_mode::quad_rotated:
        current_animation_pool->project_rotated_corners(
            this,
            &(*reinterpret_cast<AnimationCornerArray*>(corners))[0],
            &(*reinterpret_cast<AnimationCornerArray*>(corners))[1],
            &(*reinterpret_cast<AnimationCornerArray*>(corners))[2],
            &(*reinterpret_cast<AnimationCornerArray*>(corners))[3]);
        break;
    case anm_draw_mode::quad_unsnapped:
    case anm_draw_mode::quad_rotated_alt:
        current_animation_pool->project_axis_aligned_corners(
            this,
            &(*reinterpret_cast<AnimationCornerArray*>(corners))[0],
            &(*reinterpret_cast<AnimationCornerArray*>(corners))[1],
            &(*reinterpret_cast<AnimationCornerArray*>(corners))[2],
            &(*reinterpret_cast<AnimationCornerArray*>(corners))[3]);
        break;
    }
}

} // namespace th20
