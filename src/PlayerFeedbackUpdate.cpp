#include "Player.hpp"

namespace th20 {

// Original distinct file-backed hysteresis boundaries.
extern const float native_feedback_x_enter = -140.0f;
extern const float native_feedback_x_exit = -120.0f;

void PlayerFeedback::update() {
    if (combo_display_timer.greater_than(0)) {
        combo_display_timer--;
        if (combo_display_timer.at_most(0))
            displayed_combo = 0;
    }
    // The original constructs these two zero vectors before the second timer.
    // No later read of either local has been identified.
    FVector unused_vector_1(0.0f, 0.0f, 0.0f);
    FVector unused_vector_2(0.0f, 0.0f, 0.0f);
    if (unused_countdown.equals(0)) {
    } else {
        unused_countdown--;
    }

    // Hysteresis keeps the HUD from flickering as the Player moves around
    // the feedback text. The entry and exit rectangles differ.
    if (!enabled) {
        if (native_feedback_x_enter > player(0)->position_ref().x &&
            8e+01f > player(0)->position_ref().y)
            enabled = 1;
    } else {
        if (player(0)->position_ref().x > native_feedback_x_exit ||
            player(0)->position_ref().y > 96.0f)
            enabled = 0;
    }

    {
        Timer* combo = this;
        (*combo)--;
    }
    Timer* combo = this;
    if (combo->at_most(0)) {
        combo_gauge.set_scale(0.0f, 0.0f);
        combo_count = 0;
        Timer::operator=(0);
    } else {
        combo_gauge.set_scale(Timer::fraction() / 3e+01f, 1.0f);
    }
}

} // namespace th20
