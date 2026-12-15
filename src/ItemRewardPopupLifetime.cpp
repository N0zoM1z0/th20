#include "ItemRewardPopupQueue.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"

namespace th20 {
SmallScoreInf::SmallScoreInf() noexcept
    : animation_file(nullptr), current(0), unread_word(0), view_index(0), context(nullptr) {
    ecl_diagnostic_hint("initialize SmallScoreInf\n");
}
void SmallScoreInf::enable() {
    update_node->enable();
    draw_node->enable();
}

SmallScoreInf::~SmallScoreInf() {
    ecl_diagnostic_hint("shutdown SmallScoreInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
}
}
