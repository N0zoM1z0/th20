#include "FrontCreation.hpp"
#include "HudGauge.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "DiagnosticLog.hpp"
#include "FunctionChainController.hpp"
#include "NativeFileClearPoolView.hpp"
#include "SceneResources.hpp"
#include "Worker.hpp"
#include <windows.h>

namespace th20 {

Worker front_resource_worker{};
std::uint32_t native_front_animation_ready_5c4a18 = 0;
extern const char native_front_resource_error_56f610[];

FrontInf* create_front_controller() {
    auto* owner = process_allocator->allocate_object<FrontInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\front.cpp:402 FrontInf");
    if (owner->initialize()) goto failed;
    return owner;
failed:
    if (owner) {
        process_allocator->release_object<TaskInfo>(owner);
        owner = nullptr;
    }
    return nullptr;
}

std::int32_t FrontInf::initialize() {
    while (native_front_animation_ready_5c4a18 == 0)
        Sleep(10);
    AnimationFile* loaded_file = static_cast<NativeRendererAnmFindOrLoadView*>(
        current_animation_pool)->find_or_load_file_44eb30(5, "fronttr.anm");
    front_file = loaded_file;
    if (!loaded_file) {
        report_log_message(&diagnostic_log, native_front_resource_error_56f610);
        return -1;
    }
    if (load_stage_resources()) return -1;
    update_node = register_update_disabled(42, update_callback, this);
    draw_node = register_draw_disabled(58, draw_callback, this);
    field_150 = register_draw_disabled(52, secondary_draw_callback, this);
    return 0;
}

std::int32_t __cdecl FrontInf::update_callback(void* owner) {
    return static_cast<FrontInf*>(owner)->update();
}
std::int32_t __cdecl FrontInf::draw_callback(void* owner) {
    return static_cast<FrontInf*>(owner)->draw();
}
std::int32_t __cdecl FrontInf::secondary_draw_callback(void* owner) {
    return static_cast<FrontInf*>(owner)->draw_secondary();
}

std::int32_t load_front_animation(void*) {
    if (!static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)
            ->load_file(5, "front.anm")) {
        report_log_message(&diagnostic_log, native_front_resource_error_56f610);
        return 1;
    }
    native_front_animation_ready_5c4a18 = 1;
    return 0;
}

int scene_resources::initialize_hud() {
    load_front_animation(nullptr);
    return 0;
}

int scene_resources::release_hud() {
    front_resource_worker.close_and_join();
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(5);
    return 0;
}

} // namespace th20
