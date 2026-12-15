#pragma once
#include "Timer.hpp"
#include "Vector2.hpp"
#include "Vector3.hpp"
#include <cstddef>
namespace th20 {
struct PlayerOption;
} // namespace th20

// Native global weapon base; all 30 slots are corroborated by concrete tables.
class StoneBaseInf {
public:
    virtual void reset();
    virtual void initialize_main();
    virtual void shoot_main(int,int,int);
    virtual void shoot_focused(int,int,int);
    virtual void shoot_unfocused(int,int,int);
    virtual const th20::Vector2* focused_offset(int,int);
    virtual const th20::Vector2* unfocused_offset(int,int);
    virtual void activate_main();
    virtual void activate_focused();
    virtual void activate_unfocused();
    virtual void initialize_focused_option(th20::PlayerOption*,int);
    virtual void initialize_unfocused_option(th20::PlayerOption*,int);
    virtual void update_focused_option(th20::PlayerOption*,int);
    virtual void update_unfocused_option(th20::PlayerOption*,int);
    virtual void initialize_passive();
    virtual void CalcMain();
    virtual void update_focused();
    virtual void update_unfocused();
    virtual void CalcSub();
    virtual int script_variant();
    virtual void start_phase();
    virtual int OnStoneAttack();
    virtual int end_phase();
    virtual int cancel_phase();
    virtual const th20::FVector* phase_position();
    virtual int shot_script_index();
    virtual std::uint8_t phase_active();
    virtual bool unfocused_shooting();
    virtual bool focused_shooting();
    virtual std::uint8_t passive_active();
    std::int32_t stone_id,unread_word,role;
    std::uint32_t unread_reset_flag;
    th20::Timer phase_timer,shot_idle_timer;
    std::uint8_t active,passive;
    StoneBaseInf();
    ~StoneBaseInf();
    void set_passive(std::uint8_t value);
    void set_role(std::int32_t value);
    void set_stone_id(std::int32_t value);
};
namespace th20 {
using Weapon = ::StoneBaseInf;
#if defined(_M_IX86)
static_assert(sizeof(Weapon)==0x38);
static_assert(offsetof(Weapon,phase_timer)==0x14);
static_assert(offsetof(Weapon,shot_idle_timer)==0x24);
static_assert(offsetof(Weapon,active)==0x34);
static_assert(offsetof(Weapon,passive)==0x35);
#endif

}
