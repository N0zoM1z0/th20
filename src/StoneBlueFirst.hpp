#pragma once
#include "Weapon.hpp"

#define TH20_DECLARE_BLUE_FIRST(Name) \
class Name : public th20::Weapon { \
public: \
    Name() = default; \
    void shoot_main(int, int, int) override; \
    void shoot_focused(int, int, int) override; \
    void shoot_unfocused(int, int, int) override; \
    const th20::Vector2* focused_offset(int, int) override; \
    const th20::Vector2* unfocused_offset(int, int) override; \
    void initialize_focused_option(th20::PlayerOption*, int) override; \
    void initialize_unfocused_option(th20::PlayerOption*, int) override; \
    void initialize_passive() override; \
    int script_variant() override; \
    void start_phase() override; \
    int OnStoneAttack() override; \
    std::uint8_t passive_active() override; \
};

TH20_DECLARE_BLUE_FIRST(StoneBlueReimuInf)
TH20_DECLARE_BLUE_FIRST(StoneBlueMarisaInf)
#undef TH20_DECLARE_BLUE_FIRST

#if defined(_M_IX86)
static_assert(sizeof(StoneBlueReimuInf) == 0x38);
static_assert(sizeof(StoneBlueMarisaInf) == 0x38);
#endif
