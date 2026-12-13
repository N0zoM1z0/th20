#include "Graphics.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "ClockScalar.hpp"
#include "SoundInf.hpp"

namespace th20 {
AnimationHandle loading_transition_handles[3];
std::int32_t loading_transition_pending;
extern const float native_zero_56e0e8, native_one;

void Graphics::fail_load() {
    if (field_db4 == 1) {
        current_animation_pool->interrupt_handle(loading_transition_handles[0].value, 2);
        current_animation_pool->interrupt_handle(loading_transition_handles[1].value, 2);
        current_animation_pool->interrupt_handle(loading_transition_handles[2].value, 2);
        loading_transition_handles[0] = 0;
        loading_transition_handles[1] = 0;
        loading_transition_handles[2] = 0;
        field_db4 = 2;
    }
    if (loading_transition_pending != 0) loading_transition_pending = 0;
}

void Graphics::finish_load() {
    if (field_db4 == 1) {
        current_animation_pool->interrupt_handle(loading_transition_handles[0].value, 1);
        current_animation_pool->interrupt_handle(loading_transition_handles[1].value, 1);
        current_animation_pool->interrupt_handle(loading_transition_handles[2].value, 1);
        loading_transition_handles[0] = 0;
        loading_transition_handles[1] = 0;
        loading_transition_handles[2] = 0;
        field_db4 = 0;
    }
    if (loading_transition_pending != 0) loading_transition_pending = 0;
}

std::int32_t Graphics::fade_music(float seconds) {
    float duration;
    if (static_cast<float>(default_timer_clock) == native_zero_56e0e8) {
        duration = seconds;
    } else if (static_cast<float>(default_timer_clock) > native_one) {
        duration = seconds;
    } else {
        duration = seconds / static_cast<float>(default_timer_clock);
    }
    { process_sound.enqueue(5, static_cast<std::int32_t>(duration), ""); }
    return 0;
}
}
