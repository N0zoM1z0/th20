#pragma once
#include "SoundInf.hpp"

namespace th20 {
// Native factories access the actual DirectSound pointer at owner offset zero.
// Construction and retirement are defined in the sound lifetime sources.
struct SoundDeviceOwner {
    IDirectSound8* direct_sound;
    SoundDeviceOwner() noexcept;
    ~SoundDeviceOwner();
    HRESULT create_memory_stream(StreamingSound**, BYTE*, ULONG, TrackFormat*,
        DWORD, GUID, DWORD, DWORD, HANDLE);
};
static_assert(sizeof(void*) != 4 || sizeof(SoundDeviceOwner) == 4);
}
