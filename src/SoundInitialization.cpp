#include "SoundInf.hpp"
#include "SoundDeviceOwner.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "DiagnosticLog.hpp"
#include <cstring>

namespace th20 {

// Native 72-entry file table at 0x005AEDF0, in resource loading order.
const char* sound_effect_files[72] = {
    "se_plst00.wav", "se_enep00.wav", "se_pldead00.wav", "se_power0.wav",
    "se_power1.wav", "se_tan00.wav", "se_tan01.wav", "se_tan02.wav",
    "se_ok00.wav", "se_cancel00.wav", "se_select00.wav", "se_gun00.wav",
    "se_cat00.wav", "se_lazer00.wav", "se_lazer01.wav", "se_enep01.wav",
    "se_damage00.wav", "se_item00.wav", "se_kira00.wav", "se_kira01.wav",
    "se_kira02.wav", "se_timeout.wav", "se_graze.wav", "se_powerup.wav",
    "se_pause.wav", "se_cardget.wav", "se_damage01.wav", "se_timeout2.wav",
    "se_invalid.wav", "se_slash.wav", "se_ch00.wav", "se_ch01.wav",
    "se_extend.wav", "se_cardget.wav", "se_nep00.wav", "se_bonus.wav",
    "se_bonus2.wav", "se_enep02.wav", "se_lazer02.wav", "se_nodamage.wav",
    "se_boon00.wav", "se_don00.wav", "se_boon01.wav", "se_ch02.wav",
    "se_ch03.wav", "se_extend2.wav", "se_pin00.wav", "se_pin01.wav",
    "se_lgods1.wav", "se_lgods2.wav", "se_lgods3.wav", "se_lgods4.wav",
    "se_lgodsget.wav", "se_msl.wav", "se_msl2.wav", "se_pldead01.wav",
    "se_heal.wav", "se_msl3.wav", "se_fault.wav", "se_noise.wav",
    "se_etbreak.wav", "se_tan03.wav", "se_wolf.wav", "se_bonus4.wav",
    "se_big.wav", "se_item01.wav", "se_release.wav", "se_changeitem.wav",
    "se_trophy.wav", "se_warpl.wav", "se_warpr.wav", "se_notice.wav",
};

std::int32_t SoundInf::initialize(HWND owner_window) {
    requests.fill({-1, 0, {}});
    device_owner = process_allocator->allocate_object<SoundDeviceOwner>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\core\\sound.cpp:255 CSoundManager");
    if (FAILED(device_owner->initialize(owner_window, DSSCL_PRIORITY, 2, 44100, 16))) {
        report_log_message(&diagnostic_log, "DirectSound \x83I\x83u\x83W\x83""F\x83N\x83g\x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xaa\x8e\xb8\x94s\x82\xb5\x82\xbd\x82\xe6\r\n");
        if (device_owner) {
            process_allocator->release_object(device_owner);
            device_owner = nullptr;
        }
        return -1;
    }
    direct_sound = device_owner->get_direct_sound();
    notify_thread = nullptr;

    DSBUFFERDESC desc;
    std::memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    desc.dwFlags = DSBCAPS_GLOBALFOCUS | DSBCAPS_LOCSOFTWARE;
    desc.dwBufferBytes = 0x8000;
    WAVEFORMATEX format;
    std::memset(&format, 0, sizeof(format));
    format.cbSize = 0;
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 2;
    format.nSamplesPerSec = 44100;
    format.nAvgBytesPerSec = 176400;
    format.nBlockAlign = 4;
    format.wBitsPerSample = 16;
    desc.lpwfxFormat = &format;
    if (FAILED(direct_sound->CreateSoundBuffer(&desc, &silent_buffer, nullptr)))
        return -1;
    void* first;
    void* second;
    DWORD first_size, second_size;
    if (FAILED(silent_buffer->Lock(0, 0x8000, &first, &first_size, &second, &second_size, 0)))
        return -1;
    std::memset(first, 0, first_size);
    silent_buffer->Unlock(first, first_size, second, second_size);
    silent_buffer->Play(0, 0, DSBPLAY_LOOPING);
    music_level = 100;
    effect_level = 100;
    SetTimer(owner_window, 0, 250, nullptr);
    window = owner_window;
    for (std::int32_t index = 0; index < 72; ++index) {
        if (process_sound.load_effect(index, sound_effect_files[index])) {
            report_log_message(&diagnostic_log, "error : Sound \x83t\x83@\x83""C\x83\x8b\x82\xaa\x93\xc7\x82\xdd\x8d\x9e\x82\xdf\x82\xc8\x82\xa2 \x83""f\x81[\x83^\x82\xf0\x8am\x94""F %s\r\n", sound_effect_files[index]);
            return 1;
        }
    }
    for (auto& channel : process_sound.effects) {
        if (channel.initialize_buffer())
            return -1;
    }
    source_buffers.fill(nullptr);
    report_log_message(&diagnostic_log, "DirectSound \x82\xcd\x90\xb3\x8f\xed\x82\xc9\x8f\x89\x8a\xfa\x89\xbb\x82\xb3\x82\xea\x82\xdc\x82\xb5\x82\xbd\r\n");
    return 0;
}

} // namespace th20
