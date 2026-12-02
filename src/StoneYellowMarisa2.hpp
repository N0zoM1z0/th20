#pragma once
#include "Weapon.hpp"
#include "AnimationHandle.hpp"
#include <array>

namespace th20 {
class StoneYellowMarisa2Inf : public Weapon {
public:
    Timer shot_timer;
    Timer cancel_timer;
    std::int32_t cancel_delay;
    StoneYellowMarisa2Inf() noexcept;
    void reset() override;
    void shoot_main(int, int, int) override;
    void shoot_focused(int, int, int) override;
    void shoot_unfocused(int, int, int) override;
    const Vector2* focused_offset(int, int) override;
    const Vector2* unfocused_offset(int, int) override;
    void activate_main() override;
    void activate_focused() override;
    void activate_unfocused() override;
    void initialize_focused_option(PlayerOption*, int) override;
    void initialize_unfocused_option(PlayerOption*, int) override;
    void initialize_passive() override;
    void update_main() override;
    void update_passive() override;
    int script_variant() override;
    void start_phase() override;
    int update_phase() override;
    int end_phase() override;
    void update_unfocused_options(std::int32_t count);
};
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
