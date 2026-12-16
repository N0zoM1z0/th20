#include "IntrusiveListAnimation.hpp"
// AnimationPool record release. The array base is computed twice: first to
// clear the active flag, then to insert the free link at the list head.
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
