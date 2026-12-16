#include "IntrusiveListAnimation.hpp"
// SprtInf pool allocation (0x0044C9B0): reuses a free PooledAnimation
// (0x600-byte stride) when one is available, otherwise allocates a new
// SprtInf. The free list starts at free_head. A reused record copies its
// PooledAnimation::index into SprtInf::index. The free-list front is read twice;
// the second result feeds node_value() directly.
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "IntrusiveLink.hpp"
#include <cstddef>
#include <cstdint>
namespace th20 {
// This file is compiled without /sdl, so it uses the /sdl SprtInf factory
// through an extern template declaration.
extern template SprtInf* DiagnosticAllocator::allocate_object<SprtInf>(const char*);
// The free-list front accessor shares its code with the Timer integer getter
// at 0x0040FF90; both read +4 from ECX.

SprtInf* SprtCtrlInf::allocate_animation() {
    if (this->free_head.next_value() != nullptr) {
        SprtInf* animation = this->free_head.next_value()->node_value();
        reinterpret_cast<PooledAnimation*>(animation)->free_link.detach();
        animation->index = reinterpret_cast<PooledAnimation*>(animation)->index;
        reinterpret_cast<PooledAnimation*>(animation)->active = 1;
        animation->reset();
        animation->clear_pending_fields();
        animation->root = nullptr;
        animation->parent = nullptr;
        animation->renderer_link.initialize(animation);
        animation->child_links[0].initialize(animation);
        animation->child_links[1].initialize(animation);
        return animation;
    } else {
    SprtInf* animation = process_allocator->allocate_object<SprtInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\sprtlib.cpp:2888 SprtInf");
    animation->reset();
    animation->clear_pending_fields();
    animation->index = 0xffff;
    return animation;
    }
}
}
