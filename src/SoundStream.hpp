#pragma once
#include "SoundInf.hpp"

namespace th20 {

class CWaveFile {
public:
    HMMIO mmio_handle;
    MMCKINFO chunk, riff_chunk;
    DWORD initial_size;
    MMIOINFO mmio_info;
    DWORD mode;
    BOOL memory_mode;
    BYTE* data;
    BYTE* current;
    ULONG data_size;
    HANDLE file;
    TrackFormat* format;
    const char* filename;
    DWORD paused_offset;
    DWORD loop_mode;

    CWaveFile() noexcept;
    ~CWaveFile();
    HRESULT close_file();
    HRESULT open_memory(BYTE*, ULONG, TrackFormat*, DWORD);
    HRESULT open_file(const char*, TrackFormat*, DWORD);
    HRESULT read(BYTE*, DWORD, DWORD*);
    HRESULT reset(bool loop, DWORD offset);
    HRESULT reopen(TrackFormat*, DWORD);
    DWORD file_position();
    DWORD saved_position() const;
    TrackFormat* get_format() const;
};

class CSound {
public:
    CSound(IDirectSoundBuffer**, DWORD, DWORD, CWaveFile*);
    virtual ~CSound();
    virtual HRESULT reset(DWORD offset);

    HRESULT stop(std::int32_t close_file);
    IDirectSoundBuffer* get_buffer(DWORD index);
    IDirectSoundBuffer* get_free_buffer();
    CWaveFile* get_wave() const;
    HRESULT reset_positions();
    void fade_out(float seconds);
    std::int32_t update_fade_out();
    std::int32_t update_fade_in();
    std::int32_t update_duck_in();
    std::int32_t update_duck_out();
    HRESULT pause();
    HRESULT resume();
    HRESULT reopen(TrackFormat*, DWORD);
    HRESULT set_volume(std::int32_t);
    HRESULT play(DWORD priority, DWORD flags, DWORD offset);
    HRESULT restore_buffer(IDirectSoundBuffer*, BOOL*);
    HRESULT fill_buffer(IDirectSoundBuffer*, BOOL, DWORD);

    // The native first buffer pointer is at +8. The natural MSVC alignment
    // follows the vptr; unclassified playback fields retain offset names.
    IDirectSoundBuffer** buffers;
    DWORD buffer_size;
    CWaveFile* wave;
    DWORD buffer_count;
    std::int32_t fade_progress, fade_total, fade_type;
    DWORD priority, play_flags, untouched_word, unread_play_word;
    double start_time, pause_time, accumulated_pause, unread_play_time;
    BOOL playing, paused;
    DSBUFFERDESC description;
    CSoundManager* manager;
};

class CStreamingSound : public CSound {
public:
    CStreamingSound(IDirectSoundBuffer*, DWORD, CWaveFile*, DWORD);
    ~CStreamingSound() override;
    HRESULT reset(DWORD offset) override;
    HRESULT recreate(TrackFormat* track);
    HRESULT change_track(TrackFormat* track);
    HRESULT handle_notification(BOOL repeat);
    double elapsed_seconds();
    void seek_seconds(double seconds);

    DWORD last_play_position, play_progress, next_write_offset;
    BOOL fill_silence;
    DWORD end_reached, notify_size;
    HANDLE notify_event;
    BOOL busy;
};

#if defined(_M_IX86)
static_assert(sizeof(CWaveFile) == 0xa0);
static_assert(offsetof(CWaveFile, mmio_info) == 0x30);
static_assert(offsetof(CWaveFile, mode) == 0x78);
static_assert(offsetof(CWaveFile, file) == 0x8c);
static_assert(offsetof(CWaveFile, format) == 0x90);
static_assert(sizeof(CSound) == 0x88);
static_assert(offsetof(CSound, buffers) == 8);
static_assert(offsetof(CSound, buffer_size) == 0xc);
static_assert(offsetof(CSound, wave) == 0x10);
static_assert(offsetof(CSound, buffer_count) == 0x14);
static_assert(offsetof(CSound, fade_type) == 0x20);
static_assert(offsetof(CSound, start_time) == 0x38);
static_assert(offsetof(CSound, playing) == 0x58);
static_assert(offsetof(CSound, description) == 0x60);
static_assert(sizeof(CStreamingSound) == 0xa8);
static_assert(offsetof(CStreamingSound, notify_size) == 0x9c);
static_assert(offsetof(CStreamingSound, busy) == 0xa4);
#endif

} // namespace th20
