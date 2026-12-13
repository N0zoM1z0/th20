#include "Player.hpp"
#include "Session.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "NativeFileClearPoolView.hpp"

namespace th20 {
extern PlayerShotData* carried_shot_data;
HitCtrlInf* create_hit_controller(std::int32_t view);

PlayerFeedback::~PlayerFeedback() { handle_4c.retire(); }
} // namespace th20

using namespace th20;

PlayerInf::~PlayerInf() {
    ecl_diagnostic_hint("shutdown PlayerInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    shots.reset_all();
    if (session.flag0_value()) {
        if (((entity_flags.bits >> 8) & 3) == 0) {
            static_cast<NativeFileClearPoolView*>(current_animation_pool)->retire_file_animations(view_index + 9, 0);
            static_cast<NativeFileClearPoolView*>(current_animation_pool)->retire_file_animations(view_index + 10, 0);
            if (shot_data) TH20_RELEASE_BYTES_AND_RESET(shot_data);
            carried_shot_data = nullptr;
        }
    } else if (((entity_flags.bits >> 8) & 3) == 0) {
        static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(view_index + 9);
        static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(view_index + 10);
        if (shot_data) TH20_RELEASE_BYTES_AND_RESET(shot_data);
        carried_shot_data = nullptr;
    }
}

void PlayerInf::enable() {
    update_node->enable();
    draw_node->enable();
    rebuild_option_animations(-1);
}

namespace th20 {
PlayerInf* create_player(std::int32_t view) {
    auto* task = process_allocator->allocate_object<PlayerInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\player.cpp:313 PlayerInf");
    if (!task) return nullptr;
    if (task->initialize(view) != 0) goto failed;
    create_hit_controller(view);
    return task;
failed:
    if (task) {
        process_allocator->release_object(static_cast<TaskInfo*>(task));
        task = nullptr;
    }
    return nullptr;
}
} // namespace th20
