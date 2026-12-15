// Original 32B Window/frame dispatch leaf at 0x004193C0.
// Calls the real process frame update when present, then the CardInf clock.
#include "NativeCardClockViews.hpp"
#include "NativeWindowFrameClockView.hpp"
namespace th20 {
void __cdecl window_frame_clock_dispatch() {
    if (native_frame_device_5c4a00)
        native_frame_device_5c4a00->sample_frame_rate();
    card_clock_update();
}
}
