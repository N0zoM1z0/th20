// Original WindowState active PresentSleep getter at 0x0041CA50 (31 bytes).
// present_sleep_profile selects one of the four 12-byte present_sleep
// entries.
#include "WindowState.hpp"
namespace th20 {
WindowState::PresentSleep* WindowState::active_present_sleep() {
    return &present_sleep[present_sleep_profile];
}
}
