// TitleInf mode, handle-slot and callback members (original game/title.cpp).
#include "TitleInf.hpp"
#include "AnimationFile.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "BulletCollisionHandle.hpp"
#include "DiagnosticLog.hpp"
#include "FunctionChainController.hpp"
#include "GraphicsApi.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "ProgressSaveManager.hpp"
#include <cstring>
#include "FunctionChain.hpp"
#include "InputInf.hpp"
#include "NativeAnimationChildHandleLookup.hpp"
#include "NativeEventDescendantPoolView.hpp"
#include "NativeFileClearPoolView.hpp"

namespace th20 {

extern InputInf* process_input_inf;
extern std::uint32_t native_input_latch_5b8858;
extern std::uint8_t keyboard_input_enabled;
void __fastcall cancel_animation_handle_mode2(const AnimationHandle& handle);
void __fastcall cancel_animation_handle_mode3(const AnimationHandle& handle);
extern const char native_front_resource_error_56f610[];
// Five-entry spell groups, each terminated by a negative index.
extern const std::int32_t title_spell_groups[][13][5];

std::int32_t TitleInf::load() {
    update_node = register_update_disabled(11, title_update_callback, this);
    draw_node = register_draw_disabled(89, title_draw_callback, this);
    AnimationFile* const file = static_cast<NativeRendererAnmFindOrLoadView*>(
        current_animation_pool)->load_file(11, "title.anm");
    animation_file = file;
    if (!file) {
        report_log_message(&diagnostic_log, native_front_resource_error_56f610);
        return -1;
    }
    AnimationFile* const file_v = static_cast<NativeRendererAnmFindOrLoadView*>(
        current_animation_pool)->load_file(12, "title_v.anm");
    animation_file_v = file_v;
    if (!file_v) {
        report_log_message(&diagnostic_log, native_front_resource_error_56f610);
        return -1;
    }
    cursor_24.set_wrapping(1);
    return 0;
}

std::int32_t TitleInf::select_entry(std::int32_t selected) {
    for (std::int32_t entry = 0; entry < 5; entry++) {
        if (entry == selected) {
            if (bullet_animation_handle_valid(entry_handles[entry]))
                cancel_animation_handle_mode2(entry_handles[entry]);
            if (entry_spells[entry] >= 0)
                send_event_2(progress_spell_defaults[entry_spells[entry]] + 0x7F);
        } else {
            if (bullet_animation_handle_valid(entry_handles[entry]))
                cancel_animation_handle_mode3(entry_handles[entry]);
            if (entry_spells[entry] >= 0)
                send_event_3(progress_spell_defaults[entry_spells[entry]] + 0x7F);
        }
    }
    return 0;
}

std::int32_t TitleInf::spell_group_attempted(std::int32_t group, std::int32_t row) {
    for (std::int32_t index = 0; index < 5; index++) {
        if (title_spell_groups[group][row][index] < 0) break;
        if (progress_save_manager_5c6108->fallback_profile()
                ->spells[title_spell_groups[group][row][index]].attempts[0] != 0)
            return 1;
    }
    return 0;
}

std::int32_t __cdecl title_sample_keyboard(std::uint8_t* state) {
    std::memset(state, 0, 0x100);
    if (keyboard_input_enabled) {
        const HRESULT result =
            process_input_inf->keyboard_device()->GetDeviceState(0x100, state);
        if (result == DIERR_INPUTLOST)
            process_input_inf->keyboard_device()->Acquire();
        else if (result != DI_OK)
            process_input_inf->keyboard_device()->Acquire();
        return 1;
    }
    return 0;
}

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
