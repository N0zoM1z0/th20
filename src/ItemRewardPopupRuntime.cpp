#include "ItemRewardPopupQueue.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "ClockScalar.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "Session.hpp"

namespace th20 {

extern const float popup_speed_decay_57178c;

void ItemRewardPopupQueue::select_context(std::int32_t index) {
    view_index = index;
    context = &session.context(view_index);
}

std::int32_t ItemRewardPopupQueue::tick() {
    current_animation_pool->select_view(view_index);
    ScoreEntry* entry = entries;
    for (std::int32_t i = 0; i < 13; ++i, ++entry) {
        if (!entry->active) continue;
        entry->position.y -= entry->speed * float(default_timer_clock);
        entry->speed *= popup_speed_decay_57178c;
        entry->age++;
        if (entry->age.greater_than(60)) entry->active = 0;
    }
    for (std::int32_t i = 0; i < 5; ++i, ++entry) {
        if (!entry->active) continue;
        entry->age++;
        if (entry->age.greater_than(60)) {
            std::int32_t alpha = (entry->color & 0xff000000) >> 24;
            alpha -= 4;
            if (alpha <= 0) entry->active = 0;
            else entry->color = (alpha << 24) | (entry->color & 0x00ffffff);
        }
    }
    return 1;
}

std::int32_t __cdecl update_item_reward_popup_queue(void* owner) {
    return static_cast<ItemRewardPopupQueue*>(owner)->tick();
}

ItemRewardPopupQueue* create_item_reward_popup_queue(std::int32_t index) {
    auto* owner = process_allocator->allocate_object<ItemRewardPopupQueue>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\smallscore.cpp:57 SmallScoreInf");
    if (!owner) return nullptr;
    if (owner->initialize(index)) goto failed;
    return owner;
failed:
    if (owner) {
        process_allocator->release_object<TaskInfo>(owner);
        owner = nullptr;
    }
    return nullptr;
}

} // namespace th20
