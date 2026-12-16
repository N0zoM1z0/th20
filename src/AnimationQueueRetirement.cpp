#include "AnimationProtocol.hpp"
#include "IntrusiveListAnimation.hpp"
// Recursive SprtInf retirement. It appends through IntrusiveList append
// (0x00411EA0), not insert_after (0x00411EE0).
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include "IntrusiveLink.hpp"
#include <cstdint>
namespace th20 {
void SprtCtrlInf::queue_retired_animation(SprtInf* animation,IntrusiveList<SprtInf>* pending) {
    if(animation->child_links[1].next_value()) {
        IntrusiveLink<SprtInf>* first=animation->child_links[1].next_value();
        IntrusiveIterator<SprtInf> iterator=first->begin();
        IntrusiveIterator<SprtInf>* end=first->end();
        for(;iterator.differs(end);iterator.advance()) {
            IntrusiveLink<SprtInf>* link=iterator.get();
            queue_retired_animation(link->node_access(),pending);
        }
    }
    if(animation->retirement_state != anm_retirement_state::queued) {
        animation->retirement_link.initialize(animation);
        pending->append(&animation->retirement_link);
    }
    animation->retirement_state=anm_retirement_state::queued;
    animation->root=nullptr;
    animation->parent=nullptr;
    animation->unread_cleared_word=0;
    animation->release_guard=0;
    animation->child_links[0].detach();
}
}
