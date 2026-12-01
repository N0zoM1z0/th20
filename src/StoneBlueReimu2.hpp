#pragma once
#include "Weapon.hpp"
#include "AnimationHandle.hpp"

namespace th20 {

// Native diagnostic identity, 0x40-byte allocation and thirty-slot vtable.
class StoneBlueReimu2Inf : public Weapon {
public:
    AnimationHandle phase_animation;
    float phase_y;

    StoneBlueReimu2Inf() noexcept;
    void reset() override;
    void shoot_main(int, int, int) override;
    void shoot_focused(int, int, int) override;
    void shoot_unfocused(int, int, int) override;
    const Vector2* focused_offset(int, int) override;
    const Vector2* unfocused_offset(int, int) override;
    void initialize_passive() override;
    int script_variant() override;
    void start_phase() override;
    int update_phase() override;
    int end_phase() override;
    int cancel_phase() override;
};

// Shared native phase length computed from the primary PlayerRecord.
std::int32_t weapon_phase_duration();

#if defined(_M_IX86)
static_assert(sizeof(StoneBlueReimu2Inf) == 0x40);
static_assert(offsetof(StoneBlueReimu2Inf, phase_animation) == 0x38);
static_assert(offsetof(StoneBlueReimu2Inf, phase_y) == 0x3c);
#endif
}
