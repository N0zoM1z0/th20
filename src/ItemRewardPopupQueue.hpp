#pragma once
#include "TaskInfo.hpp"
#include "Animation.hpp"
#include "ScoreEntry.hpp"
#include <cstddef>

namespace th20 {
struct Context;
using ItemRewardPopupEntry = ScoreEntry;
// Native SmallScoreInf owns two arrays of eighteen records. Enqueue cycles
// through the first ten slots of the first array.
struct ItemRewardPopupQueue : TaskInfo {
    std::int32_t field_10, current, field_18;
    Animation animation_1c;
    ScoreEntry entries[18];
    ScoreEntry secondary_entries[18];
    std::int32_t view_index;
    Context* context;
    ItemRewardPopupQueue() noexcept;
    ~ItemRewardPopupQueue() override;
    void enable() override;
    void enqueue(const Vector3* position, std::int32_t amount, std::uint32_t color);
};
#if defined(_M_IX86)
static_assert(sizeof(ItemRewardPopupQueue) == 0xf98);
static_assert(offsetof(ItemRewardPopupQueue, current) == 0x14);
static_assert(offsetof(ItemRewardPopupQueue, animation_1c) == 0x1c);
static_assert(offsetof(ItemRewardPopupQueue, entries) == 0x600);
static_assert(offsetof(ItemRewardPopupQueue, secondary_entries) == 0xac8);
static_assert(offsetof(ItemRewardPopupQueue, view_index) == 0xf90);
static_assert(offsetof(ItemRewardPopupQueue, context) == 0xf94);
#endif
ItemRewardPopupQueue* item_reward_popup_queue(std::int32_t index);
}
