// TitleInf mode, handle-slot and callback members (original game/title.cpp).
#include "TitleInf.hpp"
#include "AnimationFile.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "FunctionChain.hpp"
#include "InputInf.hpp"
#include "NativeAnimationChildHandleLookup.hpp"
#include "NativeEventDescendantPoolView.hpp"
#include "NativeFileClearPoolView.hpp"

namespace th20 {

extern InputInf* process_input_inf;
extern std::uint32_t native_input_latch_5b8858;

void TitleInf::enable() {
    process_input_inf->initialize_devices();
    update_node->enable();
    draw_node->enable();
    native_input_latch_5b8858 = 1;
}

void TitleInf::set_mode(std::int32_t next) {
    previous_mode = mode;
    mode = next;
    substate = 0;
    mode_timer = 0;
}

void TitleInf::set_substate(std::int32_t next) {
    substate = next;
    mode_timer = 0;
}

void TitleInf::spawn_handle(std::int32_t slot) {
    handles[slot] = animation_file->spawn("title", slot, -1, nullptr);
}

void TitleInf::interrupt_and_clear_handle(std::int32_t slot) {
    // The native NOP after this call marks a scope boundary in the original.
    {
        current_animation_pool->interrupt_handle(handles[slot].value, 1);
    }
    handles[slot] = 0;
}

void TitleInf::interrupt_handle(std::int32_t slot, std::int32_t event) {
    current_animation_pool->interrupt_handle(handles[slot].value, event);
}

void TitleInf::retire_handle(std::int32_t slot) {
    current_animation_pool->retire_handle(handles[slot].value);
}

void TitleInf::send_event_2(std::int32_t slot) {
    static_cast<NativeEventDescendantPoolView*>(current_animation_pool)
        ->update_descendants_44efc0(handles[slot].value, 2);
}

void TitleInf::send_event_3(std::int32_t slot) {
    static_cast<NativeEventDescendantPoolView*>(current_animation_pool)
        ->update_descendants_44efc0(handles[slot].value, 3);
}

void TitleInf::send_event(std::int32_t slot, std::int32_t event) {
    static_cast<NativeEventDescendantPoolView*>(current_animation_pool)
        ->update_descendants_44efc0(handles[slot].value, event);
}

std::int32_t TitleInf::handle_alive(std::int32_t slot) {
    return current_animation_pool->resolve_handle(handles[slot].value) != nullptr;
}

AnimationHandle TitleInf::find_child(std::int32_t slot, std::int32_t identifier) {
    return static_cast<NativeAnimationHandleForwardView&>(handles[slot])
        .find_child_handle_44c7b0(identifier, 0);
}

void TitleInf::release_title_file() {
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(1);
}

std::int32_t __cdecl title_update_callback(void* title) {
    return static_cast<TitleInf*>(title)->update_frame();
}

std::int32_t __cdecl title_draw_callback(void* title) {
    return static_cast<TitleInf*>(title)->draw_frame();
}

} // namespace th20
