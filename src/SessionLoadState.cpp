#include "Session.hpp"

#include <algorithm>

namespace th20 {

// Loading resets the live records through their setters. Construction has
// different defaults and also initializes fields retained by this protocol.
void PlayerRecord::reset_for_load(std::int32_t index) {
    set_field_ec(index);
    set_field_30(0);
    set_field_34(400);
    set_field_38(100);
    set_field_d4(2);
    set_field_cc_clamped(clamped_field_d4());
    set_field_d0(0);
    set_field_c0(0);
    set_field_c4(0);
    set_field_e4(0);
    set_field_4c(0);
    set_field_50(100);
    set_field_54(1);
    set_field_9c(0);
    set_field_a0(0);
    set_field_a4(0);
    set_field_a5(0);
    set_field_a8(0);
    set_field_b0(0);
    set_field_44(0);
    set_field_3c(0);
    set_field_40(10000);
    set_field_48(5000);
    set_field_ac(0);
    set_field_5c(0);
    set_field_64(0);
    set_field_68(0);
    set_field_6c(0);
    set_field_70(0);
    set_field_60(0);
    set_field_74(0);
    set_field_78(0);
    set_field_7c(0);
    set_field_80(0);
    set_field_84(0);
    set_field_88(0);
    set_field_8c(0);
    set_field_90(0);
    set_field_94(0);
}

void PlayerTable::reset_for_load() {
    field_210 = 0;
    field_208 = 0;
    for (std::int32_t index = 0; index < 2; ++index)
        players[index].reset_for_load(index);
}

void PlayerRecord::set_score(std::uint64_t value) { score = value; }

void PlayerTable::set_mode(std::int32_t value) { field_1e0 = value; }
void PlayerTable::set_continue_count(std::int32_t value) {
    continue_count = value;
    continue_count = std::clamp(continue_count, 0, 9);
}
void PlayerTable::set_field_1ec(std::int32_t value) {
    field_1ec = value;
    field_1ec = std::clamp(field_1ec, 0, 999999999);
}
void PlayerTable::set_field_1f0(std::int32_t value) {
    field_1f0 = value;
    field_1f0 = std::clamp(field_1f0, 0, 999999999);
}
void PlayerTable::set_field_1f8(std::int32_t value) {
    field_1f8 = value;
    field_1f8 = std::clamp(field_1f8, 0, 999);
}
void PlayerTable::set_field_218(std::int32_t value) { field_218 = value; }
void PlayerTable::set_field_21c(std::int32_t value) { field_21c = value; }
std::int32_t PlayerTable::field_218_value() { return field_218; }
void PlayerTable::set_scaled_field_214(float value) {
    field_214 = static_cast<std::int32_t>(value * 100.0f);
    if (field_214 >= field_21c)
        field_214 = field_21c;
    else if (field_214 < field_218)
        field_214 = field_218;
}

bool Session::field_70_nonzero() { return field_70 != 0; }
void Session::clear_flag3() { flags.bits &= ~8u; }
void Session::set_flag2(std::uint32_t value) { flags.fields.bit2 = value; }
void Session::set_field_60(std::uint64_t value) { field_60 = value; }
std::uint64_t Session::field_60_value() { return field_60; }
void Session::set_field_68(std::int32_t value) { field_68 = value; }
std::uint64_t Session::current_score() { return table.player(0).current_score(); }
void Session::set_primary_score(std::uint32_t value) { table.player(0).set_score(value); }
void Session::set_mode(std::int32_t value) { table.set_mode(value); }
void Session::set_continue_count(std::int32_t value) { table.set_continue_count(value); }
void Session::set_field_1f8(std::int32_t value) { table.set_field_1f8(value); }

} // namespace th20
