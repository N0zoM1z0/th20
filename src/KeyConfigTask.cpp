#include "MenuProtocol.hpp"
#include "SystemProtocol.hpp"
#include "KeyConfigTaskInf.hpp"
#include "FunctionChainController.hpp"
#include "TextLine.hpp"
namespace th20 {
void release_scene_task(void*);
std::int32_t keyconfig_update_callback(void* task) {
    return static_cast<KeyConfigTaskInf*>(task)->update();
}
std::int32_t keyconfig_draw_callback(void* task) {
    return static_cast<KeyConfigTaskInf*>(task)->draw();
}
std::int32_t KeyConfigTaskInf::initialize(const FVector* origin) {
    update_node = register_update(update_priority::option_menu,keyconfig_update_callback,this);
    draw_node = register_draw(draw_priority::option_menu,keyconfig_draw_callback,this);
    enable();
    cursor = 0;
    cursor.set_wrapping(1);
    timer = 0;
    position = *origin;
    refresh_devices = 1;
    selected_view = 0;
    change_mode(key_config_mode::starting);
    return 0;
}
void KeyConfigTaskInf::change_substate(std::int32_t value) {
    substate = value;
    timer = 0;
}
void KeyConfigTaskInf::change_mode(std::int32_t value) {
    mode = value;
    substate = 0;
    timer = 0;
}
std::int32_t KeyConfigTaskInf::update() {
    switch (mode) {
    case key_config_mode::starting: change_mode(key_config_mode::device_select); break;
    case key_config_mode::device_select: update_devices(); break;
    case key_config_mode::bindings: update_bindings(); break;
    case key_config_mode::closing:
        if (timer.at_least(10)) {
            release_scene_task(this);
            return chain_action::continue_chain;
        }
        break;
    }
    timer++;
    if (shake_timer.greater_than(0))
        shake_timer--;
    return chain_action::continue_chain;
}
std::int32_t KeyConfigTaskInf::draw() {
    switch(mode) {
    default: goto done;
    case key_config_mode::device_select: draw_devices(); break;
    case key_config_mode::bindings: draw_bindings(); break;
    }
done:
    current_ascii->set_font(0);
    current_ascii->set_color(0xffffffff);
    return chain_action::continue_chain;
}
}
