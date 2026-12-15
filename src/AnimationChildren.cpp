#include "IntrusiveListAnimation.hpp"
#include "Animation.hpp"
namespace th20 {
IntrusiveLink<SprtInf>& AnimationChildLinks::operator[](std::int32_t index) { return nodes[index]; }
void SprtInf::clear_flag0_recursively() {
    base.flags.state_flags &= ~1u;
    if (child_links[1].next_value()) {
        IntrusiveLink<SprtInf>* children = child_links[1].next_value();
        IntrusiveIterator<SprtInf> it = children->begin();
        IntrusiveIterator<SprtInf>* end = children->end();
        for (; it.differs(end); it.advance()) {
            IntrusiveLink<SprtInf>* link = it.get();
            link->node_access()->clear_flag0_recursively();
        }
    }
}
void SprtInf::set_flag0_recursively() {
    base.flags.state_flags |= 1u;
    if (child_links[1].next_value()) {
        IntrusiveLink<SprtInf>* children = child_links[1].next_value();
        IntrusiveIterator<SprtInf> it = children->begin();
        IntrusiveIterator<SprtInf>* end = children->end();
        for (; it.differs(end); it.advance()) {
            IntrusiveLink<SprtInf>* link = it.get();
            link->node_access()->set_flag0_recursively();
        }
    }
}
void SprtInf::resume_recursively() {
    base.flags.suspend_flags &= ~1u;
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
    base.flags.suspend_flags |= 1u;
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
