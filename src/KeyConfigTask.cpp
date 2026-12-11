#include "KeyConfigTaskInf.hpp"
#include "FunctionChainController.hpp"
#include "TextLine.hpp"
namespace th20 {
void release_scene_task_4217c0(void*);
std::int32_t keyconfig_update_callback(void* task) {
    return static_cast<KeyConfigTaskInf*>(task)->update();
}
std::int32_t keyconfig_draw_callback(void* task) {
    return static_cast<KeyConfigTaskInf*>(task)->draw();
}
std::int32_t KeyConfigTaskInf::initialize(const Vector3* origin) {
    update_node = register_update(10,keyconfig_update_callback,this);
    draw_node = register_draw(94,keyconfig_draw_callback,this);
    enable();
    cursor = 0;
    cursor.set_wrapping(1);
    timer = 0;
    position = *origin;
    refresh_devices = 1;
    selected_view = 0;
    change_mode(0);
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
    case 0: change_mode(1); break;
    case 1: update_devices(); break;
    case 2: update_bindings(); break;
    case 3:
        if (timer.at_least(10)) {
            release_scene_task_4217c0(this);
            return 1;
        }
        break;
    }
    timer++;
    if (shake_timer.greater_than(0))
        shake_timer--;
    return 1;
}
std::int32_t KeyConfigTaskInf::draw() {
    switch(mode) {
    default: goto done;
    case 1: draw_devices(); break;
    case 2: draw_bindings(); break;
    }
done:
    current_ascii->set_font(0);
    current_ascii->set_color(0xffffffff);
    return 1;
}
}
