#include "ItemResourceOwners.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "NativeFileClearPoolView.hpp"
#include <cstring>

using namespace th20;

StoneMenuInf::StoneMenuInf() : file(nullptr), visible(0), saved_selection(0) {
    std::memset(names, 0, sizeof(names));
    std::memset(descriptions, 0, sizeof(descriptions));
    state = 0;
    field_210f8 = 0;
    view_index = 0;
    context = nullptr;
}

StoneMenuInf::~StoneMenuInf() {
    ecl_diagnostic_hint("shitdown StoneMenuInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    handle_c4.retire();
    handle_cc.retire();
    handle_d0.retire();
    handle_c8.retire();
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(24);
}

th20::StoneMenuInfo* th20::process_stone_menu = nullptr;

namespace th20::scene_resources {
StoneMenuInf* create_stone_menu(std::int32_t view) {
    auto* menu = process_allocator->allocate_object<StoneMenuInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\stonemenu.cpp:302 StoneMenuInf");
    if (menu->initialize(view) != 0) goto failed;
    process_stone_menu = menu;
    return menu;
failed:
    if (menu) {
        process_allocator->release_object(static_cast<TaskInfo*>(menu));
        menu = nullptr;
    }
    return nullptr;
}

void release_stone_menu(int) {
    if (process_stone_menu) {
        process_allocator->release_object(static_cast<TaskInfo*>(process_stone_menu));
        process_stone_menu = nullptr;
    }
}
} // namespace th20::scene_resources
