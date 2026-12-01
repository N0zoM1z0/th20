#include "WeaponStoneInfo.hpp"
#include "Session.hpp"
#include "FunctionChainController.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "DiagnosticLog.hpp"
#include "EclDiagnostic.hpp"

namespace th20 {
extern const char native_front_resource_error_56f610[];
std::int32_t __cdecl weapon_stone_update_callback(void* owner);

void WeaponStoneInfo::select_context(std::int32_t index) {
    view_index=index;
    context=&session.context(view_index);
}

void Context::set_weapon_stone_info(WeaponStoneInfo* owner) {
    overlay_owner=owner;
}

std::int32_t WeaponStoneInfo::draw() { return 1; }

std::int32_t __cdecl weapon_stone_draw_callback(void* owner) {
    return static_cast<WeaponStoneInfo*>(owner)->draw();
}

std::int32_t WeaponStoneInfo::initialize(std::int32_t index) {
    {
        ecl_diagnostic_hint("initialize WeaponStoneInf\n");
        select_context(index);
        auto& selected_context=*context;
        selected_context.set_weapon_stone_info(this);
        current_animation_pool->select_view(index);
    }
    auto* loaded_file=static_cast<NativeRendererAnmFindOrLoadView*>(
        current_animation_pool)->load_file(0x17,"aura.anm");
    animation_file=loaded_file;
    if (loaded_file==nullptr) {
        report_log_message(&diagnostic_log,native_front_resource_error_56f610);
        return -1;
    }
    update_node=register_update(0x1b,weapon_stone_update_callback,this);
    draw_node=register_draw(0x37,weapon_stone_draw_callback,this);
    configure_from_record(1);
    configure_from_record(0);
    timer_10=0;
    timer_64=0;
    return 0;
}
}
