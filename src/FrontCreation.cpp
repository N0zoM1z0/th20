#include "SystemProtocol.hpp"
#include "FrontCreation.hpp"
#include "HudGauge.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "DiagnosticLog.hpp"
#include "FunctionChainController.hpp"
#include "SceneResources.hpp"
#include "Worker.hpp"
#include <windows.h>

namespace th20 {

Worker front_resource_worker{};
std::uint32_t front_animation_loaded = 0;
extern const char corrupt_data_message[];

FrontInf* create_front_controller() {
    auto* owner = process_allocator->allocate_object<FrontInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\front.cpp:402 FrontInf");
    if (owner->initialize()) goto failed;
    return owner;
failed:
    if (owner) {
        process_allocator->release_object<TaskInf>(owner);
        owner = nullptr;
    }
    return nullptr;
}

std::int32_t FrontInf::initialize() {
    while (front_animation_loaded == 0)
        Sleep(10);
    SprtGroupInf* loaded_file = current_animation_pool->find_or_load_file(5, "fronttr.anm");
    front_file = loaded_file;
    if (!loaded_file) {
        report_log_message(&diagnostic_log, corrupt_data_message);
        return -1;
    }
    if (load_stage_resources()) return -1;
    update_node = register_update_disabled(update_priority::front_hud, update_callback, this);
    draw_node = register_draw_disabled(draw_priority::front_hud, draw_callback, this);
    secondary_draw_node = register_draw_disabled(draw_priority::front_spell_timer, secondary_draw_callback, this);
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
    if (!current_animation_pool
            ->load_file(5, "front.anm")) {
        report_log_message(&diagnostic_log, corrupt_data_message);
        return 1;
    }
    front_animation_loaded = 1;
    return 0;
}

int scene_resources::initialize_hud() {
    load_front_animation(nullptr);
    return 0;
}

int scene_resources::release_hud() {
    front_resource_worker.close_and_join();
    current_animation_pool->release_file_slot(5);
    return 0;
}

} // namespace th20
