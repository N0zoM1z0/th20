#pragma once

#include "AnimationHandle.hpp"
#include "EnemyHandle.hpp"
#include "IntrusiveLink.hpp"
#include "Timer.hpp"

#include <cstddef>
#include <cstdint>

namespace th20 {

extern const char stone_enemy_record_diagnostic_label[];

// One intrusive record owned by StoneEnemyCtrlInf::records. Its EnemyHandle,
// SprtID and Timer are anchored by the original constructor calls;
// the trailing words are initialized by the allocation path, not this ctor.
} // namespace th20

class StoneEnemyInf {
public:
    th20::IntrusiveLink<StoneEnemyInf> link;
    th20::EnemyHandle enemy_handle;
    th20::SprtID marker_animation;
    th20::Timer effect_timer;
    std::int32_t stone_class;
    std::int32_t level;

    StoneEnemyInf();
    th20::EnemyHandle& enemy_handle_ref();
    void Start(EnemyID origin, std::int32_t color);
    std::int32_t update();
    void retire();
};

namespace th20 {
using StoneEnemyRecord = ::StoneEnemyInf;

#if defined(_M_IX86)
static_assert(sizeof(StoneEnemyRecord) == 0x34);
static_assert(offsetof(StoneEnemyRecord, link) == 0x00);
static_assert(offsetof(StoneEnemyRecord, enemy_handle) == 0x14);
static_assert(offsetof(StoneEnemyRecord, marker_animation) == 0x18);
static_assert(offsetof(StoneEnemyRecord, effect_timer) == 0x1c);
static_assert(offsetof(StoneEnemyRecord, stone_class) == 0x2c);
static_assert(offsetof(StoneEnemyRecord, level) == 0x30);
#endif

} // namespace th20
