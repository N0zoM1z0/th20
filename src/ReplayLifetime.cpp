#include "ReplayRecords.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "FunctionChainController.hpp"

#include <cstring>

namespace th20 {

ReplayFlagWord::ReplayFlagWord() noexcept {
    fields.finalized = 0;
    fields.stopped = 0;
}

} // namespace th20

using namespace th20;

ReplayInf::ReplayInf()
    : replay_mode(0), fast_forwarding(0), header(nullptr), summary(nullptr),
      recorded_states{nullptr}, active_input(nullptr), chunk_count(0),
      decoded_data(nullptr), recorded_fps(0), frame_count(0), extra_node(nullptr),
      recording_index(0), source_filename{} {}

ReplayInf::~ReplayInf() {
    process_allocator->release_object(header);
    for (std::int32_t i = 0; i < 8; ++i)
        release_stage_chunks(i);
    process_allocator->release_object(summary);
    summary = nullptr;
    for (std::int32_t i = 0; i < 8; ++i) {
        process_allocator->release_referenced_object(recorded_states[i]);
        recorded_states[i] = nullptr;
    }
    if (update_node) process_chain->remove(update_node);
    if (extra_node) process_chain->remove(extra_node);
    if (draw_node) process_chain->remove(draw_node);
    if (this == current_replay_record) current_replay_record = nullptr;
}

namespace th20 {

ReplayRecord* load_replay(const char* path) {
    auto* task = process_allocator->allocate_object<ReplayInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\replay.cpp:188 ReplayInf");
    if (task->initialize(2, path) != 0) {
        process_allocator->release_object(static_cast<TaskInf*>(task));
        task = nullptr;
        return nullptr;
    }
    return task;
}

ReplayRecord* create_replay(std::int32_t mode, const char* path) {
    auto* task = process_allocator->allocate_object<ReplayInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\replay.cpp:169 ReplayInf");
    if (task->initialize(mode, path) != 0) goto failed;
    current_replay_record = task;
    return task;
failed:
    if (task) {
        process_allocator->release_object(static_cast<TaskInf*>(task));
        task = nullptr;
    }
    return nullptr;
}

} // namespace th20
