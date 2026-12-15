#pragma once
// Original native 92B game-specific locked random-next and published byte.
// Non-owning, minimally observed 0x18B view; intermediate words unknown.
#include "GameRandom.hpp"
#include <cstdint>
#include <cstddef>
namespace th20 {
struct NativeRendererRandomPulse {
    std::uint32_t unknown_00;
    GameRandomEngine engine;
    std::uint32_t unknown_08,unknown_0c,unknown_10;
    std::uint32_t last_value;
    std::uint8_t random_byte();
};
static_assert(offsetof(NativeRendererRandomPulse,engine)==4);
static_assert(offsetof(NativeRendererRandomPulse,last_value)==0x14);
}
