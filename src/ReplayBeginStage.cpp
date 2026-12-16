#include "SystemProtocol.hpp"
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
    if (replay_mode == replay_mode::recording) {
        auto* created = process_allocator->allocate_object<ReplayStageDataHeaderInf>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\replay.cpp:818 ReplayStageDataHeaderInf");
        recorded_states[session.clamped_stage()] = created;
        auto* state = recorded_states[session.clamped_stage()];
        state->random_seed = script_random.last_value();
        progress_random.seed(state->random_seed);
        script_random.clear_unread_counter();
        state->stage_number = static_cast<std::int16_t>(session.clamped_stage());
        state->flags.new_game = starting_new_game();
    } else if (replay_mode == replay_mode::playback) {
        auto& slot = stages[session.clamped_stage()];
        auto* state = slot.state;
        slot.reset_cursors();
        script_random.seed(state->random_seed);
        progress_random.seed(state->random_seed);
        script_random.clear_unread_counter();
    }
}
