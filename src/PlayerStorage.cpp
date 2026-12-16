#include "PlayerStorage.hpp"
namespace th20 {
DamageHandle::DamageHandle(std::uint32_t initial):value(initial) {}
FVector& PlayerOption::previous_position_ref() { return previous_position; }
PlayerOption::PlayerOption() noexcept
    : state(0),unread_float_after_orbit(0),unread_word_after_motion_timer(0),option_index(0),snap_frames(0),focus_state{},
      unread_cleared_on_rebuild(0),unread_cleared_on_spawn(0),unread_float_after_focus_state(0),unread_word_after_unused_handle(0),focused_motion(0),unfocused_motion(0),
      player_index(0),context(nullptr) {}
PlayerFeedback::PlayerFeedback()
    : latest_combo(0),displayed_combo(0),combo_count(0),max_combo(0),enabled(0),player_index(0),context(nullptr) {}
PlayerCollisionBounds::PlayerCollisionBounds():normal_radius(0),focus_radius(0) {}
PlayerMotionParameters::PlayerMotionParameters() noexcept
    :item_attract_speed(0),item_collect_radius(0),item_attract_radius(0),unread_second_attract_radius(0),collection_line_y(0) {}
PlayerShotPool::PlayerShotPool() noexcept {}
PlayerShotController::PlayerShotController()
    :last_shot_identifier(0),active_shot_count(0),group_shot_counts{},group_shots{},shot_data(0),
     shot_flags{},spread(0),unread_shot_state(0),unread_shot_byte(0),player_index(0),context(nullptr) {}
std::int32_t PlayerFeedback::count_value() { return static_cast<std::int32_t>(combo_count); }
void PlayerFeedback::operator+=(std::int32_t amount) { Timer::add(amount); }
void PlayerFeedback::record_hit(std::int32_t amount) {
    // Advance the timer before reading its capped value.
    {
        *this += amount;
    }
    Timer& timer = *this;
    if (timer.greater_than(30)) Timer::operator=(30);
    ++combo_count;
    latest_combo = combo_count;
    if (static_cast<std::int32_t>(max_combo) < static_cast<std::int32_t>(latest_combo))
        max_combo = latest_combo;
}

}
