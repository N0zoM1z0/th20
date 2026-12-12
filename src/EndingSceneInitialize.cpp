#include "EndingMessage.hpp"

#include "DiagnosticLog.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "FunctionChainController.hpp"
#include "GameResourceIo.hpp"
#include "ProgressSaveManager.hpp"
#include "Session.hpp"
#include "ShotData.hpp"
#include "TextLine.hpp"

namespace th20 {
extern void* native_scene_task_5c49e8;
extern const char* ending_message_paths[23];
extern const char native_front_resource_error_56f610[];
const char* stage_background_path(const char* name);
std::int32_t __cdecl ending_update_callback(void* owner);
extern template EndingMsgInf* DiagnosticAllocator::allocate_object<EndingMsgInf>(
    const char*, const EndingInstruction*, std::int32_t);

// Title's ending viewer can request one specific message without recording a clear.
std::int32_t ending_override_index = -1;

std::int32_t __cdecl ending_draw_callback(void* owner) {
    return static_cast<EndingInf*>(owner)->draw();
}

std::int32_t Session::select_ending() {
    if (session.clamped_continue_count() == 0) {
        field_2b8 = player_record(0)->field_08_value() * 8 + player_record(0)->field_0c_value();
    } else {
        field_2b8 = player_record(0)->field_08_value() + 16;
    }
    return field_2b8;
}

std::int32_t ProgressSaveManager::ending_seen(std::uint32_t index) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(20));
    verify_metadata();
    return metadata().ending_seen.at(index);
}
} // namespace th20

using namespace th20;

std::int32_t EndingInf::draw() { return 1; }

std::int32_t EndingInf::initialize() {
    native_scene_task_5c49e8 = this;
    update_node = register_update(47, ending_update_callback, this);
    draw_node = register_draw(87, ending_draw_callback, this);
    current_ascii->create_transition_animation(480.0f, 392.0f);
    ending_index = session.select_ending();
    ending_flags.bits &= ~4u;
    if (ending_override_index >= 0) {
        ending_index = ending_override_index;
        ending_override_index = -1;
        ending_flags.bits |= 4u;
    } else {
        if (progress_save_manager_5c6108->ending_seen(ending_index) == 0) {
            ending_flags.bits |= 1u;
        }
        if (progress_save_manager_5c6108->ending_seen(18) == 0 ||
            progress_save_manager_5c6108->ending_seen(19) == 0 ||
            progress_save_manager_5c6108->ending_seen(20) == 0 ||
            progress_save_manager_5c6108->ending_seen(21) == 0) {
            ending_flags.bits |= 2u;
        }
        progress_save_manager_5c6108->metadata().ending_seen[ending_index] |= 1;
        if (session.mode() == 1) {
            progress_save_manager_5c6108->metadata().ending_seen[ending_index] |= 2;
        } else if (session.mode() == 2) {
            progress_save_manager_5c6108->metadata().ending_seen[ending_index] |= 4;
        } else if (session.mode() == 3) {
            progress_save_manager_5c6108->metadata().ending_seen[ending_index] |= 8;
        }
        progress_save_manager_5c6108->metadata().ending_seen[18] = 1;
        progress_save_manager_5c6108->metadata().ending_seen[19] = 1;
        progress_save_manager_5c6108->metadata().ending_seen[20] = 1;
        progress_save_manager_5c6108->metadata().ending_seen[21] = 1;
    }
    script_resource = reinterpret_cast<EndingResource*>(
        read_game_resource(stage_background_path(ending_message_paths[ending_index]), nullptr, 0));
    if (!script_resource) {
        report_log_message(&diagnostic_log, native_front_resource_error_56f610);
        return -1;
    }
    message = process_allocator->allocate_object<EndingMsgInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\ending.cpp:128 EndingMsgInf",
        reinterpret_cast<const EndingInstruction*>(relocated_resource_address(
            script_resource->entries[0].script_offset, script_resource)), ending_index);
    if (ending_index >= 18) {
        message->allow_fast_forward();
    }
    return 0;
}
