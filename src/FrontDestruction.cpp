#include "HudGauge.hpp"
#include "ItemResourceOwners.hpp"
#include "FunctionChainController.hpp"
#include "NativeFileClearPoolView.hpp"
#include "EclDiagnostic.hpp"

using namespace th20;

void StoneMenuInf::retire_immediately() {
    handle_c4.retire();
    handle_cc.retire();
    handle_d0.retire();
    handle_c8.retire();
    handle_d8.retire();
    handle_e0.retire();
    handle_e4.retire();
    visible = 0;
    state = 0;
}

namespace th20 {
FrontInf::~FrontInf() {
    ecl_diagnostic_hint("shutdown FrontInf\n");
    retire_for_transition();
    stone_menu_info()->retire_immediately();
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    process_chain->remove(field_150);
    update_node = nullptr;
    {
        handle_f8.retire();
        handle_110.retire();
    }
    for (int i = 0; i < 10; ++i) {
        handles_94[i].retire();
    }
    handles_48[0].retire();
    handles_48[1].retire();
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->retire_file_animations(5, 0);
    current_front = nullptr;
}
}
