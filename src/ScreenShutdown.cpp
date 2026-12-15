// Releases a ScreenInf when its scheduler entry shuts down (0x00425070).
#include "ScreenInf.hpp"
#include "DiagnosticAllocator.hpp"
namespace th20 {
std::int32_t __cdecl screen_shutdown(void* screen) {
    process_allocator->release_object(static_cast<TaskInf*>(static_cast<ScreenInf*>(screen)));
    // The original clears the local argument after release.
    screen=nullptr;
    return 0;
}
}
