#include "Bullet.hpp"
#include "Session.hpp"
#include "FunctionChainController.hpp"
#include "NativeFileClearPoolView.hpp"
#include "EclDiagnostic.hpp"

#include <utility>
// Preserve the native out-of-line forwarding used by the pointer swaps.
template __declspec(noinline) EtamaArgInf*&& std::move<EtamaArgInf*&>(EtamaArgInf*&) noexcept;
template __declspec(noinline) std::_Ref_count_base*&&
std::move<std::_Ref_count_base*&>(std::_Ref_count_base*&) noexcept;

namespace th20 {
BulletController::~BulletController() {
    auto& bullets = pool;
    auto* iterator = bullets._Unchecked_begin();
    auto* end = bullets._Unchecked_end();
    for (; iterator != end; ++iterator) {
        auto& bullet = *iterator;
        bullet.metadata.reset();
    }
    session.context(view_index).set_bullet_controller(nullptr);
    ecl_diagnostic_hint("shutdown BulletInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->retire_file_animations(7, 0);
}
}
