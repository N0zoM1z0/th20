#pragma once
// Actual BombBaseInf-derived object and independent, non-allocating view methods.
#include "Bomb.hpp"
#include "AnimationHandle.hpp"
#include "Angle.hpp"
#include "Vector3.hpp"
#include <cstdint>
namespace th20 {
class SprtInf;
std::int32_t __cdecl bomb_pulse_animation_callback_478380(SprtInf* animation);
struct NativeBombEffectHandleView : AnimationHandle {
    void bind_owner_450850(void* owner);
};
struct NativeBombPlayerView {
    void set_invulnerability_479060(std::int32_t frames);
    void mark_bomb_used_4790a0();
};
struct NativeBombEnemyCounterView {
    void advance_477f40(std::int32_t delta);
};
class BombMarisaAInf : public BombBaseInf {
public:
    FVector spawn_position;
    Angle spawn_heading;
    AnimationHandle pulse_handle;
    BombMarisaAInf();
    ~BombMarisaAInf() override = default;
    std::int32_t start(std::int32_t index) override;
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t finish() override;
};
#if defined(_M_IX86)
static_assert(sizeof(BombBaseInf)==0xb8);
static_assert(sizeof(BombMarisaAInf)==0xcc);
#endif
}
