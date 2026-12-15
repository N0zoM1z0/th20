#pragma once
#include "Weapon.hpp"
#include "AnimationHandle.hpp"
#include "DamageHandle.hpp"
#include <array>

#define TH20_DECLARE_YELLOW_FIRST(Name) \
class Name : public th20::Weapon { \
public: \
    th20::Timer auxiliary_timer; \
    Name() = default; \
    void reset() override; \
    void shoot_main(int, int, int) override; \
    void shoot_focused(int, int, int) override; \
    void shoot_unfocused(int, int, int) override; \
    const th20::Vector2* focused_offset(int, int) override; \
    const th20::Vector2* unfocused_offset(int, int) override; \
    void activate_main() override; \
    void activate_focused() override; \
    void activate_unfocused() override; \
    void initialize_passive() override; \
    int script_variant() override; \
    void start_phase() override; \
    int OnStoneAttack() override; \
    int end_phase() override; \
    int cancel_phase() override; \
    void update_options(int count); \
    th20::Timer& phase_timer_ref(); \
};

class StoneYellowReimuInf : public th20::Weapon {
public:
    th20::Timer auxiliary_timer;
    StoneYellowReimuInf() = default;
    void reset() override;
    void shoot_main(int, int, int) override;
    void shoot_focused(int, int, int) override;
    void shoot_unfocused(int, int, int) override;
    const th20::Vector2* focused_offset(int, int) override;
    const th20::Vector2* unfocused_offset(int, int) override;
    void activate_main() override;
    void activate_focused() override;
    void activate_unfocused() override;
    void initialize_focused_option(th20::PlayerOption*,int) override;
    void initialize_unfocused_option(th20::PlayerOption*,int) override;
    void initialize_passive() override;
    int script_variant() override;
    void start_phase() override;
    int OnStoneAttack() override;
    int end_phase() override;
    int cancel_phase() override;
    void update_options(int count);
    th20::Timer& phase_timer_ref();
};
TH20_DECLARE_YELLOW_FIRST(StoneYellowMarisaInf)
#undef TH20_DECLARE_YELLOW_FIRST

#if defined(_M_IX86)
static_assert(sizeof(StoneYellowReimuInf)==0x48);
static_assert(sizeof(StoneYellowMarisaInf)==0x48);
static_assert(offsetof(StoneYellowReimuInf,auxiliary_timer)==0x38);
#endif
