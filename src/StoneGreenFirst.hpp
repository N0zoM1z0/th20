#pragma once
#include "Weapon.hpp"
#include "AnimationHandle.hpp"

#define TH20_DECLARE_GREEN_FIRST(Name) \
class Name : public th20::Weapon { \
public: \
    th20::SprtID phase_animation; \
    th20::Timer unread_first_timer, unread_second_timer; \
    Name() = default; \
    void reset() override; \
    void shoot_main(int, int, int) override; \
    void shoot_focused(int, int, int) override; \
    void shoot_unfocused(int, int, int) override; \
    const th20::Vector2* focused_offset(int, int) override; \
    const th20::Vector2* unfocused_offset(int, int) override; \
    void initialize_focused_option(th20::PlayerOption*, int) override; \
    void initialize_passive() override; \
    int script_variant() override; \
    void start_phase() override; \
    int OnStoneAttack() override; \
    int end_phase() override; \
    int cancel_phase() override; \
    th20::Timer& phase_timer_ref(); \
};

TH20_DECLARE_GREEN_FIRST(StoneGreenReimuInf)
TH20_DECLARE_GREEN_FIRST(StoneGreenMarisaInf)
#undef TH20_DECLARE_GREEN_FIRST

#if defined(_M_IX86)
static_assert(sizeof(StoneGreenReimuInf) == 0x5c);
static_assert(sizeof(StoneGreenMarisaInf) == 0x5c);
static_assert(offsetof(StoneGreenReimuInf, phase_animation) == 0x38);
static_assert(offsetof(StoneGreenMarisaInf, unread_second_timer) == 0x4c);
#endif
