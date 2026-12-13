#pragma once

#include <cstddef>
#include <cstdint>

struct IDirectSoundBuffer;

namespace th20 {

struct SoundEffectDefinition {
    std::int32_t id, file_index;
    std::int16_t volume, cooldown;
    std::uint32_t play_flags, retained_10;
};
static_assert(sizeof(SoundEffectDefinition) == 20);

struct SoundEffectRequest {
    std::int32_t id = 0, count = 0;
    std::int32_t pans[128]{};
};
static_assert(sizeof(SoundEffectRequest) == 0x208);

struct SoundCommand {
    std::int32_t type, argument, stage;
    char name[256];
    SoundCommand() noexcept;
};
static_assert(sizeof(SoundCommand) == 0x10c);

struct SoundEffectChannel {
    IDirectSoundBuffer* buffer;
    std::int32_t cooldown;
    const SoundEffectDefinition* definition;
    std::int32_t id, pan, was_playing;
    SoundEffectChannel() noexcept;
    void release();
    void bind_definition(std::int32_t id);
    void play(std::int32_t pan);
    std::int32_t initialize_buffer();
    void stop();
    void resume();
    void set_pan(std::int32_t value);
    // Original 22-byte scalar sound-channel cooldown setter folds to
    // the existing original EnemyPattern::set_base_kind physical code.
    void set_cooldown(std::int32_t value);
};
static_assert(sizeof(void*) != 4 || sizeof(SoundEffectChannel) == 24);
static_assert(sizeof(void*) != 4 || offsetof(SoundEffectChannel, definition) == 8);

// Constructor contributions are exact, but authored versus compiler-generated
// origin remains open. These records do not initialize the enclosing SoundInf.

} // namespace th20
