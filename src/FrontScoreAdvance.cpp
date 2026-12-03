#include "HudGauge.hpp"
#include "Session.hpp"
#include "NativeCardFinishViews.hpp"
#include <algorithm>

namespace th20 {

void FrontInf::advance_frame() {
    if (session.current_score() < static_cast<std::uint32_t>(field_160))
        field_160 = session.current_score();
    if (session.current_score() >= static_cast<std::uint32_t>(field_160)) {
        std::uint64_t step = (session.current_score() - field_160) / 32;
        if (step >= 0x8d55e) step = 0x8d55e;
        else if (step == 0) step = 1;
        if (field_168 < step) field_168 = step;
        if (field_168 > static_cast<std::int32_t>(session.current_score()) - field_160)
            field_168 = static_cast<std::int32_t>(session.current_score()) - field_160;
        field_160 += field_168;
        if (field_160 >= static_cast<std::int32_t>(session.current_score()))
            field_168 = 0;
    }
    if (static_cast<std::int32_t>(session.field_60_value()) < field_160) {
        {
            session.set_field_60(field_160);
            session.set_field_68(session.clamped_continue_count());
            session.set_flag3();
        }
        if (session.flag3_value() == 0)
            current_front->report_spell_result_4b90e0(3,0);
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
std::uint32_t Session::flag3_value() const {
    return flags.bits >> 3 & 1u;
}
void Session::set_flag3() { flags.bits |= 8u; }

} // namespace th20
