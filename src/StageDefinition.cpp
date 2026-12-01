#include "StageDefinition.hpp"
#include "Session.hpp"

namespace th20 {

StageDefinition stage_definitions[8] = {
    {0, "st01.std", "st00.ecl",
        {"th20_02", "th20_02"},
        {"st01a.msg", "st01b.msg", "st01c.msg", "st01d.msg", nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr},
        "st01logo.anm", {1, 2}, 0,
        {
            {{{{3, 13, 0}, {0, 0, 0}}, {3, 21}, {3, 17}, {3, 12}}, 0},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
        }},
    {1, "st01.std", "st01.ecl",
        {"th20_02", "th20_03"},
        {"st01r0.msg", "st01r0.msg", "st01r1.msg", "st01r1.msg", "st01r2.msg", "st01r2.msg", "st01r3.msg", "st01r3.msg", "st01m0.msg", "st01m0.msg", "st01m1.msg", "st01m1.msg", "st01m2.msg", "st01m2.msg", "st01m3.msg", "st01m3.msg"},
        "st01logo.anm", {1, 2}, 0,
        {
            {{{{3, 13, 0}, {0, 0, 0}}, {3, 21}, {3, 17}, {3, 12}}, 0},
            {{{{3, 13, 0}, {0, 0, 0}}, {3, 21}, {-1, -1}, {-1, -1}}, -1},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
        }},
    {2, "st02.std", "st02.ecl",
        {"th20_04", "th20_05"},
        {"st02r0.msg", "st02r0.msg", "st02r1.msg", "st02r1.msg", "st02r2.msg", "st02r2.msg", "st02r3.msg", "st02r3.msg", "st02m0.msg", "st02m0.msg", "st02m1.msg", "st02m1.msg", "st02m2.msg", "st02m2.msg", "st02m3.msg", "st02m3.msg"},
        "st02logo.anm", {3, 4}, 0,
        {
            {{{{3, 13, 0}, {0, 0, 0}}, {3, 21}, {3, 17}, {3, 12}}, 1},
            {{{{3, 13, 0}, {0, 0, 0}}, {3, 21}, {-1, -1}, {-1, -1}}, -1},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
        }},
    {3, "st03.std", "st03.ecl",
        {"th20_06", "th20_07"},
        {"st03r0.msg", "st03r0.msg", "st03r1.msg", "st03r1.msg", "st03r2.msg", "st03r2.msg", "st03r3.msg", "st03r3.msg", "st03m0.msg", "st03m0.msg", "st03m1.msg", "st03m1.msg", "st03m2.msg", "st03m2.msg", "st03m3.msg", "st03m3.msg"},
        "st03logo.anm", {5, 6}, 0,
        {
            {{{{3, 10, 0}, {0, 0, 0}}, {3, 18}, {3, 14}, {3, 9}}, 2},
            {{{{3, 10, 0}, {0, 0, 0}}, {-1, -1}, {-1, -1}, {-1, -1}}, -1},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
        }},
    {4, "st04.std", "st04.ecl",
        {"th20_08", "th20_09"},
        {"st04r0.msg", "st04r0.msg", "st04r1.msg", "st04r1.msg", "st04r2.msg", "st04r2.msg", "st04r3.msg", "st04r3.msg", "st04m0.msg", "st04m0.msg", "st04m1.msg", "st04m1.msg", "st04m2.msg", "st04m2.msg", "st04m3.msg", "st04m3.msg"},
        "st04logo.anm", {7, 8}, 0,
        {
            {{{{3, 10, 0}, {0, 0, 0}}, {3, 18}, {3, 14}, {3, 9}}, 3},
            {{{{3, 10, 0}, {0, 0, 0}}, {-1, -1}, {-1, -1}, {-1, -1}}, -1},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
        }},
    {5, "st05.std", "st05.ecl",
        {"th20_10", "th20_11"},
        {"st05r0.msg", "st05r0.msg", "st05r1.msg", "st05r1.msg", "st05r2.msg", "st05r2.msg", "st05r3.msg", "st05r3.msg", "st05m0.msg", "st05m0.msg", "st05m1.msg", "st05m1.msg", "st05m2.msg", "st05m2.msg", "st05m3.msg", "st05m3.msg"},
        "st05logo.anm", {9, 10}, 0,
        {
            {{{{3, 10, 0}, {0, 0, 0}}, {3, 19}, {3, 15}, {3, 9}}, 4},
            {{{{-1, -1, 0}, {0, 0, 0}}, {-1, -1}, {4, 9}, {4, 8}}, -1},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
        }},
    {6, "st06.std", "st06.ecl",
        {"th20_13", "th20_12"},
        {"st06r0.msg", "st06r0.msg", "st06r1.msg", "st06r1.msg", "st06r2.msg", "st06r2.msg", "st06r3.msg", "st06r3.msg", "st06m0.msg", "st06m0.msg", "st06m1.msg", "st06m1.msg", "st06m2.msg", "st06m2.msg", "st06m3.msg", "st06m3.msg"},
        "st06logo.anm", {11, 12}, 0,
        {
            {{{{3, 10, 0}, {3, 11, 0}}, {3, 24}, {3, 20}, {3, 9}}, 5},
            {{{{-1, -1, 0}, {0, 0, 0}}, {-1, -1}, {4, 9}, {4, 8}}, -1},
            {{{{-1, 0, 1}, {0, 0, 0}}, {3, 24}, {3, 20}, {3, 9}}, -1},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
        }},
    {7, "st07.std", "st07.ecl",
        {"th20_17", "th20_18"},
        {"st07r0.msg", "st07r1.msg", "st07r2.msg", "st07r3.msg", "st07r4.msg", "st07r5.msg", "st07r6.msg", "st07r7.msg", "st07m0.msg", "st07m1.msg", "st07m2.msg", "st07m3.msg", "st07m4.msg", "st07m5.msg", "st07m6.msg", "st07m7.msg"},
        "st07logo.anm", {13, 14}, 0,
        {
            {{{{3, 18, 0}, {0, 0, 0}}, {3, 29}, {3, 25}, {3, 17}}, 6},
            {{{{4, 10, 1}, {0, 0, 0}}, {4, 18}, {4, 14}, {4, 9}}, 3},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
            {{{{0, 0, 0}, {0, 0, 0}}, {0, 0}, {0, 0}, {0, 0}}, 0},
        }},
};

StageDefinition* current_stage_definition;

void PlayerTable::set_stage(std::int32_t value) {
    current_stage_definition = &stage_definitions[value];
    field_1f4 = value;
}

void PlayerTable::advance_stage() {
    if (field_1f4 < 7) ++field_1f4;
    current_stage_definition = &stage_definitions[field_1f4];
}

void PlayerTable::restore_stage() {
    field_1f4 = field_1f8;
    current_stage_definition = &stage_definitions[field_1f4];
}

void Session::set_stage(std::int32_t value) { table.set_stage(value); }

} // namespace th20
