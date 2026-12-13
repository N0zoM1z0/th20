#pragma once
// The renderer storage owns this four-byte generation counter at +0x07D40E88.
#include "AnimationRuntimeOwner.hpp"
#include "AnimationHandle.hpp"
#include <cstdint>
#include <cstddef>
namespace th20 {
class Animation;
struct NativeGenerationPool {
    std::uint32_t value;
    NativeGenerationPool() noexcept : value(0) {}
    std::uint32_t operator++(int ignored);
    void operator&=(std::uint32_t mask);
    bool slot_matches_449430(int input);
    std::uint32_t generation_bits_4493e0(int bits);
};
static_assert(sizeof(NativeGenerationPool)==4);
} // namespace th20
