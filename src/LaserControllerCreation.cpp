#include "LaserParameters.hpp"
#include "Context.hpp"
#include "Session.hpp"
#include "GameController.hpp"
#include "ClockScalar.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "DiagnosticLog.hpp"
#include "FunctionChainController.hpp"

namespace th20 {
template LaserController* DiagnosticAllocator::allocate_object<LaserController>(const char*);

LaserController* create_laser_controller(std::int32_t index) {
    auto* owner = process_allocator->allocate_object<LaserController>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:163 LaserInf");
    if (!owner) return nullptr;
    if (owner->initialize(index)) goto cleanup;
    return owner;
cleanup:
    if (owner) {
        process_allocator->release_object(owner);
        owner = nullptr;
    }
    return nullptr;
}

std::int32_t LaserController::initialize(std::int32_t index) {
    AnimationFile* loaded_file = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->
        find_or_load_file_44eb30(7, "bullet.anm");
    file = loaded_file;
    if (!loaded_file) {
        report_log_message(&diagnostic_log, "敵弾データが見つかりません。データが壊れています\r\n");
        return -1;
    }
    update_node = register_update_disabled(37, update_callback, this);
    draw_node = register_draw_disabled(39, draw_callback, this);
    auto& selected = session.context(index);
    selected.set_laser_controller(this);
    select_context(index);
    auto& list = active;
    list.reset(nullptr);
    return 0;
}

std::int32_t LaserController::update_callback(void* owner) {
    if (current_game_controller->update_suppressed()) return 1;
    if (((current_game_controller->game_flags.bits >> 11) & 1u) != 0) return 1;
    if (current_game_controller->animation_frozen()) {
        float saved_clock = static_cast<float>(default_timer_clock);
        default_timer_clock.set(0.0f);
        std::int32_t result = static_cast<LaserController*>(owner)->update();
        default_timer_clock.set(saved_clock);
        return result;
    }
    return static_cast<LaserController*>(owner)->update();
}

std::int32_t LaserController::draw_callback(void* owner) {
    if (current_game_controller->draw_suppressed()) return 1;
    return static_cast<LaserController*>(owner)->draw();
}
} // namespace th20
