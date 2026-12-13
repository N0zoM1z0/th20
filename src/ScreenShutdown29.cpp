// Native ScreenInf scheduler shutdown bridge 0x00425070.
#include "NativeScreenEffect.hpp"
#include "DiagnosticAllocator.hpp"
namespace th20 {
std::int32_t __cdecl screen_shutdown_425070(void* screen) {
    process_allocator->release_object(static_cast<TaskInfo*>(static_cast<ScreenInf*>(screen)));
    // The original release protocol explicitly invalidates its local argument.
    screen=nullptr;
    return 0;
}
}
