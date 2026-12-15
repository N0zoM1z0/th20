// Original 81B ScreenInf factory at 0x004250F0. This allocates a real
// 0x44B task owner via the separately recovered screen-specific allocator.
#include "NativeScreenEffect.hpp"
#include "DiagnosticAllocator.hpp"
#include "NativeScreenFactoryViews.hpp"
namespace th20 {
// Native data label with genuine original source path; not a code/padding shim.
const char screen_allocator_label[] =
    "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\screen.cpp:580 ScreenInf";
ScreenInf* __cdecl screen_factory(std::int32_t mode,
    std::uint32_t p1,std::uint32_t p2,std::uint32_t p3,std::uint32_t p4,
    std::int32_t priority,std::uint32_t view) {
    ScreenInf* effect=
        process_allocator->allocate_object<ScreenInf>(
            screen_allocator_label);
    if (!effect) return nullptr;
    effect->point_index=view;
    effect->initialize(mode,p1,p2,p3,p4,priority);
    return effect;
}
}
