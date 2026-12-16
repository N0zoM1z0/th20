#include "SystemProtocol.hpp"
#include "Session.hpp"
#include <algorithm>
namespace th20 {
PlayerTable::PlayerTable() noexcept
    : difficulty(1), second_player_enabled(0), continue_count(0),
      stage_frames(0), music_frames(0), stage(0), start_stage(0), chapter(0),
      unread_index(-1), practice_spell(-1), miss_count(0), unread_word(0), unread_load_word(0),
      bounded_value(0), bounded_minimum(0), bounded_maximum(0), second_unread_index(-1) {}
Session::Session() noexcept
    : high_score(0), high_score_continues(0), flags{}, practice_mode(0), practice_lives(0),
      credits(0), title_idle_frames(0), demo_replay_index(0), play_time_start(0.0), ending_index(0), saved_difficulty(1) {}
Session session;
Context& Session::context(std::int32_t index) { return contexts[index]; }
PlayerTable& Session::player_table() { return table; }
PlayerTable& player_table() { return session.player_table(); }
PlayerRecord* player_record(std::int32_t index) {
    return session.context(index).player_record();
}
PlayerRecord& PlayerTable::player(std::int32_t index) { return players[index]; }
std::int32_t PlayerTable::mode() { return difficulty; }
std::int32_t Session::mode() { return table.mode(); }
bool Session::is_spell_practice() { return practice_mode == practice_kind::spell; }
std::int32_t Session::demo_playing_value() const { return (flags.bits >> session_flag::demo_playing_bit) & 1u; }
std::int32_t PlayerTable::clamped_stage() {
    stage = std::clamp(stage,0,999); return stage;
}
std::int32_t Session::clamped_stage() { return table.clamped_stage(); }
std::int32_t PlayerTable::clamped_chapter() {
    chapter = std::clamp(chapter,0,999); return chapter;
}
void PlayerTable::set_chapter(std::int32_t value) {
    chapter = value;
    chapter = std::clamp(chapter,0,999);
}
void PlayerTable::set_practice_spell(std::int32_t spell) {
    practice_spell = spell;
    practice_spell = std::clamp(practice_spell, -1, 9999);
}
void Session::set_practice_spell(std::int32_t spell) {
    table.set_practice_spell(spell);
}
void Session::set_practice_mode(std::int32_t value) {
    if (practice_mode != practice_kind::spell) set_practice_spell(-1);
    practice_mode = value;
}
std::int32_t PlayerTable::clamped_practice_spell() {
    practice_spell = std::clamp(practice_spell,-1,9999); return practice_spell;
}
std::int32_t PlayerTable::clamped_miss_count() {
    miss_count = std::clamp(miss_count,0,99999); return miss_count;
}
std::int32_t Session::clamped_chapter() { return table.clamped_chapter(); }
std::int32_t Session::clamped_practice_spell() { return table.clamped_practice_spell(); }
EnemyCtrlInf* enemy_controller(std::int32_t index) {
    return session.context(index).enemy_controller();
}
void PlayerTable::add_continue_count(std::int32_t delta) {
    continue_count = static_cast<std::int32_t>(
        static_cast<std::uint32_t>(continue_count) + static_cast<std::uint32_t>(delta));
    continue_count = std::clamp(continue_count,0,9);
}
void Session::increment_continue_count() { table.add_continue_count(1); }
void Session::set_stage_restart(std::uint32_t value) { flags.fields.stage_restart = value; }
void Session::set_unused_restart_flag(std::uint32_t value) { flags.fields.unused_restart_flag = value; }

std::uint32_t Session::advancing_stage_value() const { return (flags.bits >> session_flag::advancing_stage_bit) & 1u; }
std::uint32_t Session::continuing_value() const { return (flags.bits >> session_flag::continuing_bit) & 1u; }
void Session::set_continuing(std::uint32_t value) {
    flags.fields.continuing = value;
}
std::int32_t PlayerTable::clamped_start_stage() {
    start_stage = std::clamp(start_stage, 0, 999); return start_stage;
}


std::int32_t Session::title_idle_frames_value() { return title_idle_frames; }
void Session::increment_title_idle_frames() { title_idle_frames++; }
void Session::set_title_idle_frames(std::int32_t value) { title_idle_frames = value; }
std::int32_t Session::demo_replay_index_value() { return demo_replay_index; }
void Session::set_demo_replay_index(std::int32_t value) { demo_replay_index = value; }
std::int32_t Session::saved_difficulty_value() { return saved_difficulty; }
void Session::set_saved_difficulty(std::int32_t value) { saved_difficulty = value; }
void Session::set_practice_lives(std::int32_t value) { practice_lives = value; }
void Session::set_demo_playing(std::uint32_t value) { flags.fields.demo_playing = value; }
void Session::set_unused_demo_flag(std::uint32_t value) { flags.fields.unused_demo_flag = value; }
void Session::set_primary_character(std::int32_t value) {
    contexts[0].player_record()->set_character(value);
}
void Session::set_primary_main_stone(std::int32_t value) {
    contexts[0].player_record()->set_main_stone(value);
}
} // namespace th20
