#pragma once
#include "Weapon.hpp"
#include "AnimationHandle.hpp"

// Native diagnostic identity, 0x40-byte allocation and thirty-slot vtable.
class StoneBlueReimu2Inf : public th20::Weapon {
public:
    th20::AnimationHandle phase_animation;
    float phase_y = 0.0f;

    StoneBlueReimu2Inf() = default;
    void reset() override;
    void shoot_main(int, int, int) override;
    void shoot_focused(int, int, int) override;
    void shoot_unfocused(int, int, int) override;
    const th20::Vector2* focused_offset(int, int) override;
    const th20::Vector2* unfocused_offset(int, int) override;
    void initialize_passive() override;
    int script_variant() override;
    void start_phase() override;
    int OnStoneAttack() override;
    int end_phase() override;
    int cancel_phase() override;
};

// Native diagnostic identity, 0x40-byte allocation and thirty-slot vtable.
class StoneBlueMarisa2Inf : public th20::Weapon {
public:
    th20::AnimationHandle phase_animation;
    float phase_y = 0.0f;

    StoneBlueMarisa2Inf() = default;
    void reset() override;
    void shoot_main(int, int, int) override;
    void shoot_focused(int, int, int) override;
    void shoot_unfocused(int, int, int) override;
    const th20::Vector2* focused_offset(int, int) override;
    const th20::Vector2* unfocused_offset(int, int) override;
    void initialize_passive() override;
    int script_variant() override;
    void start_phase() override;
    int OnStoneAttack() override;
    int end_phase() override;
    int cancel_phase() override;
};

namespace th20 {
using StoneBlueReimu2Inf = ::StoneBlueReimu2Inf;
using StoneBlueMarisa2Inf = ::StoneBlueMarisa2Inf;
// Shared native phase length computed from the primary PlayerRecord.
std::int32_t weapon_phase_duration();

#if defined(_M_IX86)
static_assert(sizeof(StoneBlueReimu2Inf) == 0x40);
static_assert(sizeof(StoneBlueMarisa2Inf) == 0x40);
static_assert(offsetof(StoneBlueReimu2Inf, phase_animation) == 0x38);
static_assert(offsetof(StoneBlueReimu2Inf, phase_y) == 0x3c);
#endif
}
