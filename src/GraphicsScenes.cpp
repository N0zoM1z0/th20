#include "SystemProtocol.hpp"
#include "FPSInf.hpp"
#include "ReplayRecords.hpp"
// Scene transitions of the Graphics owner (mother.cpp).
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
extern void* current_stage_clear;
extern std::int32_t title_return_menu;

void release_scene_task(void* task);
TaskInf* create_title_scene();

extern InputInf* process_input_inf;


void Graphics::release_scenes() {
    session.set_stage_restart(0);
    session.set_unused_restart_flag(0);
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
    release_scene_task(current_stage_clear);
}

// Applies a pending scene change under lock slot 5. Returns 4 after a
// failed title start or an explicit quit (scene 3), 5 for scene 17 and 1
// otherwise.
std::int32_t Graphics::update_scene() {
    if (current_scene != next_scene) {
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(5));
        previous_scene = current_scene;
        ecl_diagnostic_hint("scene %d -> %d\r\n", current_scene, next_scene);
        clear_color = 0xFF000000;
        switch (next_scene) {
        case scene::boot: {
            next_scene = scene::loading;
            TaskInf* scene = create_title_scene();
            startup_scene = scene;
            if (scene == nullptr) {
                next_scene = scene::quit;
                goto release_and_quit;
            }
            break;
        }
        case scene::title:
            switch (current_scene) {
            case scene::loading:
            case scene::redirected_request:
                create_title();
                break;
            case scene::game:
                destroy_game_controller(current_game_controller);
                create_title();
                break;
            case scene::ending:
                release_scene_task(current_ending);
                create_title();
                break;
            }
            break;
        case scene::title_score_entry:
            switch (current_scene) {
            case scene::game:
                destroy_game_controller(current_game_controller);
                next_scene = scene::title;
                title_return_menu = 3;
                create_title();
                break;
            case scene::ending:
                release_scene_task(current_ending);
            case scene::redirected_request:
                next_scene = scene::title;
                title_return_menu = 3;
                create_title();
                break;
            }
            break;
        case scene::game:
            switch (current_scene) {
            case scene::title:
                release_scene_task(current_title);
            }
            new_game = 1;
            create_game_controller(replay_mode::recording);
            break;
        case scene::replay:
            switch (current_scene) {
            case scene::title:
                release_scene_task(current_title);
            }
            next_scene = scene::game;
            new_game = 1;
            create_game_controller(replay_mode::playback);
            break;
        case scene::next_stage: {
            std::int32_t replay_mode = current_game_controller->replay_mode_value();
            new_game = 0;
            switch (current_scene) {
            case scene::game:
                destroy_game_controller(current_game_controller);
            }
            next_scene = scene::game;
            create_game_controller(replay_mode);
            break;
        }
        case scene::retry_stage:
            destroy_game_controller(current_game_controller);
            next_scene = scene::game;
            new_game = 1;
            unread_new_game_mode = 0;
            player_table().restore_stage();
            create_game_controller(replay_mode::recording);
            break;
        case scene::retry_from_start:
            if (player_table().clamped_stage() !=
                player_table().clamped_start_stage()) {
                next_scene = scene::game;
            }
            destroy_game_controller(current_game_controller);
            if (player_table().clamped_stage() ==
                player_table().clamped_start_stage()) {
                next_scene = scene::game;
            }
            new_game = 1;
            unread_new_game_mode = 0;
            player_table().restore_stage();
            create_game_controller(replay_mode::recording);
            break;
        case scene::reload_stage:
            destroy_game_controller(current_game_controller);
            next_scene = scene::game;
            player_table().restore_stage();
            create_game_controller(replay_mode::recording);
            break;
        case scene::restart_replay:
            destroy_game_controller(current_game_controller);
            new_game = 1;
            unread_new_game_mode = 0;
            next_scene = scene::game;
            player_table().restore_stage();
            create_game_controller(replay_mode::playback);
            break;
        case scene::retry_stage_alternate:
            destroy_game_controller(current_game_controller);
            new_game = 1;
            unread_new_game_mode = 1;
            next_scene = scene::game;
            player_table().restore_stage();
            create_game_controller(replay_mode::recording);
            break;
        case scene::continue_game:
            destroy_game_controller(current_game_controller);
            new_game = 1;
            next_scene = scene::game;
            create_game_controller(replay_mode::recording);
            break;
        case scene::ending:
            switch (current_scene) {
            case scene::game:
                destroy_game_controller(current_game_controller);
            }
            create_ending();
            break;
        case scene::quit:
        release_and_quit:
            release_scenes();
            return 4;
        case scene::restart_application:
            release_scenes();
            return 5;
        }
        current_scene = next_scene;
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
        !static_cast<Graphics*>(graphics)->sub_thread.joinable()) {
        process_graphics.set_next_scene(scene::quit);
    }
    process_sound.poll();
    process_sound.update_streams();
    process_input_inf->poll_frame();
    if (current_animation_pool->service_file_loads() != 0) {
        return chain_action::exit_game;
    }
    if (window_state.reset_delay_value() != 0) {
        window_state.add_reset_delay(-1);
    }
    // The game reads the delay once more as part of this condition.
    if (window_state.reset_delay_value(), static_cast<Graphics*>(graphics)->scene_update_block != 0) {
        if (static_cast<Graphics*>(graphics)->scene_update_block == 2) {
            return chain_action::exit_game;
        }
        return chain_action::continue_chain;
    }
    std::int32_t result = static_cast<Graphics*>(graphics)->update_scene();
    if (result != 1) {
        return result;
    }
    return chain_action::continue_chain;
}

// Process shutdown of the Graphics owner: drains the sound queue, stops both
// workers, releases the version data, scenes, vertex buffer, music, archive
// and the five surface sprites.
std::int32_t shutdown_graphics(Graphics*) {
    ecl_diagnostic_hint("shutdown MotherInf\n");
    while (process_sound.poll() != 0) {
    }
    process_graphics.snapshot_thread.close_and_join();
    process_graphics.bail_out();
    if (process_graphics.dynamic_buffer != nullptr) {
        TH20_RELEASE_BYTES_AND_RESET(process_graphics.dynamic_buffer);
        process_graphics.dynamic_buffer = nullptr;
    }
    process_graphics.release_scenes();
    release_scene_task(current_fps);
    release_scene_task(process_input_inf);
    ecl_diagnostic_hint("VertexBuffer delete\n");
    current_animation_pool->release_vertex_buffer();
    ecl_diagnostic_hint("Sound Stop\n");
    process_sound.enqueue(4, 0, "dummy");
    archive_owner.close();
    process_allocator->release_object(process_graphics.scene_surface_sprite);
    process_graphics.scene_surface_sprite = nullptr;
    process_allocator->release_object(process_graphics.overlay_surface_sprite);
    process_graphics.overlay_surface_sprite = nullptr;
    process_allocator->release_object(process_graphics.front_surface_sprite);
    process_graphics.front_surface_sprite = nullptr;
    process_allocator->release_object(process_graphics.game_frame_sprite);
    process_graphics.game_frame_sprite = nullptr;
    process_allocator->release_object(process_graphics.menu_frame_sprite);
    process_graphics.menu_frame_sprite = nullptr;
    return 0;
}

} // namespace th20
