#include "GameplayProtocol.hpp"
#include "ItemResourceOwners.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "SprtCtrlInf.hpp"
#include <cstring>

using namespace th20;

StoneMenuInf::StoneMenuInf() : file(nullptr), visible(0), saved_selection(0) {
    std::memset(names, 0, sizeof(names));
    std::memset(descriptions, 0, sizeof(descriptions));
    state = stone_menu_state::closed;
    gauge_faded = 0;
    view_index = 0;
    context = nullptr;
}

StoneMenuInf::~StoneMenuInf() {
    ecl_diagnostic_hint("shitdown StoneMenuInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    category_highlight.retire();
    category_banner.retire();
    description_anchor.retire();
    selection_backdrop.retire();
    current_animation_pool->release_file_slot(24);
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
        process_allocator->release_object(static_cast<TaskInf*>(menu));
        menu = nullptr;
    }
    return nullptr;
}

void release_stone_menu(int) {
    if (process_stone_menu) {
        process_allocator->release_object(static_cast<TaskInf*>(process_stone_menu));
        process_stone_menu = nullptr;
    }
}
} // namespace th20::scene_resources
