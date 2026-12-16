// WindowState seconds clock (0x0041CB10).
#include "WindowState.hpp"
#include "LockRegistry.hpp"
#include <windows.h>
#include <mmsystem.h>
#include <mutex>
#include <cstdint>
// The two-double correction table (0.0, 2^32) at 0x0056CDD0 converts a
// signed 32-bit timeGetTime sample to unsigned milliseconds across wrap.
namespace th20 {
double WindowState::current_seconds() {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(5));
    // Shared by the performance-counter and timeGetTime paths.
    double elapsed;
    if (window_state.performance_frequency.value != 0) {
        LARGE_INTEGER stamp;
        QueryPerformanceCounter(&stamp);
        elapsed =
            static_cast<double>(stamp.QuadPart - static_cast<std::int64_t>(window_state.performance_origin.value))/
            static_cast<double>(window_state.performance_frequency.value);
        if (elapsed < window_state.clock_offset)
            window_state.clock_offset = elapsed;
        return elapsed - window_state.clock_offset;
    } else {
        const std::int32_t millis=static_cast<std::int32_t>(timeGetTime());
        static const double correction[2]={0.0,4294967296.0};
        const double timestamp=static_cast<double>(millis)+correction[static_cast<std::uint32_t>(millis)>>31];
        if(timestamp < window_state.clock_offset)
            window_state.clock_offset=timestamp;
        elapsed=window_state.clock_offset*1000.0;
        elapsed=(timestamp-elapsed)/1000.0;
        return elapsed;
    }
}
}
