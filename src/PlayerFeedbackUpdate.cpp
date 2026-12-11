#include "Player.hpp"

namespace th20 {

extern const float native_eighty_56fa30;
extern const float native_card_y_edge_96_56fe7c;
extern const float native_viewport_near_56f280;
// Original distinct file-backed hysteresis boundaries.
extern const float native_feedback_x_enter = -140.0f;
extern const float native_feedback_x_exit = -120.0f;

void PlayerFeedback::update() {
    if (timer_10.greater_than(0)) {
        timer_10--;
        if (timer_10.at_most(0))
            field_34 = 0;
    }
    // The original constructs these two zero vectors before the second timer.
    // No later read of either local has been identified.
    Vector3 unused_vector_1(0.0f, 0.0f, 0.0f);
    Vector3 unused_vector_2(0.0f, 0.0f, 0.0f);
    if (timer_20.equals(0)) {
    } else {
        timer_20--;
    }

    // Hysteresis keeps the HUD from flickering as the Player moves around
    // the feedback text. The entry and exit rectangles differ.
    if (!enabled) {
        if (native_feedback_x_enter > player(0)->position_ref().x &&
            native_eighty_56fa30 > player(0)->position_ref().y)
            enabled = 1;
    } else {
        if (player(0)->position_ref().x > native_feedback_x_exit ||
            player(0)->position_ref().y > native_card_y_edge_96_56fe7c)
            enabled = 0;
    }

    {
        Timer* combo = this;
        (*combo)--;
    }
    Timer* combo = this;
    if (combo->at_most(0)) {
        handle_4c.set_scale(0.0f, 0.0f);
        field_38 = 0;
        Timer::operator=(0);
    } else {
        handle_4c.set_scale(Timer::fraction() / native_viewport_near_56f280, 1.0f);
    }
}

} // namespace th20
