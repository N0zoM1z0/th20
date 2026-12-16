// RendererPool classification: runs the primary and secondary
// classification, the classification action and the staging follow-up.
#include "SystemProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "LockRegistry.hpp"
#include <mutex>
#include <cstdint>
namespace th20 {
int SprtCtrlInf::select_renderer_group(int identifier) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    for(int view=0;view<1;++view) {
        auto* first=&renderers[view];
        int count=first->classify_primary(identifier);
        if(count!=0) {
            select_draw_layer(identifier,view);
            apply_renderer_staging(&renderers[view]);
        }
        auto* second=&renderers[view];
        count=second->classify_secondary(identifier);
        if(count!=0) {
            select_draw_layer(identifier,view);
            apply_renderer_staging(&renderers[view]);
        }
    }
    return chain_action::continue_chain;
}
}
