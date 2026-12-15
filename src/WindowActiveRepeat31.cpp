// Original WindowState active PresentSleep getter at 0x0041CA50 (31 bytes).
// present_sleep_profile at +0x2100 selects one of four 12-byte entries
// beginning at +0x2104.
#include "WindowState.hpp"
namespace th20 {
WindowState::PresentSleep* WindowState::active_present_sleep() {
    return &present_sleep[present_sleep_profile];
}
}
