#include "ProgressSaveManager.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {

template ScoreInf* DiagnosticAllocator::allocate_object<ScoreInf>(const char*);
template void DiagnosticAllocator::release_object<ScoreInf>(ScoreInf*);

void create_progress_save_manager() {
    progress_save_manager = process_allocator->allocate_object<ScoreInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\score.cpp:118 ScoreInf");
}

void release_progress_save_manager() {
    if (progress_save_manager) {
        process_allocator->release_object(progress_save_manager);
        progress_save_manager = nullptr;
    }
    progress_save_manager = nullptr;
}

} // namespace th20
