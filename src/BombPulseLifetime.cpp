#include "NativeBombPulseViews.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "NativeCardFinishViews.hpp"

namespace th20 {


std::int32_t NativeBombPulse::draw() {
    return 1;
}

std::int32_t NativeBombPulse::finish() {
    cancel_animation_handle(handle_74);
    cancel_animation_handle(pulse_handle);
    process_allocator->release_object<Bomb>(this);
    return 0;
}

template NativeBombPulse* DiagnosticAllocator::allocate_object<NativeBombPulse>(const char*);

Bomb* __cdecl create_marisa_bomb(std::int32_t) {
    return process_allocator->allocate_object<NativeBombPulse>(
        R"(D:\cygwin\home\zun\prog\th20\src\game\bomb_marisaa.cpp:172 BombMarisaAInf)");
}

} // namespace th20
