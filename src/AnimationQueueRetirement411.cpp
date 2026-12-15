#include "IntrusiveListAnimation.hpp"
// CORE/RECON-977: complete original 411B recursive SprtInf retirement.
// Actual 57B native IntrusiveList append is the physical 0x411EA0 call;
// do not conflate with the distinct 76B native insert_after 0x411EE0.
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
    if(animation->retirement_state != 2) {
        animation->retirement_link.initialize(animation);
        pending->append(&animation->retirement_link);
    }
    animation->retirement_state=2;
    animation->root=nullptr;
    animation->parent=nullptr;
    animation->unread_cleared_word=0;
    animation->release_guard=0;
    animation->child_links[0].detach();
}
}
