#include "SoundDeviceOwner.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
CSoundManager::~CSoundManager() {
    if (direct_sound) {
        direct_sound->Release();
        direct_sound = nullptr;
    }
}

template CSoundManager* DiagnosticAllocator::allocate_object<CSoundManager>(const char*);
template void DiagnosticAllocator::release_object<CSoundManager>(CSoundManager*);

} // namespace th20
