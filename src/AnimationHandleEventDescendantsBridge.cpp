// SprtID bridge to the descendant event/VM pass at 0x0044EFC0; distinct from
// SprtID::interrupt at 0x0044EF90.
#include "AnimationHandle.hpp"
#include "SprtCtrlInf.hpp"
namespace th20 {
void SprtID::update_descendants_event(std::int32_t event) {
    current_animation_pool->update_descendants(value,event);
}
}
