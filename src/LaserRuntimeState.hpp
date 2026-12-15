#pragma once

#include "Vector2.hpp"
#include "Vector3.hpp"
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace th20 {

// Native 0x3C LaserDataInf-owned runtime geometry/state allocated by 0x004C7FD0.
struct LaserRuntimeFlags { std::uint32_t word; };

// The class key and the pointer word make /sdl pre-clear the allocation with
// __autoclassinit2, as the native factory does. No TH20 code reads +0x30 or
// +0x34; a pointer at either offset emits identical bytes.
class LaserHitDataInf {
public:
    FVector center;
    FVector unread_vector;
    Vector2 size;
    float unread_scalar, angle, motion_direction, speed;
    void* unread_pointer;
    std::uint32_t unread_word;
    LaserRuntimeFlags flags;

    LaserHitDataInf() noexcept;
};
static_assert(sizeof(LaserRuntimeFlags)==4);
static_assert(sizeof(LaserHitDataInf)==0x3c);
static_assert(offsetof(LaserHitDataInf,flags)==0x38);
static_assert(std::is_trivially_destructible_v<LaserHitDataInf>);
static_assert(offsetof(LaserHitDataInf,unread_vector)==0x0c);
static_assert(offsetof(LaserHitDataInf,size)==0x18);


} // namespace th20
