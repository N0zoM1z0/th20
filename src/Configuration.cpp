#include "Configuration.hpp"

#include <windows.h>

namespace th20 {

InputBindingSlots::InputBindingSlots() = default;
InputBindings::InputBindings() {
    pad.shot = 0;
    pad.bomb = 1;
    pad.focus = 2;
    pad.pause = 3;
    pad.up = -1;
    pad.down = -1;
    pad.left = -1;
    pad.right = -1;
    alternate_pad.shot = 0;
    alternate_pad.bomb = 1;
    alternate_pad.focus = 5;
    alternate_pad.pause = 10;
    alternate_pad.up = -1;
    alternate_pad.down = -1;
    alternate_pad.left = -1;
    alternate_pad.right = -1;
    keyboard.shot = 'Z';
    keyboard.bomb = 'X';
    keyboard.focus = VK_SHIFT;
    keyboard.pause = VK_ESCAPE;
    keyboard.up = VK_UP;
    keyboard.down = VK_DOWN;
    keyboard.left = VK_LEFT;
    keyboard.right = VK_RIGHT;
}

ConfigurationFlags::ConfigurationFlags()
    : force_16bit_textures(0), reference_rasterizer(0), disable_fog(0), disable_direct_input(0),
      preload_music(0), disable_vsync(0), disable_text_detection(0), show_startup_dialog(1), hold_shot_to_focus(0) {}

} // namespace th20
