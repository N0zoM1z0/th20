#include "Player.hpp"
#include "Session.hpp"
#include "EclDiagnostic.hpp"
using namespace th20;

PlayerInf::PlayerInf() noexcept
    : state(0),entity_flags{},animation_file(nullptr),unread_word_after_animation_file(0),shot_animation_file_value(nullptr),
      last_move_x(0),last_move_y(0),input_direction(0),option_count(0),focused(0),
      normal_speed(0),focused_speed(0),normal_diagonal_speed(0),focused_diagonal_speed(0),
      option_follow_percent(0),option_suspend_frames(0),movement_scale(0),deathbomb_window(0),shot_data(nullptr),
      collision_expansion(0),clock_scale(0),unread_word_after_clock_scale(0),animation_scripts{},
      view_index(0),context(nullptr) {
    ecl_diagnostic_hint("initialize PlayerInf\n");
}

SprtGroupInf* PlayerInf::animation_file_ref() const {return animation_file;}

PlayerFeedback* PlayerInf::feedback_value() { return &feedback; }

void PlayerInf::set_respawn_cancels_bullets(std::uint32_t value) {
    entity_flags.fields.respawn_cancels_bullets = value;
}

namespace th20 {

Player* player(std::int32_t index) { return session.context(index).player(); }

}
