#include "SystemProtocol.hpp"
#include "IntrusiveListAnimation.hpp"
// RendererPool update wrapper: takes the lock and updates one list.
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include "AnimationRendererUpdates.hpp"
#include "IntrusiveLink.hpp"
#include "LockRegistry.hpp"
#include <cstdint>
#include <mutex>
namespace th20 {
int __fastcall animation_renderer_update(SprtCtrlInf* pool) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
    animation_list_update(&static_cast<SprtCtrlInf*>(pool)->renderers[0].main);
    return chain_action::continue_chain;
}
}
