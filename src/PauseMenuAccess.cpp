#include "AnimationHandleEnableDrawing.hpp"
#include "Graphics.hpp"
#include "HudGauge.hpp"
#include "OptionTaskInf.hpp"
#include "Session.hpp"

namespace th20 {

std::int32_t Session::credits_value() {
    return credits;
}

void Session::set_credits(std::int32_t value) {
    credits = value;
}

SprtGroupInf* Graphics::text_anm_file() {
    return text_anm;
}

void FrontInf::snapshot_score() {
    displayed_score = session.current_score();
    if (session.high_score_value() < static_cast<std::uint32_t>(displayed_score)) {
        session.set_high_score(displayed_score);
    }
}

void FrontInf::resume_animation() {
    tally_animation.enable_drawing_recursively();
}

void OptionTaskInf::set_opened_from_pause(std::int32_t value) {
    opened_from_pause = value;
}

} // namespace th20
