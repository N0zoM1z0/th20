#include "SystemProtocol.hpp"
#include "WeaponStoneInfo.hpp"
#include "Session.hpp"
#include "FunctionChainController.hpp"
#include "SprtCtrlInf.hpp"
#include "DiagnosticLog.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {
extern const char corrupt_data_message[];
std::int32_t __cdecl weapon_stone_update_callback(void* owner);

void WeaponStoneInf::select_context(std::int32_t index) {
    view_index=index;
    context=&session.context(view_index);
}

void Context::set_weapon_stone_info(WeaponStoneInf* owner) {
    weapon_stones=owner;
}

std::int32_t WeaponStoneInf::draw() { return chain_action::continue_chain; }

std::int32_t __cdecl weapon_stone_draw_callback(void* owner) {
    return static_cast<WeaponStoneInf*>(owner)->draw();
}

std::int32_t WeaponStoneInf::initialize(std::int32_t index) {
    {
        ecl_diagnostic_hint("initialize WeaponStoneInf\n");
        select_context(index);
        auto& selected_context=*context;
        selected_context.set_weapon_stone_info(this);
        current_animation_pool->select_view(index);
    }
    auto* loaded_file=current_animation_pool->load_file(0x17,"aura.anm");
    animation_file=loaded_file;
    if (loaded_file==nullptr) {
        report_log_message(&diagnostic_log,corrupt_data_message);
        return -1;
    }
    update_node=register_update(update_priority::weapon_stones,weapon_stone_update_callback,this);
    draw_node=register_draw(draw_priority::weapon_stones,weapon_stone_draw_callback,this);
    configure_from_record(1);
    configure_from_record(0);
    active_frames=0;
    bullet_cancel_timer=0;
    return 0;
}
}
