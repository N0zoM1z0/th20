// Renderer update of the secondary list under lock slot 9.
#include "SystemProtocol.hpp"
#include "LockRegistry.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationRendererUpdates.hpp"
#include "IntrusiveLink.hpp"
#include "Animation.hpp"
#include <mutex>
#include <cstdint>
namespace th20 {

int __fastcall animation_renderer_update_secondary(SprtCtrlInf* pool) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    static_cast<SprtCtrlInf*>(pool)->staged_draw_count=0;
    animation_list_update_secondary(&static_cast<SprtCtrlInf*>(pool)->renderers[0]);
    return chain_action::continue_chain;
}
}
