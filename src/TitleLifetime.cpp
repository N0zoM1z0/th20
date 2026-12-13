#include "TitleInf.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "EclDiagnostic.hpp"
#include "FunctionChainController.hpp"
#include "NativeFileClearPoolView.hpp"
#include "RenderMesh.hpp"
#include "InputInf.hpp"
#include "AnimationRendererStorage.hpp"
#include "LoadingInf.hpp"
#include "Graphics.hpp"
#include <windows.h>

namespace th20 {
TitleInf* current_title;
extern InputInf* process_input_inf;
extern std::uint32_t native_loading_flag_5b8858;
extern std::uint32_t native_renderer_async_mode_5c5888;
void release_scene_task_4217c0(void*);
void __fastcall cancel_animation_handle(const AnimationHandle&);
}

using namespace th20;

TitleInf::TitleInf()
    : animation_file(nullptr), animation_file_v(nullptr), mode(0), previous_mode(0), substate(0),
      music_loaded(false), track_count(0), comment_line_count(0), selected_track(0),
      previous_track(0), spoiler_warning(0), track_files{}, track_titles{}, track_comments{},
      scroll_offset(0), replay_name{}, replay_name_length(0), name_entered(0),
      field_5734(0), replay_slot(0), field_573c(0), replay_records{nullptr},
      music_restart_frames(0), confirmed_selection(0), selected_row(0), field_58e0(0),
      entry_spells{}, show_spells(0), trophy_display_frames(0), selected_trophy(0),
      background_mesh(nullptr), wave_position(0.0f), last_stone(-1), last_stone_page(-1) {
    ecl_diagnostic_hint("initialize TitleInf\n");
    current_title = this;
}

TitleInf::~TitleInf() {
    ecl_diagnostic_hint("shutdown TitleInf\n");
    music_loader.close_and_join();
    process_chain->remove(update_node);
    process_chain->remove(draw_node);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(11);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(12);
    for (auto& replay : replay_records) {
        release_scene_task_4217c0(replay);
    }
    cancel_animation_handle(handle_390);
    process_allocator->release_object(background_mesh);
    background_mesh = nullptr;
    process_input_inf->initialize_devices();
    current_title = nullptr;
}

std::int32_t TitleInf::object_size() { return sizeof(TitleInf); }

namespace th20 {
std::int32_t LoadingInf::elapsed_frames() { return frame_count; }

void LoadingInf::release_signal_file() {
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(1);
}

std::int32_t __stdcall title_load_thread(TitleInf*) {
    if (current_title->load() != 0) goto failed;
    while (!static_cast<AnimationRendererStorage*>(current_animation_pool)->files_ready()) {
        Sleep(1);
    }
    if (current_loading) {
        while (current_loading->elapsed_frames() < 180) {
            if ((native_renderer_async_mode_5c5888 >> 5) & 3u) break;
            Sleep(16);
        }
        current_loading->release_signal_file();
    }
    current_title->update_node->enable();
    native_loading_flag_5b8858 = 1;
    return 0;
failed:
    process_graphics.request_scene(3);
    return 0;
}

TitleInf* create_title() {
    auto* title = process_allocator->allocate_object<TitleInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\title.cpp:219 TitleInf");
    native_loading_flag_5b8858 = 0;
    title->music_loader.start(title_load_thread, title);
    return title;
}
} // namespace th20
