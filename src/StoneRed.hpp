#pragma once
#include "Weapon.hpp"

#define TH20_RED_SHARED(Name) \
    Name() = default; \
    void shoot_main(int, int, int) override; \
    void shoot_focused(int, int, int) override; \
    void shoot_unfocused(int, int, int) override; \
    const th20::Vector2* focused_offset(int, int) override; \
    const th20::Vector2* unfocused_offset(int, int) override; \
    void initialize_passive() override; \
    void start_phase() override; \
    int OnStoneAttack() override;

class StoneRedReimuInf : public th20::Weapon {
public:
    TH20_RED_SHARED(StoneRedReimuInf)
    std::uint8_t passive_active() override;
};
class StoneRedMarisaInf : public th20::Weapon {
public:
    TH20_RED_SHARED(StoneRedMarisaInf)
    std::uint8_t passive_active() override;
};
class StoneRedReimu2Inf : public th20::Weapon {
public:
    TH20_RED_SHARED(StoneRedReimu2Inf)
    int script_variant() override;
};
class StoneRedMarisa2Inf : public th20::Weapon {
public:
    TH20_RED_SHARED(StoneRedMarisa2Inf)
};
#undef TH20_RED_SHARED

#if defined(_M_IX86)
static_assert(sizeof(StoneRedReimuInf) == 0x38);
static_assert(sizeof(StoneRedMarisaInf) == 0x38);
static_assert(sizeof(StoneRedReimu2Inf) == 0x38);
static_assert(sizeof(StoneRedMarisa2Inf) == 0x38);
#endif
