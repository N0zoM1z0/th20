#pragma once
// Four-byte handle generation counter, stored as SprtCtrlInf::generation.
#include "AnimationHandle.hpp"
#include <cstdint>
#include <cstddef>
namespace th20 {
class SprtInf;
struct HandleGeneration {
    std::uint32_t value;
    HandleGeneration() noexcept : value(0) {}
    std::uint32_t operator++(int ignored);
    void operator&=(std::uint32_t mask);
    bool slot_matches(int input);
    std::uint32_t generation_bits(int bits);
};
static_assert(sizeof(HandleGeneration)==4);
} // namespace th20
