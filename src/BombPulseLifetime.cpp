#include "NativeBombPulseViews.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "NativeCardFinishViews.hpp"

namespace th20 {


std::int32_t BombMarisaAInf::draw() {
    return 1;
}

std::int32_t BombMarisaAInf::finish() {
    cancel_animation_handle(bomb_animation);
    cancel_animation_handle(pulse_handle);
    process_allocator->release_object<BombBaseInf>(this);
    return 0;
}

template BombMarisaAInf* DiagnosticAllocator::allocate_object<BombMarisaAInf>(const char*);

BombBaseInf* __cdecl create_marisa_bomb(std::int32_t) {
    return process_allocator->allocate_object<BombMarisaAInf>(
        R"(D:\cygwin\home\zun\prog\th20\src\game\bomb_marisaa.cpp:172 BombMarisaAInf)");
}

} // namespace th20
