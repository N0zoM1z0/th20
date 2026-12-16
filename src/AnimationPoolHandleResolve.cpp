#include "IntrusiveListAnimation.hpp"
// SprtCtrlInf::getSprt(SprtID). The handle is passed as a four-byte word.
// Special IDs search two live-link lists with a predicate; normal IDs index
// the pool directly.
#include "SprtCtrlInf.hpp"
#include "Animation.hpp"
#include "AnimationHandle.hpp"
#include "SprtID.hpp"
#include <array>
#include <functional>
#include <cstdint>
#include <cstddef>

namespace th20 {
namespace {
using LinkPredicate = std::function<bool(IntrusiveLink<SprtInf>&)>;
// Only the first and second lists and the 0x48 slot stride are used here.
// The third list-shaped slot is a layout guess.
struct AnimationLookupList : IntrusiveList<SprtInf> {
    IntrusiveLink<SprtInf>* find_if(LinkPredicate predicate);
};
struct AnimationLookupGroup {
    AnimationLookupList first;
    AnimationLookupList second;
    AnimationLookupList unreviewed_third;
};
#if defined(_M_IX86)
static_assert(sizeof(AnimationLookupList) == 0x18);
static_assert(sizeof(AnimationLookupGroup) == 0x48);
static_assert(sizeof(PooledAnimation) == 0x600);
static_assert(offsetof(PooledAnimation, active) == 0x5f8);
static_assert(offsetof(SprtInf, handle) == 0x4c0);
#endif
}

static IntrusiveLink<SprtInf>* __fastcall find_link_with_predicate(
    IntrusiveLink<SprtInf>* first, LinkPredicate predicate) {
    IntrusiveLink<SprtInf>* current = first;
    while (current != nullptr) {
        if (predicate(*current)) return current;
        current = current->next_value();
    }
    return nullptr;
}

// Walks the list from its first link and returns the first link the predicate
// accepts. The predicate loop is a separate function.
IntrusiveLink<SprtInf>* AnimationLookupList::find_if(LinkPredicate predicate) {
    IntrusiveLink<SprtInf>* result;
    if (head.next_value()) {
        IntrusiveLink<SprtInf>* first = head.next_value();
        result = find_link_with_predicate(first, predicate);
    } else {
        result = nullptr;
    }
    return result;
}

SprtInf* SprtCtrlInf::getSprt(std::uint32_t raw_id) {
    // The argument is a SprtID passed as a uint32_t; the casts view the same
    // stack argument as a SprtID.
    IntrusiveLink<SprtInf>* selected;
    if (reinterpret_cast<SprtID&>(raw_id) == 0) return nullptr;
    if ((reinterpret_cast<SprtID&>(raw_id) & 0xffffu) == 0xffffu) {
        // Special IDs (low word 0xFFFF) search the two live-link lists. Each
        // search passes a four-byte capturing lambda as a 40-byte
        // std::function by value.
        for (std::int32_t index = 0; index < 1; ++index) {
            auto& groups = reinterpret_cast<std::array<AnimationLookupGroup, 1>&>(renderers);
            if ((selected = groups[index].first.find_if([raw_id](IntrusiveLink<SprtInf>& node) {
                return reinterpret_cast<const SprtID&>(node.node_value()->handle) ==
                       reinterpret_cast<const SprtID&>(raw_id);
            }))) return selected->node_value();
            auto& second_groups = reinterpret_cast<std::array<AnimationLookupGroup, 1>&>(renderers);
            if ((selected = second_groups[index].second.find_if([raw_id](IntrusiveLink<SprtInf>& node) {
                return reinterpret_cast<const SprtID&>(node.node_value()->handle) ==
                       reinterpret_cast<const SprtID&>(raw_id);
            }))) return selected->node_value();
        }
        reinterpret_cast<SprtID&>(raw_id) = 0;
    } else {
        // Normal IDs index the 0x600-byte PooledAnimation records in pool;
        // each record is checked through active and animation.handle.
        const std::uint32_t record_index = reinterpret_cast<SprtID&>(raw_id) & 0xffffu;
        auto& records_a = this->pool;
        if (!records_a[record_index].active) {
            reinterpret_cast<SprtID&>(raw_id) = 0;
            return nullptr;
        }
        auto& records_b = this->pool;
        if (reinterpret_cast<const SprtID&>(records_b[record_index].animation.handle) !=
            reinterpret_cast<SprtID&>(raw_id)) {
            reinterpret_cast<SprtID&>(raw_id) = 0;
            return nullptr;
        }
        auto& records_c = this->pool;
        return &records_c[record_index].animation;
    }
    return nullptr;
}
} // namespace th20
