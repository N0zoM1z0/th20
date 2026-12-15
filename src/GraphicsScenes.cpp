#include "NativeWindowFrameClockView.hpp"
#include "ReplayRecords.hpp"
// Scene transitions of the Graphics owner (original game/mother.cpp).
#include <mutex>

#include "EclDiagnostic.hpp"
#include "Animation.hpp"
#include "SprtCtrlInf.hpp"
#include "ArchiveOwner.hpp"
#include "DiagnosticAllocator.hpp"
#include "EndingMessage.hpp"
#include "GameController.hpp"
#include "GameControllerCreation.hpp"
#include "GameControllerRelease.hpp"
#include "GraphicsPasses.hpp"
#include "InputInf.hpp"
#include "Graphics.hpp"
#include "LoadingInf.hpp"
#include "NoticeInf.hpp"
#include "OptionTaskInf.hpp"
#include "HelpInf.hpp"
#include "KeyConfigTaskInf.hpp"
#include "LockRegistry.hpp"
#include "Session.hpp"
#include "SceneResources.hpp"
#include "SoundInf.hpp"
#include "TaskInfo.hpp"
#include "TitleInf.hpp"
#include "WindowState.hpp"
#include "Worker.hpp"

namespace th20 {

extern GameInf* current_game_controller;

// Scene task owners released when the game returns to the title or quits.
extern void* native_scene_task_5c6114;
extern std::int32_t native_stage_entry_mode_5c6128;

void release_scene_task(void* task);
TaskInf* create_title_scene();

extern InputInf* process_input_inf;

// Non-owning views of per-frame members still under review.

// Non-owning PlayerTable view for the remaining table-selection member.
struct NativeScenePlayerTable : PlayerTable {
    void select_card_table();
};

void Graphics::release_scenes() {
    session.set_flag0(0);
    session.set_flag1(0);
    if (process_graphics.flags.shutdown_request == 0) {
        process_graphics.flags.shutdown_request = 1;
    }
    release_scene_task(current_keyconfig);
    release_scene_task(current_option);
    destroy_game_controller(current_game_controller);
    release_scene_task(current_title);
    release_scene_task(current_loading);
    release_scene_task(current_ending);
    release_scene_task(current_replay_record);
    scene_resources::release_effects(0);
    scene_resources::release_weapon_stone(0);
    release_scene_task(current_help);
    release_scene_task(current_notice);
    release_scene_task(native_scene_task_5c6114);
}

// Applies a pending scene change under lock slot 5. Returns 4 after a
// failed title start or an explicit quit (scene 3), 5 for scene 17 and 1
// otherwise.
std::int32_t Graphics::update_scene() {
    if (field_b08 != field_b0c) {
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(5));
        field_b10 = field_b08;
        ecl_diagnostic_hint("scene %d -> %d\r\n", field_b08, field_b0c);
        clear_color = 0xFF000000;
        switch (field_b0c) {
        case 0: {
            field_b0c = 1;
            TaskInf* scene = create_title_scene();
            startup_scene = scene;
            if (scene == nullptr) {
                field_b0c = 3;
                goto release_and_quit;
            }
            break;
        }
        case 4:
            switch (field_b08) {
            case 1:
            case 2:
                create_title();
                break;
            case 7:
                destroy_game_controller(current_game_controller);
                create_title();
                break;
            case 15:
                release_scene_task(current_ending);
                create_title();
                break;
            }
            break;
        case 16:
            switch (field_b08) {
            case 7:
                destroy_game_controller(current_game_controller);
                field_b0c = 4;
                native_stage_entry_mode_5c6128 = 3;
                create_title();
                break;
            case 15:
                release_scene_task(current_ending);
            case 2:
                field_b0c = 4;
                native_stage_entry_mode_5c6128 = 3;
                create_title();
                break;
            }
            break;
        case 7:
            switch (field_b08) {
            case 4:
                release_scene_task(current_title);
            }
            new_game = 1;
            create_game_controller(0);
            break;
        case 13:
            switch (field_b08) {
            case 4:
                release_scene_task(current_title);
            }
            field_b0c = 7;
            new_game = 1;
            create_game_controller(1);
            break;
        case 12: {
            std::int32_t restart_mode = current_game_controller->restart();
            new_game = 0;
            switch (field_b08) {
            case 7:
                destroy_game_controller(current_game_controller);
            }
            field_b0c = 7;
            create_game_controller(restart_mode);
            break;
        }
        case 10:
            destroy_game_controller(current_game_controller);
            field_b0c = 7;
            new_game = 1;
            field_b1c = 0;
            static_cast<NativeScenePlayerTable&>(player_table()).select_card_table();
            create_game_controller(0);
            break;
        case 24:
            if (player_table().clamped_field_1f4() !=
                player_table().clamped_field_1f8()) {
                field_b0c = 7;
            }
            destroy_game_controller(current_game_controller);
            if (player_table().clamped_field_1f4() ==
                player_table().clamped_field_1f8()) {
                field_b0c = 7;
            }
            new_game = 1;
            field_b1c = 0;
            static_cast<NativeScenePlayerTable&>(player_table()).select_card_table();
            create_game_controller(0);
            break;
        case 22:
            destroy_game_controller(current_game_controller);
            field_b0c = 7;
            static_cast<NativeScenePlayerTable&>(player_table()).select_card_table();
            create_game_controller(0);
            break;
        case 11:
            destroy_game_controller(current_game_controller);
            new_game = 1;
            field_b1c = 0;
            field_b0c = 7;
            static_cast<NativeScenePlayerTable&>(player_table()).select_card_table();
            create_game_controller(1);
            break;
        case 19:
            destroy_game_controller(current_game_controller);
            new_game = 1;
            field_b1c = 1;
            field_b0c = 7;
            static_cast<NativeScenePlayerTable&>(player_table()).select_card_table();
            create_game_controller(0);
            break;
        case 14:
            destroy_game_controller(current_game_controller);
            new_game = 1;
            field_b0c = 7;
            create_game_controller(0);
            break;
        case 15:
            switch (field_b08) {
            case 7:
                destroy_game_controller(current_game_controller);
            }
            create_ending();
            break;
        case 3:
        release_and_quit:
            release_scenes();
            return 4;
        case 17:
            release_scenes();
            return 5;
        }
        field_b08 = field_b0c;
    }
    return 1;
}

