// Replay stage accessors used by the spell card clock.
#include "ReplayRecords.hpp"
#include <cstdint>

th20::ReplayStageDataHeaderInf* ReplayInf::recorded_stage(std::int32_t index) {
    return recorded_states[index];
}
th20::ReplayStageDataHeaderInf* ReplayInf::stage(std::int32_t index) {
    return stages[index].state;
}
