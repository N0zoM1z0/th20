#include "Player.hpp"
#include "Session.hpp"
#include "EclDiagnostic.hpp"
using namespace th20;

PlayerInf::PlayerInf() noexcept
    : state(0),entity_flags{},animation_file(nullptr),field_20(0),shot_animation_file_value(nullptr),
      field_674(0),field_678(0),field_67c(0),field_680(0),focused(0),
      speed_20b4(0),speed_20b8(0),speed_20bc(0),speed_20c0(0),
      field_20e4(0),field_20e8(0),field_20ec(0),field_2204(0),shot_data(nullptr),
      collision_expansion(0),clock_scale(0),field_2240(0),animation_scripts{},
      view_index(0),context(nullptr) {
    ecl_diagnostic_hint("initialize PlayerInf\n");
}

AnimationFile* PlayerInf::animation_file_ref() const {return animation_file;}

PlayerFeedback* PlayerInf::feedback_value() { return &feedback; }

void PlayerInf::set_entity_flag_10(std::uint32_t value) {
    entity_flags.fields.bit_10 = value;
}

namespace th20 {

Player* player(std::int32_t index) { return session.context(index).player(); }

}
