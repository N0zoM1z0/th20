#include "ItemRewardPopupQueue.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"

namespace th20 {
ItemRewardPopupQueue::ItemRewardPopupQueue() noexcept
    : animation_file(nullptr), current(0), field_18(0), view_index(0), context(nullptr) {
    ecl_diagnostic_hint("initialize SmallScoreInf\n");
}
void ItemRewardPopupQueue::enable() {
    update_node->enable();
    draw_node->enable();
}

ItemRewardPopupQueue::~ItemRewardPopupQueue() {
    ecl_diagnostic_hint("shutdown SmallScoreInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
}
}
