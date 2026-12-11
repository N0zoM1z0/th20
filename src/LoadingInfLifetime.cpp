#include "LoadingInf.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "NativeFileClearPoolView.hpp"
#include "SceneResources.hpp"
#include "TextLine.hpp"

namespace th20 {

LoadingInf* current_loading = nullptr;

void release_scene_task_4217c0(void*);
void release_progress_save_manager();

LoadingInf::LoadingInf() noexcept {
    ecl_diagnostic_hint("initialize LoadingInf\n");
    current_loading = this;
    flags |= 2u;
}

LoadingInf::~LoadingInf() {
    ecl_diagnostic_hint("shutdown LoadingInf\n");
    worker.close_and_join();
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    release_shared_scene_resources();
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(1);
    current_loading = nullptr;
    release_scene_task_4217c0(current_ascii);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(0);
    release_progress_save_manager();
}

template LoadingInf* DiagnosticAllocator::allocate_object<LoadingInf>(const char*);
template void DiagnosticAllocator::release_object<LoadingInf>(LoadingInf*);

TaskInfo* create_title_scene_4d85c0() {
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
