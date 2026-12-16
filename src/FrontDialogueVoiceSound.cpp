#include "Graphics.hpp"
#include "ProgressSaveManager.hpp"
#include "SoundInf.hpp"
#include <cstdint>

namespace th20 {

extern const char sound_command_name[];

std::int32_t Graphics::play_front_dialogue_voice(
    std::int32_t selector, std::int32_t voice_id) {
    if (process_graphics.uses_preloaded_music())
        process_sound.enqueue(4, 0, sound_command_name);
    process_sound.enqueue(2, selector, sound_command_name);
    progress_save_manager->metadata().music_heard[voice_id] = 1;
    return 0;
}

} // namespace th20
