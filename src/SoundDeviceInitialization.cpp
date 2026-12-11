#include "SoundDeviceOwner.hpp"
#include <cstring>

namespace th20 {

IDirectSound8* SoundDeviceOwner::get_direct_sound() const {
    return direct_sound;
}

HRESULT SoundDeviceOwner::initialize(HWND window, DWORD cooperative_level, DWORD channels,
                                     DWORD sample_rate, DWORD bits) {
    if (direct_sound) {
        direct_sound->Release();
        direct_sound = nullptr;
    }
    HRESULT result = DirectSoundCreate8(nullptr, &direct_sound, nullptr);
    if (FAILED(result))
        return result;
    result = direct_sound->SetCooperativeLevel(window, cooperative_level);
    if (FAILED(result))
        return result;
    set_primary_format(channels, sample_rate, bits);
    return S_OK;
}

HRESULT SoundDeviceOwner::set_primary_format(DWORD channels, DWORD sample_rate, DWORD bits) {
    if (!direct_sound)
        return CO_E_NOTINITIALIZED;
    DSBUFFERDESC desc;
    std::memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_PRIMARYBUFFER;
    desc.dwBufferBytes = 0;
    desc.lpwfxFormat = nullptr;
    IDirectSoundBuffer* primary = nullptr;
    HRESULT result = direct_sound->CreateSoundBuffer(&desc, &primary, nullptr);
    if (FAILED(result))
        return result;
    if (!primary) {
        if (primary) {
            primary->Release();
            primary = nullptr;
        }
        return E_FAIL;
    }
    WAVEFORMATEX format;
    std::memset(&format, 0, sizeof(format));
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = channels;
    format.nSamplesPerSec = sample_rate;
    format.wBitsPerSample = bits;
    format.nBlockAlign = (format.wBitsPerSample / 8) * format.nChannels;
    format.nAvgBytesPerSec = format.nBlockAlign * format.nSamplesPerSec;
    result = primary->SetFormat(&format);
    if (FAILED(result))
        return result;
    if (primary) {
        primary->Release();
        primary = nullptr;
    }
    return S_OK;
}

} // namespace th20
