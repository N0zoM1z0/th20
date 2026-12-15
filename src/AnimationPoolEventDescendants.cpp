#include "IntrusiveListAnimation.hpp"
// Child event and VM update traversal. The VM update it calls is at
// 0x0042B5D0.
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "IntrusiveLink.hpp"
namespace th20 {
void SprtCtrlInf::update_descendants(std::uint32_t handle, std::int32_t event) {
    SprtInf* animation=getSprt(handle);
    if (animation == nullptr) { } else {
        IntrusiveLink<SprtInf>* children=&animation->child_links[1];
        IntrusiveIterator<SprtInf> iter=children->begin();
        IntrusiveIterator<SprtInf>* end=children->end();
        for (;iter.differs(end);iter.advance()) {
            auto* link=iter.get();
            link->node_access()->interrupt(event);
            link->node_access()->update();
        }
    }
}
}
