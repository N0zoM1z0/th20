#pragma once
#include "Bomb.hpp"
#include "DamageHandle.hpp"
#include "EnemyHandle.hpp"

namespace th20 {


// Each original Reimu BombBaseInf object owns 24 independently animated orbs.
struct ReimuBombOrb {
    AnimationHandle animation;
    Motion motion;
    VectorInterpolation interpolation;
    std::int32_t active;
    Timer age;
    FVector displacement;
    EnemyHandle target;
    EnemyInf* target_enemy;
    std::int32_t ordinal;
    DamageHandle damage;
    std::int32_t retired;
    float angular_step;

    ReimuBombOrb();
    void initialize(std::int32_t index, const FVector& position, std::int32_t strength);
    void update();
    void retire();
};

struct ReimuBombOrbs {
    ReimuBombOrb entries[24];
    ReimuBombOrbs();
    void retire_all();
};

class BombReimuAInf : public BombBaseInf {
public:
    ReimuBombOrbs orbs;
    BombReimuAInf();
    ~BombReimuAInf() override = default;
    std::int32_t start(std::int32_t index) override;
    std::int32_t update() override;
    std::int32_t draw() override;
    std::int32_t finish() override;
};

#if defined(_M_IX86)
static_assert(sizeof(ReimuBombOrb)==0xd8);
static_assert(offsetof(ReimuBombOrb, motion)==4);
static_assert(offsetof(ReimuBombOrb, interpolation)==0x4c);
static_assert(offsetof(ReimuBombOrb, age)==0xa4);
static_assert(offsetof(ReimuBombOrb, damage)==0xcc);
static_assert(sizeof(BombReimuAInf)==0x14f8);
#endif

} // namespace th20
