#pragma once
#include "SoundInf.hpp"

namespace th20 {
// Native factories access the actual DirectSound pointer at owner offset zero.
// Construction and retirement are defined in the sound lifetime sources.
class SoundDeviceOwner {
public:
    IDirectSound8* direct_sound;
    SoundDeviceOwner() noexcept;
    ~SoundDeviceOwner();
    IDirectSound8* get_direct_sound() const;
    HRESULT initialize(HWND, DWORD, DWORD, DWORD, DWORD);
    HRESULT set_primary_format(DWORD, DWORD, DWORD);
    HRESULT create_memory_stream(StreamingSound**, BYTE*, ULONG, TrackFormat*,
        DWORD, GUID, DWORD, DWORD, HANDLE);
    HRESULT create_file_stream(StreamingSound**, const char*, DWORD, GUID, DWORD, DWORD, HANDLE, TrackFormat*);
};
static_assert(sizeof(void*) != 4 || sizeof(SoundDeviceOwner) == 4);
}
