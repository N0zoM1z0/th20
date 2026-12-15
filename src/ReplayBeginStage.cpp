#include "ReplayRecords.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "GameRandom.hpp"

namespace th20 {
extern GameRandom script_random;
extern GameRandom progress_random;
std::int32_t starting_new_game();
}

using namespace th20;

void ReplayInf::begin_stage() {
    if (replay_mode == 0) {
        auto* created = process_allocator->allocate_object<ReplayStageDataHeaderInf>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\replay.cpp:818 ReplayStageDataHeaderInf");
        recorded_states[session.clamped_field_1f4()] = created;
        auto* state = recorded_states[session.clamped_field_1f4()];
        state->random_seed = script_random.last_value();
        progress_random.seed(state->random_seed);
        script_random.clear_field_00();
        state->stage_number = static_cast<std::int16_t>(session.clamped_field_1f4());
        state->flags.new_game = starting_new_game();
    } else if (replay_mode == 1) {
        auto& slot = stages[session.clamped_field_1f4()];
        auto* state = slot.state;
        slot.reset_cursors();
        script_random.seed(state->random_seed);
        progress_random.seed(state->random_seed);
        script_random.clear_field_00();
    }
}