bool Worker::joinable() const {
    return thread_.joinable();
}

// Graphics update node: requests scene 3 once a pending shutdown has no
// running worker, steps sound and input, and applies scene changes. Returns
// 4 to stop the frame loop.
std::int32_t __cdecl graphics_update(void* graphics) {
    if (static_cast<Graphics*>(graphics)->flags.shutdown_request == 1 &&
        !static_cast<Graphics*>(graphics)->worker_0.joinable()) {
        process_graphics.set_next_scene(3);
    }
    process_sound.poll();
    process_sound.update_streams();
    process_input_inf->poll_frame();
    if (current_animation_pool->update_44dfb0() != 0) {
        return 4;
    }
    if (window_state.reset_delay_value() != 0) {
        window_state.add_reset_delay(-1);
    }
    // The native evaluates the delay once more as part of this condition.
    if (window_state.reset_delay_value(), static_cast<Graphics*>(graphics)->field_db0 != 0) {
        if (static_cast<Graphics*>(graphics)->field_db0 == 2) {
            return 4;
        }
        return 1;
    }
    std::int32_t result = static_cast<Graphics*>(graphics)->update_scene();
    if (result != 1) {
        return result;
    }
    return 1;
}

// Process shutdown of the Graphics owner: drains the sound queue, stops both
// workers, releases the version data, scenes, vertex buffer, music, archive
// and the five surface sprites.
std::int32_t shutdown_graphics(Graphics*) {
    ecl_diagnostic_hint("shutdown MotherInf\n");
    while (process_sound.poll() != 0) {
    }
    process_graphics.worker_1.close_and_join();
    process_graphics.bail_out();
    if (process_graphics.dynamic_buffer != nullptr) {
        TH20_RELEASE_BYTES_AND_RESET(process_graphics.dynamic_buffer);
        process_graphics.dynamic_buffer = nullptr;
    }
    process_graphics.release_scenes();
    release_scene_task(native_frame_device_5c4a00);
    release_scene_task(process_input_inf);
    ecl_diagnostic_hint("VertexBuffer delete\n");
    current_animation_pool->release_vertex_buffer();
    ecl_diagnostic_hint("Sound Stop\n");
    process_sound.enqueue(4, 0, "dummy");
    archive_owner.close();
    process_allocator->release_object(process_graphics.surface_sprite_0);
    process_graphics.surface_sprite_0 = nullptr;
    process_allocator->release_object(process_graphics.surface_sprite_1);
    process_graphics.surface_sprite_1 = nullptr;
    process_allocator->release_object(process_graphics.surface_sprite_2);
    process_graphics.surface_sprite_2 = nullptr;
    process_allocator->release_object(process_graphics.surface_sprite_3);
    process_graphics.surface_sprite_3 = nullptr;
    process_allocator->release_object(process_graphics.surface_sprite_4);
    process_graphics.surface_sprite_4 = nullptr;
    return 0;
}

} // namespace th20
