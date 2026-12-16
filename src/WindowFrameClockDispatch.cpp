// Per-frame clock dispatch (0x004193C0): samples the frame rate when the
// FPS task exists, then advances the CardInf clock.
#include "CardClock.hpp"
#include "FPSInf.hpp"
namespace th20 {
void __cdecl window_frame_clock_dispatch() {
    if (current_fps)
        current_fps->sample_frame_rate();
    card_clock_update();
}
}
