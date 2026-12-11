#include "SoundDeviceOwner.hpp"
#include "DiagnosticObjectFactories.hpp"

namespace th20 {
SoundDeviceOwner::~SoundDeviceOwner() {
    if (direct_sound) {
        direct_sound->Release();
        direct_sound = nullptr;
    }
}

template SoundDeviceOwner* DiagnosticAllocator::allocate_object<SoundDeviceOwner>(const char*);
template void DiagnosticAllocator::release_object<SoundDeviceOwner>(SoundDeviceOwner*);

} // namespace th20
