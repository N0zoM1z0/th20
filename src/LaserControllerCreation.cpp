#include "AnimationProtocol.hpp"
#include "SystemProtocol.hpp"
#include "LaserParameters.hpp"
#include "Context.hpp"
#include "Session.hpp"
#include "GameController.hpp"
#include "ClockScalar.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "DiagnosticLog.hpp"
#include "FunctionChainController.hpp"

namespace th20 {
template LaserInf* DiagnosticAllocator::allocate_object<LaserInf>(const char*);

LaserInf* create_laser_controller(std::int32_t index) {
    auto* owner = process_allocator->allocate_object<LaserInf>(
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

std::int32_t LaserInf::initialize(std::int32_t index) {
    SprtGroupInf* loaded_file = current_animation_pool->
        find_or_load_file(anm_file_slot::bullet, "bullet.anm");
    file = loaded_file;
    if (!loaded_file) {
        report_log_message(&diagnostic_log, "敵弾データが見つかりません。データが壊れています\r\n");
        return -1;
    }
    update_node = register_update_disabled(update_priority::laser, update_callback, this);
    draw_node = register_draw_disabled(draw_priority::laser, draw_callback, this);
    auto& selected = session.context(index);
    selected.set_laser_controller(this);
    select_context(index);
    auto& list = active;
    list.reset(nullptr);
    return 0;
}

std::int32_t LaserInf::update_callback(void* owner) {
    if (current_game_controller->update_suppressed()) return chain_action::continue_chain;
    if (((current_game_controller->game_flags.bits >> game_flag::object_updates_frozen_bit) & 1u) != 0) return chain_action::continue_chain;
    if (current_game_controller->animation_frozen()) {
        float saved_clock = static_cast<float>(default_timer_clock);
        default_timer_clock.set(0.0f);
        std::int32_t result = static_cast<LaserInf*>(owner)->update();
        default_timer_clock.set(saved_clock);
        return result;
    }
    return static_cast<LaserInf*>(owner)->update();
}

std::int32_t LaserInf::draw_callback(void* owner) {
    if (current_game_controller->draw_suppressed()) return chain_action::continue_chain;
    return static_cast<LaserInf*>(owner)->draw();
}
} // namespace th20
