#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "HudGauge.hpp"
#include "EclDiagnostic.hpp"
#include "DialogueText.hpp"
#include "Graphics.hpp"
#include "Session.hpp"
#include "AnimationFile.hpp"

namespace th20 {

HudGauge::HudGauge() : fraction(0.0f), unread_script_value(0) {}

FrontBossPanel::FrontBossPanel() noexcept
    : displayed_health(0.0f), health_fraction(0.0f), health(0), unread_word(0),
      handles_spawned(0), faded_near_player(0) {}

FrontFlags::FrontFlags() noexcept {
    fields.unread_bit = 0;
    fields.enemy_marker_level = 0;
    fields.second_unread_bit = 0;
    fields.stage_finished = 0;
    fields.transition_retired = 0;
    fields.tally_timer_running = 0;
    fields.timer_digits_state = hud_timer_digits_state::shown;
    fields.tally_state = hud_tally_state::idle;
    fields.show_collection_hint = 0;
}

FrontInf* current_front;

FrontInf::FrontInf()
    : life_icons{nullptr}, bomb_icons{nullptr},
      timer_digits{nullptr},
      unread_word(0), tally_countdown(0.0f), tally_countdown_end(0.0f), tally_total_end(0), tally_total(0),
      tally_step(0), second_unread_word(0), spell_time_visible(0), secondary_draw_node(nullptr),
      unread_wide_value(0), displayed_score(0), score_roll_step(0), message_file(nullptr),
      unread_float(0.0f), second_unread_float(0.0f), third_unread_word(0), boss_icon_count(0), tally_duration(0),
      dialogue(nullptr), message_bytes(nullptr), timer_seconds(0), timer_hundredths(0),
      shown_timer_seconds(0), trailing_unread_word(0) {
    ecl_diagnostic_hint("initialize FrontInf\n");
    current_front = this;
}

void FrontInf::show_stage_title() {
    if (process_graphics.next_scene_value() != scene::never_requested_scene && !session.demo_playing_value()) {
        message_file->spawn(nullptr, 0, -1, nullptr);
    }
}
std::int32_t FrontInf::has_dialogue() { return dialogue ? 1 : 0; }
std::int32_t FrontInf::dialogue_ready() { return dialogue->ready(); }
MsgInf* FrontInf::dialogue_value() { return dialogue; }

void FrontInf::set_boss_icon_count(std::int32_t value) { boss_icon_count = value; }

void FrontInf::set_boss_gauge(std::int32_t boss, std::int32_t marker,
                             float fraction, std::int32_t value) {
    boss_panels[boss].gauges[marker].fraction = fraction;
    boss_panels[boss].gauges[marker].unread_script_value = static_cast<std::uint32_t>(value);
}

} // namespace th20
