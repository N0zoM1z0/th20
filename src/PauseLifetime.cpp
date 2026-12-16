#include "SystemProtocol.hpp"
#include "PauseInf.hpp"
#include "ReplayRecords.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"

namespace th20 {
PauseInf* current_pause;
void release_scene_task(void* task);

std::int32_t __cdecl pause_update_callback(void* owner) {
    return static_cast<PauseInf*>(owner)->update();
}

} // namespace th20

using namespace th20;

PauseInf::PauseInf()
    : mode(0), previous_mode(0), substate(0), name_length(0),
      stage_cleared(0), skip_name_entry(0), replay_end_menu(0), saved_present_sleep_profile(0),
      replay_tasks{nullptr}, replay_name{}, saved_game_speed(0.0f),
      saved_music_time(0.0), saved_music_name{}, front_file(nullptr) {
    ecl_diagnostic_hint("initialize PauseInf\n");
    current_pause = this;
}

PauseInf::~PauseInf() {
    ecl_diagnostic_hint("shutdown PauseInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    for (std::int32_t i = 0; i < 25; ++i)
        release_scene_task(replay_tasks[i]);
    current_pause = nullptr;
}

void PauseInf::enable() {
    TaskInf::enable();
}

std::int32_t PauseInf::initialize() {
    update_node = register_update_disabled(update_priority::pause, pause_update_callback, this);
    draw_node = register_draw_disabled(draw_priority::pause, pause_draw_callback, this);
    substate_timer = 0;
    mode_timer = 0;
    return 0;
}

namespace th20 {
PauseInf* create_pause() {
    auto* task = process_allocator->allocate_object<PauseInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\pause.cpp:238 PauseInf");
    if (task->initialize() != 0) goto failed;
    return task;
failed:
    if (task) {
        process_allocator->release_object(static_cast<TaskInf*>(task));
        task = nullptr;
    }
    return nullptr;
}
} // namespace th20
