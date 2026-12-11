#include "LoadingInf.hpp"
#include "AnimationRendererStorage.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "NativeWindowFrameClockView.hpp"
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
bool game_file_exists_4107a0(const char* path);

// Native startup/title flag; its additional scene consumers still need
// semantic classification.
std::uint32_t native_loading_flag_5b8858 = 0;
AnimationFile* shared_text_animation_file = nullptr;

std::int32_t LoadingInf::update() {
    if ((flags >> 1) & 1u) {
        process_graphics.create_surface_targets_4dbd70();
        native_loading_flag_5b8858 = 1;
        current_ascii->enable();
        process_graphics.flags.bit9 = 0;
        process_graphics.set_next_scene_4be250(4);
        flags &= ~2u;
    }
    return 1;
}

std::int32_t LoadingInf::draw() {
    if (signal_stage == 1) {
        signal = signal_file->spawn("sig", 0, -1, nullptr);
        ++signal_stage;
    }
    if (text_stage == 1) {
        current_ascii->create_transition_animation(480.0f, 392.0f);
        ++text_stage;
    }
    ++frame_count;
    return 1;
}

std::int32_t loading_update(void* loading) {
    return static_cast<LoadingInf*>(loading)->update();
}

std::int32_t loading_draw(void* loading) {
    return static_cast<LoadingInf*>(loading)->draw();
}

std::int32_t LoadingInf::initialize() {
    update_node = register_update_disabled(7, loading_update, this);
    draw_node = register_draw_disabled(88, loading_draw, this);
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
    if (!(loading->signal_file = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->find_or_load_file_44eb30(1, "sig.anm")))
        goto failed;
    loading->draw_node->enable();
    loading->signal_stage = 1;
    ecl_diagnostic_hint("LoadThread 2\n");
    shared_text_animation_file = static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->find_or_load_file_44eb30(0, "text.anm");
    if (!shared_text_animation_file)
        goto failed;
    ecl_diagnostic_hint("LoadThread 3\n");
    if (!create_ascii()) {
        report_log_message(&diagnostic_log, "error : \x95""\xb6""\x8e""\x9a""\x82""\xcc""\x8f""\x89""\x8a""\xfa""\x89""\xbb""\x82""\xc9""\x8e""\xb8""\x94""s\x82""\xb5""\x82""\xdc""\x82""\xb5""\x82""\xbd""\r\n");
        goto failed;
    }
    loading->text_stage = 1;
    ecl_diagnostic_hint("LoadThread 3\n");
    if (process_sound.load_track_formats("../../bgm/thbgm.fmt") != 0)
        report_log_message(&diagnostic_log, "error : BGM \x82""\xcc""\x8f""\x89""\x8a""\xfa""\x89""\xbb""\x82""\xc9""\x8e""\xb8""\x94""s\x82""\xb5""\x82""\xdc""\x82""\xb5""\x82""\xbd""\r\n");
    ecl_diagnostic_hint("LoadThread 5\n");
    process_sound.initialize(window_state.window_handle());
    process_sound.update_levels();
    ecl_diagnostic_hint("LoadThread 6\n");
    if (game_file_exists_4107a0("thbgm.dat")) {
        if (!process_graphics.uses_preloaded_music()) {
            process_sound.start_file_stream("thbgm.dat");
        } else {
            strcpy_s(process_sound.music_file, 32, "thbgm.dat");
        }
    }
    ecl_diagnostic_hint("LoadThread 7\n");
    initialize_shared_scene_resources();
    while (!static_cast<AnimationRendererStorage*>(current_animation_pool)->files_ready())
        Sleep(1);
    ecl_diagnostic_hint("loading finish\n");
    loading->update_node->enable();
    native_frame_device_5c4a00->sample_time_slot(0);
    return 0;
failed:
    process_graphics.set_next_scene_4be250(3);
    loading->update_node->enable();
    return 0;
}

} // namespace th20
