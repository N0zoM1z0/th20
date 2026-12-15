#include "IntrusiveListAnimation.hpp"
// Entire original 308B game-owned AnimationPool retirement.
// Two separate original array-base computations are intentional: the first
// clears active and the second inserts a free link at the head, not append.
// Native physical insert_after has a whole exact 76B folded original body;
// no second 76B game credit and no invented 96MB owner allocation.
#include "NativeAnimationPoolReleaseViews.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationCallback.hpp"
#include "DiagnosticAllocator.hpp"
#include "Animation.hpp"
#include "IntrusiveLink.hpp"
#include <array>
#include <cstdint>
namespace th20 {
std::int32_t SprtCtrlInf::release_animation(SprtInf* animation) {
    if(animation->callback) {
        animation->callback->on_release();
        process_allocator->release_object(animation->callback);
        animation->callback=nullptr;
    }
    animation->release_geometry();
    animation->renderer_link.detach();
    animation->retirement_link.detach();
    animation->root=nullptr;
    animation->parent=nullptr;
    if(this->belongs_to_pool(animation)) {
        auto& pool=this->pool;
        pool[animation->index].active=0;
        auto* free_list = &this->free_head;
        auto& separate_records = this->pool;
        free_list->insert_after(&separate_records[animation->index].free_link);
        animation->release_resources();
        animation->handle=0;
    } else {
        process_allocator->release_object(animation);
        animation=nullptr;
    }
    return 0;
}
}
