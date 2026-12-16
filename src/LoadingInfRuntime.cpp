#include "SystemProtocol.hpp"
#include "LoadingInf.hpp"
#include "SprtCtrlInf.hpp"
#include "FPSInf.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include "FunctionChainController.hpp"
#include "Session.hpp"
#include "SceneResources.hpp"
#include "TextLine.hpp"
#include "DiagnosticLog.hpp"
#include "EclDiagnostic.hpp"
#include "SoundInf.hpp"
#include "SecureCrt.hpp"

namespace th20 {

AsciiInf* create_ascii();
void create_progress_save_manager();
bool game_file_exists(const char* path);


std::int32_t LoadingInf::update() {
    if ((flags >> task_flag::first_update_pending_bit) & 1u) {
        process_graphics.create_surface_targets();
        window_state.present_sleep_profile = 1;
        current_ascii->enable();
        process_graphics.flags.redirect_scene_requests = 0;
        process_graphics.set_next_scene(scene::title);
        flags &= ~task_flag::first_update_pending;
    }
    return chain_action::continue_chain;
}

std::int32_t LoadingInf::draw() {
    if (signal_stage == loading_asset_stage::loaded) {
        signal = signal_file->spawn("sig", 0, -1, nullptr);
        ++signal_stage;
    }
    if (text_stage == loading_asset_stage::loaded) {
        current_ascii->create_transition_animation(480.0f, 392.0f);
        ++text_stage;
    }
    ++frame_count;
    return chain_action::continue_chain;
}

std::int32_t loading_update(void* loading) {
    return static_cast<LoadingInf*>(loading)->update();
}

std::int32_t loading_draw(void* loading) {
    return static_cast<LoadingInf*>(loading)->draw();
}

std::int32_t LoadingInf::initialize() {
    update_node = register_update_disabled(update_priority::loading, loading_update, this);
    draw_node = register_draw_disabled(draw_priority::loading, loading_draw, this);
    { create_progress_save_manager(); }
    {
        auto& owned_worker = worker;
        owned_worker.start(loading_thread, static_cast<LoadingInf*>(this));
    }
    session.context(0).set_player_record(&player_table().player(0));
    return 0;
}

std::int32_t loading_thread(LoadingInf* loading) {
    Sleep(2000);
    ecl_diagnostic_hint("LoadThread 1\n");
    loading = current_loading;
    if (!(loading->signal_file = current_animation_pool->find_or_load_file(1, "sig.anm")))
        goto failed;
    loading->draw_node->enable();
    loading->signal_stage = loading_asset_stage::loaded;
    ecl_diagnostic_hint("LoadThread 2\n");
    process_graphics.text_anm = current_animation_pool->find_or_load_file(0, "text.anm");
    if (!process_graphics.text_anm)
        goto failed;
    ecl_diagnostic_hint("LoadThread 3\n");
    if (!create_ascii()) {
        report_log_message(&diagnostic_log, "error : \x95""\xb6""\x8e""\x9a""\x82""\xcc""\x8f""\x89""\x8a""\xfa""\x89""\xbb""\x82""\xc9""\x8e""\xb8""\x94""s\x82""\xb5""\x82""\xdc""\x82""\xb5""\x82""\xbd""\r\n");
        goto failed;
    }
    loading->text_stage = loading_asset_stage::loaded;
    ecl_diagnostic_hint("LoadThread 3\n");
    if (process_sound.load_track_formats("../../bgm/thbgm.fmt") != 0)
        report_log_message(&diagnostic_log, "error : BGM \x82""\xcc""\x8f""\x89""\x8a""\xfa""\x89""\xbb""\x82""\xc9""\x8e""\xb8""\x94""s\x82""\xb5""\x82""\xdc""\x82""\xb5""\x82""\xbd""\r\n");
    ecl_diagnostic_hint("LoadThread 5\n");
    process_sound.initialize(window_state.window_handle());
    process_sound.update_levels();
    ecl_diagnostic_hint("LoadThread 6\n");
    if (game_file_exists("thbgm.dat")) {
        if (!process_graphics.uses_preloaded_music()) {
            process_sound.start_file_stream("thbgm.dat");
        } else {
            strcpy_s(process_sound.music_file, 32, "thbgm.dat");
        }
    }
    ecl_diagnostic_hint("LoadThread 7\n");
    initialize_shared_scene_resources();
    while (!current_animation_pool->files_ready())
        Sleep(1);
    ecl_diagnostic_hint("loading finish\n");
    loading->update_node->enable();
    current_fps->sample_time_slot(0);
    return 0;
failed:
    process_graphics.set_next_scene(scene::quit);
    loading->update_node->enable();
    return 0;
}

} // namespace th20
