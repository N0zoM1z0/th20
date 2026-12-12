#include "AnimationHandleSetFlag0Recursive.hpp"
#include "Graphics.hpp"
#include "HudGauge.hpp"
#include "OptionTaskInf.hpp"
#include "Session.hpp"

namespace th20 {

std::int32_t Session::result_counter() {
    return field_78;
}

void Session::set_result_counter(std::int32_t value) {
    field_78 = value;
}

AnimationFile* Graphics::surface_animation_file() {
    return surface_animation;
}

void FrontInf::snapshot_score() {
    field_160 = session.current_score();
    if (session.field_60_value() < static_cast<std::uint32_t>(field_160)) {
        session.set_field_60(field_160);
    }
}

void FrontInf::resume_animation() {
    set_animation_handle_flag0_recursively(&handle_118);
}

void OptionTaskInf::set_field_9c(std::int32_t value) {
    field_9c = value;
}

} // namespace th20
