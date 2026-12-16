#include "SystemProtocol.hpp"
#include "GameController.hpp"
#include "Session.hpp"
#include "EclDiagnostic.hpp"
namespace th20 {
extern const char game_task_initialize_message[];
GameInf::GameInf() noexcept
    :load_stage(0),chapter(0),game_flags{},unread_word(0),second_unread_word(0),unread_load_value(0),
     unread_double(0.0),second_unread_double(0.0),replay_mode(0),finish_frames(0) {
    ecl_diagnostic_hint(game_task_initialize_message);
}
int GameInf::update_suppressed() const {
    return (game_flags.bits&game_flag::updates_suppressed)|((game_flags.bits>>game_flag::loading_bit)&1u);
}
int GameInf::animation_frozen() const {return (game_flags.bits>>game_flag::animation_frozen_bit)&1u;}
std::int32_t GameInf::replay_mode_value() const {return replay_mode;}
void GameInf::clear_stage_clearing() {game_flags.bits&=~game_flag::stage_clearing;}
void GameInf::set_chapter(std::uint32_t value) {
    session.table.set_chapter(static_cast<std::int32_t>(value));
    chapter = value;
}
std::uint32_t GameInf::draw_suppressed() const { return (game_flags.bits >> game_flag::loading_bit) & 1u; }

}
