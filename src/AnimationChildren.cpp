#include "AnimationProtocol.hpp"
#include "IntrusiveListAnimation.hpp"
#include "Animation.hpp"
namespace th20 {
IntrusiveLink<SprtInf>& AnimationChildLinks::operator[](std::int32_t index) { return nodes[index]; }
void SprtInf::disable_drawing_recursively() {
    base.flags.state_flags &= ~anm_state_flag::drawing_enabled;
    if (child_links[1].next_value()) {
        IntrusiveLink<SprtInf>* children = child_links[1].next_value();
        IntrusiveIterator<SprtInf> it = children->begin();
        IntrusiveIterator<SprtInf>* end = children->end();
        for (; it.differs(end); it.advance()) {
            IntrusiveLink<SprtInf>* link = it.get();
            link->node_access()->disable_drawing_recursively();
        }
    }
}
void SprtInf::enable_drawing_recursively() {
    base.flags.state_flags |= anm_state_flag::drawing_enabled;
    if (child_links[1].next_value()) {
        IntrusiveLink<SprtInf>* children = child_links[1].next_value();
        IntrusiveIterator<SprtInf> it = children->begin();
        IntrusiveIterator<SprtInf>* end = children->end();
        for (; it.differs(end); it.advance()) {
            IntrusiveLink<SprtInf>* link = it.get();
            link->node_access()->enable_drawing_recursively();
        }
    }
}
void SprtInf::resume_recursively() {
    base.flags.suspend_flags &= ~anm_suspend_flag::suspended;
    if (child_links[1].next_value()) {
        IntrusiveLink<SprtInf>* children = child_links[1].next_value();
        IntrusiveIterator<SprtInf> it = children->begin();
        IntrusiveIterator<SprtInf>* end = children->end();
        for (; it.differs(end); it.advance()) {
            IntrusiveLink<SprtInf>* link = it.get();
            link->node_access()->resume_recursively();
        }
    }
}
void SprtInf::suspend_recursively() {
    base.flags.suspend_flags |= anm_suspend_flag::suspended;
    if (child_links[1].next_value()) {
        IntrusiveLink<SprtInf>* children = child_links[1].next_value();
        IntrusiveIterator<SprtInf> it = children->begin();
        IntrusiveIterator<SprtInf>* end = children->end();
        for (; it.differs(end); it.advance()) {
            IntrusiveLink<SprtInf>* link = it.get();
            link->node_access()->suspend_recursively();
        }
    }
}
}
