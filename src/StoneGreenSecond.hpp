#pragma once
#include "Weapon.hpp"
#include "AnimationHandle.hpp"
#include "Interpolation.hpp"

// The two native second green-stone types use different orders for the
// phase position, radius and interpolation at the end of their 0x98 bytes.
class StoneGreenReimu2Inf : public th20::Weapon {
public:
    th20::AnimationHandle phase_animation;
    th20::Timer phase_timer, secondary_timer;
    th20::Vector3 center;
    float radius;
    th20::FloatInterpolation radius_curve;

    StoneGreenReimu2Inf() noexcept;
    void reset() override;
    void shoot_main(int, int, int) override;
    void shoot_focused(int, int, int) override;
    void shoot_unfocused(int, int, int) override;
    const th20::Vector2* focused_offset(int, int) override;
    const th20::Vector2* unfocused_offset(int, int) override;
    void initialize_passive() override;
    void update_passive() override;
    int script_variant() override;
    void start_phase() override;
    int update_phase() override;
    int end_phase() override;
    int cancel_phase() override;
    const th20::Vector3* phase_position() override;
    int shot_script_index() override;
    std::uint8_t phase_active() override;
    bool unfocused_shooting() override;
    bool focused_shooting() override;
    std::uint8_t passive_active() override;
};

class StoneGreenMarisa2Inf : public th20::Weapon {
public:
    th20::AnimationHandle phase_animation;
    th20::Timer phase_timer, secondary_timer;
    float radius;
    th20::FloatInterpolation radius_curve;
    th20::Vector3 center;

    StoneGreenMarisa2Inf() noexcept;
    void reset() override;
    void shoot_main(int, int, int) override;
    void shoot_focused(int, int, int) override;
    void shoot_unfocused(int, int, int) override;
    const th20::Vector2* focused_offset(int, int) override;
    const th20::Vector2* unfocused_offset(int, int) override;
    void initialize_passive() override;
    void update_passive() override;
    int script_variant() override;
    void start_phase() override;
    int update_phase() override;
    int end_phase() override;
    int cancel_phase() override;
    const th20::Vector3* phase_position() override;
    int shot_script_index() override;
    std::uint8_t phase_active() override;
    bool unfocused_shooting() override;
    bool focused_shooting() override;
    std::uint8_t passive_active() override;
};

#if defined(_M_IX86)
static_assert(sizeof(StoneGreenReimu2Inf)==0x98);
static_assert(sizeof(StoneGreenMarisa2Inf)==0x98);
static_assert(offsetof(StoneGreenReimu2Inf,center)==0x5c);
static_assert(offsetof(StoneGreenReimu2Inf,radius)==0x68);
static_assert(offsetof(StoneGreenReimu2Inf,radius_curve)==0x6c);
static_assert(offsetof(StoneGreenMarisa2Inf,radius)==0x5c);
static_assert(offsetof(StoneGreenMarisa2Inf,radius_curve)==0x60);
static_assert(offsetof(StoneGreenMarisa2Inf,center)==0x8c);
#endif
