#include "ItemResourceOwners.hpp"
#include "Session.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "FunctionChainController.hpp"
#include "DiagnosticLog.hpp"
#include <windows.h>

namespace th20 {
extern const char native_front_resource_error_56f610[];

void Context::set_effect_info(EffectInfo* value) { object_20 = value; }

} // namespace th20

using namespace th20;

void EffectInf::select_context(std::int32_t index) {
    view_index = index;
    context = &session.context(view_index);
}


std::int32_t EffectInf::load_files() {
    auto* bullet = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->load_file(7, "bullet.anm");
    files[1] = bullet;
    if (!bullet) {
        report_log_message(&diagnostic_log, native_front_resource_error_56f610);
        return -1;
    }
    auto* effect = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->load_file(8, "effect.anm");
    files[0] = effect;
    if (!effect) {
        report_log_message(&diagnostic_log, native_front_resource_error_56f610);
        return -1;
    }
    auto* screen = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->load_file(21, "screenswitch.anm");
    files[2] = screen;
    if (!screen) {
        report_log_message(&diagnostic_log, native_front_resource_error_56f610);
        return -1;
    }
    ready = 1;
    return 0;
}


std::int32_t EffectInf::draw() { return 1; }

namespace th20 {

std::int32_t __cdecl effect_update_callback(void* owner) {
    return static_cast<EffectInfo*>(owner)->process_queued_effects();
}
std::int32_t __cdecl effect_draw_callback(void* owner) {
    return static_cast<EffectInfo*>(owner)->draw();
}

} // namespace th20

using namespace th20;

std::int32_t EffectInf::initialize(std::int32_t index) {
    select_context(index);
    session.context(index).set_effect_info(this);
    load_files();
    update_node = register_update_disabled(41, effect_update_callback, this);
    draw_node = register_draw_disabled(42, effect_draw_callback, this);
    enable_callbacks();
    for (int i = 0; i < 1024; ++i) {
        requests[i].type = -1;
    }
    return 0;
}


std::uint32_t EffectInf::ready_value() { return ready; }


void EffectInf::wait_until_ready() {
    while (!ready_value()) {
        Sleep(1);
    }
}

namespace th20 {

namespace scene_resources {
EffectInfo* create_effects(int view) {
    auto* task = process_allocator->allocate_object<EffectInfo>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\effect.cpp:213 EffectInf");
    if (!task) return nullptr;
    if (task->initialize(view) != 0) goto failed;
    return task;
failed:
    if (task) {
        process_allocator->release_object(static_cast<TaskInfo*>(task));
        task = nullptr;
    }
    return nullptr;
}
}
}
