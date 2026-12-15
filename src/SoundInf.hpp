#pragma once
#include "Win32SoundApi.hpp"
#include <array>
#include <memory_resource>
#include <vector>
#include "SoundEffects.hpp"

namespace th20 {
// Complete native storage. Unnamed scalars retain observed offsets;
// original startup remains an open interface; shutdown owns resource retirement.
// All fields have native storage evidence; there is no appended service context.
class CSoundManager;
class CStreamingSound;
struct TrackFormat {
    char name[16];
    std::uint32_t file_offset, preload_bytes, loop_start, total_bytes;
    WAVEFORMATEX format;
};
static_assert(sizeof(TrackFormat) == 52);
struct PreloadedTrack {
    TrackFormat* format;
    std::uint8_t* allocation;
    std::uint8_t* current;
    std::uint32_t size;
};
static_assert(sizeof(void*) != 4 || sizeof(PreloadedTrack) == 16);
extern SoundEffectDefinition sound_effect_definitions[90];
struct SoundInf {
    IDirectSound8* direct_sound = nullptr;
    IDirectSoundBuffer* silent_buffer = nullptr;
    HWND window = nullptr;
    CSoundManager* device_owner = nullptr;
    DWORD notify_thread_id = 0;
    HANDLE notify_thread = nullptr;
    std::uint32_t unread_word = 0;
    std::array<SoundEffectRequest, 12> requests;
    std::pmr::vector<PreloadedTrack> preloaded;
    std::int32_t preloaded_index = 0;
    TrackFormat* track_formats = nullptr;
    char current_track[256]{};
    std::array<SoundEffectChannel, 90> effects;
    std::array<IDirectSoundBuffer*, 72> source_buffers{nullptr};
    std::array<std::uint32_t, 72> duplicate_counts{};
    char queued_track[256]{};
    std::array<SoundCommand, 32> commands;
    char track_names[16][256]{{}};
    char music_file[256]{};
    CStreamingSound* stream = nullptr;
    std::uint32_t unread_stream_word = 0;
    HANDLE notification = nullptr;
    std::uint32_t unread_notification_word = 0;
    // Base added to every streamed wave file position; cleared at construction
    // and not otherwise written in this build.
    std::uint32_t wave_file_base_offset = 0;
    std::uint32_t trailing_unread_word = 0;
    // Configured music and effect levels (0-100), from Configuration
    // value_7e and value_7f; CSound applies them to music and effect buffers.
    std::int32_t music_level = 0, effect_level = 0;
    // Music level converted to a DirectSound volume (hundredths of a decibel,
    // -10000 when muted) and scaled by 9/10. No reader is known in this build.
    std::int32_t music_directsound_volume = 0;
    SoundInf() noexcept;
    ~SoundInf();
    void set_effect_pan_at(std::int32_t id,float position);
    void cancel_effect(std::int32_t id);
    void request_effect(std::int32_t id, std::int32_t pan);
    void request_effect_at(std::int32_t id, float x);
    void enqueue(std::int32_t type, std::int32_t argument, const char* name);
    void queue_volume_update();
    IDirectSound8* get_direct_sound() const;
    std::int32_t ready() const;
    std::int32_t update_levels();
    std::int32_t initialize(HWND);
    std::int32_t load_effect(std::int32_t, const char*);
    std::int32_t load_track_formats(const char*);
    std::int32_t poll();
    void resume_channels();
    void queue_resume_music();
    void queue_pause_music();
    void seek_music(double seconds);
    double music_elapsed_seconds();
    void update_streams();
    std::int32_t preload(std::int32_t, const char*);
    std::int32_t load_track(std::int32_t);
    std::int32_t start_file_stream(const char*);
    std::int32_t find_track(const char*);
    void stop_stream();
    std::int32_t shutdown();
    char* queued_track_name();
    void clear_queued_track();
    void clear_effect_requests();
    void fade_out(float);
    void free_preload(std::int32_t);
    std::int32_t reopen_track(const char*);
};
extern SoundInf process_sound;
DWORD WINAPI sound_notification_thread(void*);
#if defined(_M_IX86)
static_assert(sizeof(SoundInf) == 0x57e8);
static_assert(offsetof(SoundInf, requests) == 0x1c);
static_assert(offsetof(SoundInf, preloaded) == 0x187c);
static_assert(offsetof(SoundInf, effects) == 0x1994);
static_assert(offsetof(SoundInf, commands) == 0x2544);
static_assert(offsetof(SoundInf, stream) == 0x57c4);
static_assert(offsetof(SoundInf, wave_file_base_offset) == 0x57d4);
static_assert(offsetof(SoundInf, music_level) == 0x57dc);
static_assert(offsetof(SoundInf, effect_level) == 0x57e0);
static_assert(offsetof(SoundInf, music_directsound_volume) == 0x57e4);
#endif
}
