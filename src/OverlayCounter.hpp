#pragma once

#include <cstddef>
#include <cstdint>

namespace th20 {
struct FVector;

// 8-byte member of the Overlay at offset 0x38. Reward accounting uses signed
// comparisons and wrapping addition. add_reward is implemented in Item.cpp
// and forwards threshold rewards to the Item controller.
struct OverlayCounter {
    std::int32_t current;
    std::int32_t threshold;

    OverlayCounter() noexcept;
    void reset();
    void add_reward(const FVector*,std::int32_t,std::int32_t);
};

static_assert(sizeof(OverlayCounter) == 8);
static_assert(offsetof(OverlayCounter, current) == 0);
static_assert(offsetof(OverlayCounter, threshold) == 4);

} // namespace th20
