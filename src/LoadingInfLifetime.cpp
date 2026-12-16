#include "SystemProtocol.hpp"
#include "LoadingInf.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "SprtCtrlInf.hpp"
#include "SceneResources.hpp"
#include "TextLine.hpp"

namespace th20 {

LoadingInf* current_loading = nullptr;

void release_scene_task(void*);
void release_progress_save_manager();

LoadingInf::LoadingInf() noexcept {
    ecl_diagnostic_hint("initialize LoadingInf\n");
    current_loading = this;
    flags |= task_flag::first_update_pending;
}

LoadingInf::~LoadingInf() {
    ecl_diagnostic_hint("shutdown LoadingInf\n");
    worker.close_and_join();
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    release_shared_scene_resources();
    current_animation_pool->release_file_slot(1);
    current_loading = nullptr;
    release_scene_task(current_ascii);
    current_animation_pool->release_file_slot(0);
    release_progress_save_manager();
}

template LoadingInf* DiagnosticAllocator::allocate_object<LoadingInf>(const char*);
template void DiagnosticAllocator::release_object<LoadingInf>(LoadingInf*);

TaskInf* create_title_scene() {
    LoadingInf* loading = process_allocator->allocate_object<LoadingInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\loading.cpp:239 LoadingInf");
    if (!loading)
        return nullptr;
    if (loading->initialize() != 0)
        goto failed;
    return loading;
failed:
    if (loading) {
        process_allocator->release_object(loading);
        loading = nullptr;
    }
    return nullptr;
}

} // namespace th20
