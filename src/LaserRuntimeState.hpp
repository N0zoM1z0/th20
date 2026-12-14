#pragma once

#include "Vector2.hpp"
#include "Vector3.hpp"
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace th20 {

// Native 0x3C Laser-owned runtime geometry/state allocated by 0x004C7FD0.
struct LaserRuntimeFlags { std::uint32_t word; };

// The class key and the pointer word make /sdl pre-clear the allocation with
// __autoclassinit2, as the native factory does. No TH20 code reads +0x30 or
// +0x34; a pointer at either offset emits identical bytes.
class LaserRuntimeState {
public:
    Vector3 vector_00;
    Vector3 vector_0c;
    Vector2 vector_18;
    float field_20, field_24, field_28, field_2c;
    void* field_30;
    std::uint32_t field_34;
    LaserRuntimeFlags flags;

    LaserRuntimeState() noexcept;
};
static_assert(sizeof(LaserRuntimeFlags)==4);
static_assert(sizeof(LaserRuntimeState)==0x3c);
static_assert(offsetof(LaserRuntimeState,flags)==0x38);
static_assert(std::is_trivially_destructible_v<LaserRuntimeState>);
static_assert(offsetof(LaserRuntimeState,vector_0c)==0x0c);
static_assert(offsetof(LaserRuntimeState,vector_18)==0x18);


} // namespace th20
