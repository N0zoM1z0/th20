#include "IntrusiveListAnimation.hpp"
// SprtID comparison and position access, resolving through the Renderer and
// reading the SprtInf FVector position at +0x5BC.
#include "AnimationHandle.hpp"
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "Vector3.hpp"
namespace th20 {
bool SprtID::operator!=(std::uint32_t input) const {
    return value != input;
}
void SprtID::set_position(const FVector& position) {
    current_animation_pool->set_handle_position(value,position);
}
// Pool-owned animation interruption. An invalid handle returns before the
// IntrusiveIterator is built; otherwise every child receives the integer
// interruption event.
void SprtCtrlInf::interrupt_handle(std::uint32_t index, std::int32_t event) {
    SprtInf* animation = getSprt(index);
    if (!animation) return;
    {
        auto& children = animation->child_links[1];
        IntrusiveIterator<SprtInf> iterator = children.begin();
        IntrusiveIterator<SprtInf>* end = children.end();
        for (; iterator.differs(end); iterator.advance()) {
            IntrusiveLink<SprtInf>* link = iterator.get();
            link->node_access()->interrupt(event);
        }
    }
}

void SprtCtrlInf::set_handle_position(std::uint32_t index,const FVector& position) {
    SprtInf* animation = getSprt(index);
    if (animation == nullptr) return;
    animation->entity_position = position;
}
}
