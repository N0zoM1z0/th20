#include "ReplayRecords.hpp"

namespace th20 {
ReplayInfo::Flags::Flags() : practice(0), spell_practice(0) {}

ReplayInfo::ReplayInfo()
    : name{}, name_padding(0), padding_after_flags{}, timestamp(0), score(0), slowdown(0),
      recorded_stage_count(0), character(0), shot{0, 8, 8, 8}, component_states{0, 0, 0, 0},
      difficulty(1), stage(0), continues(0), spell(0) {}

ReplayStageDataHeaderInf::Flags::Flags() : new_game(0) {}

ReplayStageDataHeaderInf::ReplayStageDataHeaderInf()
    : stage_number(0), random_seed(0), button_count(0), stream_size(0),
      position(0, 0), focus_mode(0), spell_times{} {}
} // namespace th20
