#include "SystemProtocol.hpp"
#include "ReplayRecords.hpp"
#include "Player.hpp"
#include "InputState.hpp"
#include "DiagnosticAllocator.hpp"

namespace th20 {
extern InputButtonState process_button_states[4];

ReplayRecDataInf::~ReplayRecDataInf() {
    link.detach();
}

} // namespace th20

using namespace th20;

void ReplayInf::release_stage_chunks(std::int32_t stage_index) {
    auto* link = input_heads[stage_index].next_value();
    while (link) {
        auto* next = link->next_value();
        auto* chunk = link->node_value();
        process_allocator->release_object(chunk);
        link = next;
    }
}

namespace th20 {

void ReplayStageSlot::begin_playback() {
    button_cursor = buttons;
    auxiliary_cursor = auxiliary;
    frame_index = 0;
}

} // namespace th20

using namespace th20;

void ReplayInf::clear_playback_stopped() {
    replay_flags.bits &= ~replay_flag::stopped;
}

void ReplayInf::enable() {
    if (update_node) update_node->enable();
    if (extra_node) extra_node->enable();
    if (draw_node) draw_node->enable();
    process_button_states[0].reset_replay();
    if (replay_mode == replay_mode::recording) {
        auto* stage = recorded_states[session.clamped_stage()];
        release_stage_chunks(session.clamped_stage());
        active_input = append_chunk(session.clamped_stage());
        stage->table = player_table();
        stage->position = player(0)->fixed_position_ref();
        stage->focus_mode = player(0)->focused_mode();
        frame_count = 0;
    } else if (replay_mode == replay_mode::playback) {
        auto* stage = stages[session.clamped_stage()].state;
        recording_index = session.clamped_stage();
        player_table() = stage->table;
        player(0)->restore_replay_position(stage->position);
        player(0)->restore_replay_focus(stage->focus_mode != 0);
        player(0)->reset_position_history();
        stages[session.clamped_stage()].begin_playback();
        player(0)->rebuild_option_animations(-1);
        clear_playback_stopped();
    }
    frame_count = 0;
}

void ReplayInf::disable() {
    if (extra_node) extra_node->disable();
    if (draw_node) draw_node->disable();
}
