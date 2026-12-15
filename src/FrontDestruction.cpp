#include "GameplayProtocol.hpp"
#include "HudGauge.hpp"
#include "ItemResourceOwners.hpp"
#include "FunctionChainController.hpp"
#include "SprtCtrlInf.hpp"
#include "EclDiagnostic.hpp"

using namespace th20;

void StoneMenuInf::retire_immediately() {
    category_highlight.retire();
    category_banner.retire();
    description_anchor.retire();
    selection_backdrop.retire();
    selection_cursor.retire();
    stone_gauge.retire();
    character_preview.retire();
    visible = 0;
    state = stone_menu_state::closed;
}

namespace th20 {
FrontInf::~FrontInf() {
    ecl_diagnostic_hint("shutdown FrontInf\n");
    retire_for_transition();
    stone_menu_info()->retire_immediately();
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    process_chain->remove(secondary_draw_node);
    update_node = nullptr;
    {
        start_difficulty_banner.retire();
        retire_only_handle.retire();
    }
    for (int i = 0; i < 10; ++i) {
        bonus_digit_handles[i].retire();
    }
    timer_digit_handles[0].retire();
    timer_digit_handles[1].retire();
    current_animation_pool->retire_file_animations(5, 0);
    current_front = nullptr;
}
}
