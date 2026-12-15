// ScreenInf factory (0x004250F0): allocates a 0x44-byte task with the
// screen allocator.
#include "ScreenInf.hpp"
#include "DiagnosticAllocator.hpp"
#include "ScreenFactory.hpp"
namespace th20 {
// Allocation label carrying the source path.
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
