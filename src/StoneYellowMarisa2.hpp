#pragma once
#include "Weapon.hpp"
#include "AnimationHandle.hpp"
#include <array>

class StoneYellowMarisa2Inf : public th20::Weapon {
public:
    th20::Timer shot_timer;
    th20::Timer cancel_timer;
    std::int32_t cancel_delay = 0;
    StoneYellowMarisa2Inf() = default;
    void reset() override;
    void shoot_main(int, int, int) override;
    void shoot_focused(int, int, int) override;
    void shoot_unfocused(int, int, int) override;
    const th20::Vector2* focused_offset(int, int) override;
    const th20::Vector2* unfocused_offset(int, int) override;
    void activate_main() override;
    void activate_focused() override;
    void activate_unfocused() override;
    void initialize_focused_option(th20::PlayerOption*, int) override;
    void initialize_unfocused_option(th20::PlayerOption*, int) override;
    void initialize_passive() override;
    void update_main() override;
    void update_passive() override;
    int script_variant() override;
    void start_phase() override;
    int update_phase() override;
    int end_phase() override;
    void update_unfocused_options(std::int32_t count);
};
namespace th20 {
using StoneYellowMarisa2Inf = ::StoneYellowMarisa2Inf;
extern std::array<AnimationHandle,4> yellow_marisa2_phase_animations;
struct DamageHandle;
extern std::array<DamageHandle,4> yellow_marisa2_damage_handles;
std::int32_t weapon_phase_duration();
#if defined(_M_IX86)
static_assert(sizeof(StoneYellowMarisa2Inf)==0x5c);
static_assert(offsetof(StoneYellowMarisa2Inf,shot_timer)==0x38);
static_assert(offsetof(StoneYellowMarisa2Inf,cancel_timer)==0x48);
static_assert(offsetof(StoneYellowMarisa2Inf,cancel_delay)==0x58);
#endif
}
