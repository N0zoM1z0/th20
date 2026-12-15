#include "IntrusiveListAnimation.hpp"
#include "Animation.hpp"
namespace th20 {
IntrusiveLink<SprtInf>& AnimationChildLinks::operator[](std::int32_t index) { return nodes[index]; }
void SprtInf::clear_flag0_recursively() {
    base.flags.word_04 &= ~1u;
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
    base.flags.word_04 |= 1u;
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
void SprtInf::clear_flag_4b4_recursively() {
    base.flags.word_1c &= ~1u;
    if (child_links[1].next_value()) {
        IntrusiveLink<SprtInf>* children = child_links[1].next_value();
        IntrusiveIterator<SprtInf> it = children->begin();
        IntrusiveIterator<SprtInf>* end = children->end();
        for (; it.differs(end); it.advance()) {
            IntrusiveLink<SprtInf>* link = it.get();
            link->node_access()->clear_flag_4b4_recursively();
        }
    }
}
void SprtInf::set_flag_4b4_recursively() {
    base.flags.word_1c |= 1u;
    if (child_links[1].next_value()) {
        IntrusiveLink<SprtInf>* children = child_links[1].next_value();
        IntrusiveIterator<SprtInf> it = children->begin();
        IntrusiveIterator<SprtInf>* end = children->end();
        for (; it.differs(end); it.advance()) {
            IntrusiveLink<SprtInf>* link = it.get();
            link->node_access()->set_flag_4b4_recursively();
        }
    }
}
}
