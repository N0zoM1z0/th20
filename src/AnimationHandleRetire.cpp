#include "IntrusiveListAnimation.hpp"
// Native AnimationHandle retirement and recursive pool-owned subtree marking.
// Original handle index and pool owner have distinct, observed lifetimes.
#include "AnimationHandle.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "Animation.hpp"

namespace th20 {

void AnimationPoolOwner::mark_animation_tree_for_retirement(SprtInf* animation) {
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

void AnimationPoolOwner::retire_handle(std::uint32_t index) {
    SprtInf* animation = resolve_handle(index);
    mark_animation_tree_for_retirement(animation);
}

void AnimationHandle::retire() {
    current_animation_pool->retire_handle(value);
    value = 0;
}

} // namespace th20
