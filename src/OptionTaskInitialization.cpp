#include "SystemProtocol.hpp"
#include "OptionTaskInf.hpp"
#include "FunctionChainController.hpp"
#include "Graphics.hpp"
#include "SoundInf.hpp"

namespace th20 {

std::int32_t option_update_callback(void* option) {
    return static_cast<OptionTaskInf*>(option)->update();
}

std::int32_t option_draw_callback(void* option) {
    return static_cast<OptionTaskInf*>(option)->draw();
}

std::int32_t OptionTaskInf::initialize(const FVector* origin) {
    update_node = register_update(update_priority::option_menu, option_update_callback, this);
    draw_node = register_draw(draw_priority::option_menu, option_draw_callback, this);
    enable();
    cursor = 0;
    cursor.set_wrapping(1);
    timer = 0;
    shake_timer = 0;
    flash_timer = 0;
    position = *origin;
    return 0;
}

void OptionTaskInf::change_state(std::int32_t value) {
    state = value;
    timer = 0;
}

void SoundInf::queue_volume_update() {
    enqueue(8, 0, "SetVol");
}

void OptionTaskInf::apply_volume() {
    process_sound.music_level = static_cast<std::int8_t>(process_graphics.configuration.music_volume);
    process_sound.queue_volume_update();
    process_sound.effect_level = static_cast<std::int8_t>(process_graphics.configuration.effect_volume);
    float scale = static_cast<float>(process_sound.music_level) / 100.0f;
    if (process_sound.effect_level != 0) {
        scale = 1.0f - scale;
        scale *= scale;
        scale *= scale;
        scale = 1.0f - scale;
        process_sound.music_directsound_volume = static_cast<int>(5000.0f * scale) - 5000;
    } else {
        process_sound.music_directsound_volume = -10000;
    }
}
}
