#include "SoundInf.hpp"
#include "SoundDeviceOwner.hpp"
#include "GameResourceIo.hpp"
#include "DiagnosticAllocator.hpp"
#include "EclDiagnostic.hpp"
#include <cstring>

namespace th20 {

IDirectSound8* SoundInf::get_direct_sound() const {
    return direct_sound;
}

std::int32_t SoundInf::ready() const {
    return device_owner != nullptr;
}

void SoundEffectChannel::bind_definition(std::int32_t requested) {
    cooldown = -1;
    const SoundEffectDefinition* record = sound_effect_definitions;
    while (record) {
        if (record->id == requested)
            break;
        ++record;
    }
    definition = record;
    id = requested;
}

std::int32_t SoundEffectChannel::initialize_buffer() {
    if (!process_sound.ready())
        return 0;
    {
        if (buffer) {
            buffer->Release();
            buffer = nullptr;
        }
        std::int32_t index = definition->file_index;
        if (process_sound.duplicate_counts[index] == 0)
            buffer = process_sound.source_buffers[index];
        else
            process_sound.get_direct_sound()->DuplicateSoundBuffer(process_sound.source_buffers[index], &buffer);
        ++process_sound.duplicate_counts[index];
    }
    return 0;
}

std::int32_t SoundInf::load_track_formats(const char* path) {
    track_formats = reinterpret_cast<TrackFormat*>(read_game_resource(path, nullptr, 0));
    return !track_formats ? -1 : 0;
}

using WaveChunkHeader = std::uint32_t;

char* find_wave_chunk(WaveChunkHeader* chunk, const char* tag, std::int32_t* size, std::uint32_t remaining) {
    while (remaining > 0) {
        *size = *reinterpret_cast<const std::uint32_t*>(&reinterpret_cast<const char*>(chunk)[sizeof(std::uint32_t)]);
        if (std::strncmp(reinterpret_cast<const char*>(chunk), tag, 4) == 0)
            return &reinterpret_cast<char*>(chunk)[sizeof(std::uint64_t)];
        remaining -= *size + 8;
        chunk = reinterpret_cast<WaveChunkHeader*>(reinterpret_cast<char*>(chunk) + *size + 8);
    }
    return nullptr;
}

std::int32_t SoundInf::load_effect(std::int32_t index, const char* path) {
    auto* resource = read_game_resource(path, nullptr, 0);
    if (!resource)
        return -1;

    {
        auto* cursor = reinterpret_cast<std::uint32_t*>(resource);
        if (std::strncmp(reinterpret_cast<const char*>(cursor), "RIFF", 4) != 0)
            goto cleanup;
        ++cursor;
        std::uint32_t size = *cursor;
        ++cursor;
        if (std::strncmp(reinterpret_cast<const char*>(cursor), "WAVE", 4) != 0)
            goto cleanup;
        ++cursor;
        std::int32_t chunk_size;
        auto* sample_data = find_wave_chunk(cursor,
                                            "fmt ", &chunk_size, size - 12);
        if (!sample_data)
            goto cleanup;
        WAVEFORMATEX format = *reinterpret_cast<WAVEFORMATEX*>(sample_data);
        sample_data = find_wave_chunk(cursor,
                                            "data", &chunk_size, size - 12);
        if (!sample_data)
            goto cleanup;

        DSBUFFERDESC desc;
        std::memset(&desc, 0, sizeof(desc));
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DSBCAPS_GLOBALFOCUS | DSBCAPS_CTRLPAN | DSBCAPS_CTRLVOLUME | DSBCAPS_LOCSOFTWARE;
        desc.dwBufferBytes = chunk_size;
        desc.lpwfxFormat = &format;
        if (FAILED(process_sound.get_direct_sound()->CreateSoundBuffer(
            &desc, &source_buffers[index], nullptr)))
            goto cleanup;
        void* first;
        void* second;
        DWORD first_size, second_size;
        if (FAILED(source_buffers[index]->Lock(0, chunk_size, &first, &first_size, &second, &second_size, 0)))
            goto cleanup;
        std::memcpy(first, sample_data, first_size);
        if (second_size)
            std::memcpy(second, sample_data + first_size, second_size);
        source_buffers[index]->Unlock(first, first_size, second, second_size);
        if (resource) {
            process_allocator->release_bytes(resource);
            resource = nullptr;
        }
        ecl_diagnostic_hint("Create Sound Buffer %s\n", path);
        return 0;
    }
cleanup:
    if (resource) {
        process_allocator->release_bytes(resource);
        resource = nullptr;
    }
    return 0;
}

} // namespace th20
