#include "IntrusiveListAnimation.hpp"
// Native SprtID retirement and recursive pool-owned subtree marking.
// Original handle index and pool owner have distinct, observed lifetimes.
#include "AnimationHandle.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"

namespace th20 {

void SprtCtrlInf::mark_animation_tree_for_retirement(SprtInf* animation) {
    if (!animation) return;
    animation->retirement_state = 1;
    if (animation->child_links[1].next_value()) {
        IntrusiveLink<SprtInf>* children = animation->child_links[1].next_value();
        IntrusiveIterator<SprtInf> iterator = children->begin();
        IntrusiveIterator<SprtInf>* end = children->end();
        for (; iterator.differs(end); iterator.advance()) {
            IntrusiveLink<SprtInf>* link = iterator.get();
            mark_animation_tree_for_retirement(link->node_access());
        }
    }
}

void SprtCtrlInf::retire_handle(std::uint32_t index) {
    SprtInf* animation = getSprt(index);
    mark_animation_tree_for_retirement(animation);
}

void SprtID::retire() {
    current_animation_pool->retire_handle(value);
    value = 0;
}

} // namespace th20
