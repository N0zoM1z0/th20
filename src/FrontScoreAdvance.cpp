#include "SystemProtocol.hpp"
#include "HudGauge.hpp"
#include "Session.hpp"
#include "CardFinish.hpp"
#include <algorithm>

namespace th20 {

void FrontInf::advance_frame() {
    if (session.current_score() < static_cast<std::uint32_t>(displayed_score))
        displayed_score = session.current_score();
    if (session.current_score() >= static_cast<std::uint32_t>(displayed_score)) {
        std::uint64_t step = (session.current_score() - displayed_score) / 32;
        if (step >= 0x8d55e) step = 0x8d55e;
        else if (step == 0) step = 1;
        if (score_roll_step < step) score_roll_step = step;
        if (score_roll_step > static_cast<std::int32_t>(session.current_score()) - displayed_score)
            score_roll_step = static_cast<std::int32_t>(session.current_score()) - displayed_score;
        displayed_score += score_roll_step;
        if (displayed_score >= static_cast<std::int32_t>(session.current_score()))
            score_roll_step = 0;
    }
    if (static_cast<std::int32_t>(session.high_score_value()) < displayed_score) {
        {
            session.set_high_score(displayed_score);
            session.set_high_score_continues(session.clamped_continue_count());
            session.mark_high_score_beaten();
        }
        if (session.high_score_beaten_value() == 0)
            current_front->report_spell_result(3,0);
    }
}

std::int32_t PlayerTable::clamped_continue_count() {
    continue_count = std::clamp(continue_count,0,9);
    return continue_count;
}
std::uint64_t PlayerTable::score() { return players[0].current_score(); }
std::int32_t Session::clamped_continue_count() {
    return table.clamped_continue_count();
}
std::uint32_t Session::high_score_beaten_value() const {
    return flags.bits >> session_flag::high_score_beaten_bit & 1u;
}
void Session::mark_high_score_beaten() { flags.bits |= session_flag::high_score_beaten; }

} // namespace th20
