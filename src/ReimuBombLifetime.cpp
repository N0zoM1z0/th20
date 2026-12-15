#include "ReimuBomb.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "NativeCardFinishViews.hpp"

namespace th20 {

ReimuBombOrb::ReimuBombOrb()
    : active(0), target_enemy(nullptr), ordinal(0), retired(0), angular_step(0.0f) {}

ReimuBombOrbs::ReimuBombOrbs() = default;

BombReimuAInf::BombReimuAInf() = default;

void ReimuBombOrbs::retire_all() {
    for (std::int32_t index = 0; index < 24; ++index)
        entries[index].retire();
}

std::int32_t BombReimuAInf::draw() { return 1; }

std::int32_t BombReimuAInf::finish() {
    orbs.retire_all();
    cancel_animation_handle(bomb_animation);
    process_allocator->release_object<BombBaseInf>(this);
    return 0;
}

template BombReimuAInf* DiagnosticAllocator::allocate_object<BombReimuAInf>(const char*);

BombBaseInf* __cdecl create_reimu_bomb(std::int32_t) {
    return process_allocator->allocate_object<BombReimuAInf>(
        R"(D:\cygwin\home\zun\prog\th20\src\game\bomb_reimua.cpp:295 BombReimuAInf)");
}

} // namespace th20
