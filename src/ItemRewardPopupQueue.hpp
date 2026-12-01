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
class ItemRewardPopupQueue : public TaskInfo {
public:
    AnimationFile* animation_file;
    std::int32_t current, field_18;
    Animation animation_1c;
    ScoreEntry entries[18];
    ScoreEntry secondary_entries[18];
    std::int32_t view_index;
    Context* context;
    ItemRewardPopupQueue() noexcept;
    ~ItemRewardPopupQueue() override;
    void enable() override;
    std::int32_t initialize(std::int32_t index);
    void select_context(std::int32_t index);
    std::int32_t tick();
    std::int32_t draw();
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
ItemRewardPopupQueue* create_item_reward_popup_queue(std::int32_t index);
}
