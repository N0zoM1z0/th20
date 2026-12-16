#include "SoundInf.hpp"
#include "Graphics.hpp"

namespace th20 {

std::int32_t SoundInf::update_levels() {
    for (auto& request : requests)
        request.id = -1;
    if (!device_owner)
        return -1;
    if (!direct_sound)
        return 0;
    music_level = static_cast<std::int8_t>(process_graphics.configuration.music_volume);
    effect_level = static_cast<std::int8_t>(process_graphics.configuration.effect_volume);
    float scale = static_cast<float>(music_level) / 100.0f;
    if (effect_level) {
        scale = 1.0f - scale;
        scale *= scale;
        scale *= scale;
        scale = 1.0f - scale;
        music_directsound_volume = static_cast<int>(5000.0f * scale) - 5000;
    } else {
        music_directsound_volume = -10000;
    }
    music_directsound_volume = (music_directsound_volume * 9) / 10;
    return 0;
}

} // namespace th20
