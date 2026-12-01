#include "GameController.hpp"
#include "Session.hpp"
#include "EclDiagnostic.hpp"
namespace th20 {
extern const char native_game_controller_diagnostic_570b10[];
GameController::GameController() noexcept
    :load_stage(0),field_34(0),game_flags{},field_ec(0),field_f0(0),field_f4(0),
     field_f8(0.0),field_100(0.0),restart_mode(0),field_10c(0) {
    ecl_diagnostic_hint(native_game_controller_diagnostic_570b10);
}
int GameController::update_suppressed() const {
    return (game_flags.bits&1u)|((game_flags.bits>>2)&1u);
}
int GameController::animation_frozen() const {return (game_flags.bits>>1)&1u;}
std::int32_t GameController::restart() const {return restart_mode;}
void GameController::clear_flag_6() {game_flags.bits&=~0x40u;}
void GameController::set_field_34(std::uint32_t value) {
    session.table.set_field_1fc(static_cast<std::int32_t>(value));
    field_34 = value;
}
std::uint32_t GameController::draw_suppressed() const { return (game_flags.bits >> 2) & 1u; }

}
