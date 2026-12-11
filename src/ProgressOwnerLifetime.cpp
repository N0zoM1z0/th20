#include "ProgressSaveManager.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

template ProgressSaveManager* DiagnosticAllocator::allocate_object<ProgressSaveManager>(const char*);
template void DiagnosticAllocator::release_object<ProgressSaveManager>(ProgressSaveManager*);

void create_progress_save_manager() {
    progress_save_manager_5c6108 = process_allocator->allocate_object<ProgressSaveManager>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\score.cpp:118 ScoreInf");
}

void release_progress_save_manager() {
    if (progress_save_manager_5c6108) {
        process_allocator->release_object(progress_save_manager_5c6108);
        progress_save_manager_5c6108 = nullptr;
    }
    progress_save_manager_5c6108 = nullptr;
}

} // namespace th20
