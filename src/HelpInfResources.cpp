#include "HelpInf.hpp"
#include "AnimationFile.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "NativeEventDescendantPoolView.hpp"
#include "Graphics.hpp"
#include "GameResourceIo.hpp"
#include "FunctionChainController.hpp"
namespace th20 {
std::int32_t help_update_callback(void* task) {
    return static_cast<HelpInf*>(task)->update();
}
std::int32_t HelpInf::draw() {
    return 1;
}
std::int32_t help_draw_callback(void* task) {
    return static_cast<HelpInf*>(task)->draw();
}
void load_help_image(void*) {
    current_help->image_bytes = read_game_resource(current_help->image_name, &current_help->image_size, 0);
    current_help->phase = 3;
    process_graphics.worker_0.close_and_detach();
}
void load_help_resources(void*) {
    if (!(current_help->file = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->find_or_load_file_44eb30(14, "help.anm")))
        return;
    {
        process_graphics.worker_0.close_and_detach();
        current_help->update_node->enable();
        current_help->draw_node->enable();
    }
}
std::int32_t HelpInf::initialize() {
    update_node = register_update_disabled(16,help_update_callback,this);
    draw_node = register_draw_disabled(92,help_draw_callback,this);
    process_graphics.start_background_task(load_help_resources,nullptr);
    timer = 0;
    state = 0;
    return 0;
}
void HelpInf::select_entry(std::int32_t index) {
    static_cast<NativeEventDescendantPoolView*>(current_animation_pool)->update_descendants_44efc0(animations[index].value,2);
}
void HelpInf::interrupt_entry(std::int32_t index) {
    current_animation_pool->interrupt_handle(animations[index].value,1);
}
void HelpInf::deselect_entry(std::int32_t index) {
    static_cast<NativeEventDescendantPoolView*>(current_animation_pool)->update_descendants_44efc0(animations[index].value,3);
}
void HelpInf::page_transition(std::int32_t index,std::int16_t event) {
    animations[index].update_descendants_event_44f0d0(event);
}
void HelpInf::spawn_entry(std::int32_t index,const Vector3& position) {
    auto* anm = file;
    animations[index] = anm->spawn_flag4("help",index,position,nullptr);
}
void HelpInf::set_image_x(float value) { image_x = value; }
std::int32_t HelpInf::finished() { return finished_flag; }
}
