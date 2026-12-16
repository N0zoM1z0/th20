#include "SystemProtocol.hpp"
#include "Graphics.hpp"
#include "SprtCtrlInf.hpp"
#include "ClockScalar.hpp"
#include "SoundInf.hpp"

namespace th20 {
SprtID loading_transition_handles[3];
std::int32_t loading_transition_pending;

void Graphics::fail_load() {
    if (loading_transition_state == loading_transition::showing) {
        current_animation_pool->interrupt_handle(loading_transition_handles[0].value, 2);
        current_animation_pool->interrupt_handle(loading_transition_handles[1].value, 2);
        current_animation_pool->interrupt_handle(loading_transition_handles[2].value, 2);
        loading_transition_handles[0] = 0;
        loading_transition_handles[1] = 0;
        loading_transition_handles[2] = 0;
        loading_transition_state = loading_transition::failed;
    }
    if (loading_transition_pending != 0) loading_transition_pending = 0;
}

void Graphics::finish_load() {
    if (loading_transition_state == loading_transition::showing) {
        current_animation_pool->interrupt_handle(loading_transition_handles[0].value, 1);
        current_animation_pool->interrupt_handle(loading_transition_handles[1].value, 1);
        current_animation_pool->interrupt_handle(loading_transition_handles[2].value, 1);
        loading_transition_handles[0] = 0;
        loading_transition_handles[1] = 0;
        loading_transition_handles[2] = 0;
        loading_transition_state = loading_transition::idle;
    }
    if (loading_transition_pending != 0) loading_transition_pending = 0;
}

std::int32_t Graphics::fade_music(float seconds) {
    float duration;
    if (static_cast<float>(default_timer_clock) == 0.0f) {
        duration = seconds;
    } else if (static_cast<float>(default_timer_clock) > 1.0f) {
        duration = seconds;
    } else {
        duration = seconds / static_cast<float>(default_timer_clock);
    }
    { process_sound.enqueue(5, static_cast<std::int32_t>(duration), ""); }
    return 0;
}
}
