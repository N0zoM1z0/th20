#include "ReimuBomb.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "NativeCardFinishViews.hpp"

namespace th20 {

ReimuBombOrb::ReimuBombOrb()
    : active(0), target_enemy(nullptr), ordinal(0), retired(0), angular_step(0.0f) {}

ReimuBombOrbs::ReimuBombOrbs() = default;

ReimuBomb::ReimuBomb() = default;

void ReimuBombOrbs::retire_all() {
    for (std::int32_t index = 0; index < 24; ++index)
        entries[index].retire();
}

std::int32_t ReimuBomb::draw() { return 1; }

std::int32_t ReimuBomb::finish() {
    orbs.retire_all();
    cancel_animation_handle(handle_74);
    process_allocator->release_object<Bomb>(this);
    return 0;
}

template ReimuBomb* DiagnosticAllocator::allocate_object<ReimuBomb>(const char*);

Bomb* __cdecl create_reimu_bomb(std::int32_t) {
    return process_allocator->allocate_object<ReimuBomb>(
        R"(D:\cygwin\home\zun\prog\th20\src\game\bomb_reimua.cpp:295 BombReimuAInf)");
}

} // namespace th20
