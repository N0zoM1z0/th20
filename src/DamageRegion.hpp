#pragma once

#include "Motion.hpp"
#include "Vector2.hpp"
#include "Timer.hpp"
#include "IntrusiveLink.hpp"
#include "Identifier32.hpp"
#include "DamageHandle.hpp"
#include <cstddef>
#include <cstdint>

namespace th20 {
struct DamageRegionFlags {
    union {
        std::uint32_t bits;
        struct {
            std::uint32_t active:1;
            std::uint32_t kind:3;
            std::uint32_t bit4:1;
            std::uint32_t bit5:1;
            std::uint32_t bit6:1;
            std::uint32_t reserved:25;
        } fields;
    };
};
// Opaque native owner, corroborated by allocation and dispatch consumers.
struct Context;
class ShotInf;
class HitInf {
public:
    IntrusiveLink<HitInf> link;
    DamageRegionFlags flags;
    float radius_a, radius_b, radius_growth;
    Angle angle;
    float angular_velocity;
    Vector2 dimensions;
    Motion motion;
    Timer timer;
    DamageHandle identifier;
    std::int32_t shot_id, damage, accumulated_damage, damage_limit, hit_interval;
    Identifier32 target;
    std::int32_t cooldown, group;
    Identifier32 animation;
    std::int32_t callback_index, sides, view_index;
    Context* context;

    HitInf() noexcept;
    ShotInf* player_shot();
    void update();
    // Retirement detaches before clearing the identifier and conditionally
    // releases heap storage through the actual Context controller.
    void retire();
    void select_context(std::int32_t index);
    bool intersects(const FVector* center,const Vector2* size,float direction,float radius);
    FVector& position();
    Context* context_value();
    bool is_heap();
    std::uint32_t configure_rectangle(const FVector&,float,float,float,std::int32_t,std::int32_t);
    std::uint32_t configure_circle(const FVector&,float,float,std::int32_t,std::int32_t);
    void set_angle(float value);
    void set_dimensions(const Vector2& value);
    void set_damage(std::int32_t value);
    void set_position(const FVector&);
    std::int32_t accumulated_damage_value() const;
    void set_length(float value);
    void set_beam_angle(float value);
    std::int32_t damage_value() const;
    float width_value() const;
    void set_hit_interval(std::int32_t value);
    void set_damage_limit(std::int32_t value);
    void set_callback_index(std::int32_t value);
    void set_shot_id(std::int32_t value);
    void enable_flag4();
    void set_bit6(std::uint32_t value);
    void set_speed(float value);
    void set_motion(const Motion& value);
};

static_assert(sizeof(DamageRegionFlags) == 4);
static_assert(sizeof(void*) != 4 || sizeof(HitInf) == 196);
static_assert(sizeof(void*) != 4 || offsetof(HitInf, flags) == 0x14);
static_assert(sizeof(void*) != 4 || offsetof(HitInf, motion) == 0x34);
static_assert(sizeof(void*) != 4 || offsetof(HitInf, timer) == 0x7c);
static_assert(sizeof(void*) != 4 || offsetof(HitInf, identifier) == 0x8c);
static_assert(sizeof(void*) != 4 || offsetof(HitInf, context) == 0xc0);

} // namespace th20
