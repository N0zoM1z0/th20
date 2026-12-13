#include "ItemResourceOwners.hpp"
#include "NativeFileClearPoolView.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"

using namespace th20;

EffectInf::EffectInf() noexcept
    : files{nullptr}, field_1c(0), handle_cursor(0), field_24(0), ready(0),
      view_index(0), context(nullptr) {
    ecl_diagnostic_hint("initialize EffectInf\n");
}

EffectInf::~EffectInf() {
    worker.close_and_join();
    reset_requests();
    ecl_diagnostic_hint("shutdown EffectInf\n");
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(8);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(7);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(21);
}


void EffectInf::reset_requests() {
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->retire_file_animations(8, 1);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->retire_file_animations(7, 1);
    requests.fill({});
}
