#include "OptionTaskInf.hpp"
#include "FunctionChainController.hpp"
#include "Graphics.hpp"
#include "SoundInf.hpp"

namespace th20 {
extern std::int32_t music_volume, effect_volume;
std::int32_t option_music_attenuation_5c0014;
extern const float native_one;

std::int32_t option_update_callback(void* option) {
    return static_cast<OptionTaskInf*>(option)->update();
}

std::int32_t option_draw_callback(void* option) {
    return static_cast<OptionTaskInf*>(option)->draw();
}

std::int32_t OptionTaskInf::initialize(const Vector3* origin) {
    update_node = register_update(10, option_update_callback, this);
    draw_node = register_draw(94, option_draw_callback, this);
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
    music_volume = static_cast<std::int8_t>(process_graphics.configuration.value_7e);
    process_sound.queue_volume_update();
    effect_volume = static_cast<std::int8_t>(process_graphics.configuration.value_7f);
    float scale = static_cast<float>(music_volume) / 100.0f;
    if (effect_volume != 0) {
        scale = native_one - scale;
        scale *= scale;
        scale *= scale;
        scale = native_one - scale;
        option_music_attenuation_5c0014 = static_cast<int>(5000.0f * scale) - 5000;
    } else {
        option_music_attenuation_5c0014 = -10000;
    }
}
}
