// Snapshot scene (0x00419760): flushes the capture renderer and writes a
// screenshot when the snapshot input is pressed. Input binding 4 is even,
// so the false mode test comes first, then the view pointer is checked;
// either failure yields zero.
#include "SystemProtocol.hpp"
#include "SprtCtrlInf.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include "InputState.hpp"
#include "GameFileIo.hpp"
#include <filesystem>
#include <string>
#include <cstdio>
#include <cstdint>
namespace th20 {
bool game_file_exists(const char* filename);
extern InputButtonState* process_input_views[4];
extern const char snapshot_directory_name[9];
extern const char snapshot_filename_format[14];

void WindowState::prepare_present() {
    current_animation_pool->prepare_frame();
    // Binding 4 is used as a byte offset of 8, which selects
    // process_input_views[2].
    std::uint32_t snapshot_trigger;
    if (!(((4 & 1) == 1) || !process_input_views[2]))
        snapshot_trigger=process_input_views[2]->pressed_bits(input_button::snapshot);
    else
        snapshot_trigger=0;
    if (snapshot_trigger && ((window_state.flags.word >>window_flag::snapshot_disabled_bit)&1u)==0) {
        std::filesystem::path target(window_state.user_data_directory);
        target/=snapshot_directory_name;
        std::filesystem::create_directories(target);
        char filename[256];
        std::int32_t index=0;
        for (;index<10000;++index) {
            sprintf_s(filename,sizeof filename,
                    snapshot_filename_format,index);
            target=window_state.user_data_directory;
            target/=snapshot_directory_name;
            target/=filename;
            const std::string expanded=target.string();
            const char* expanded_name=expanded.c_str();
            if (!game_file_exists(expanded_name)) break;
        }
        if (index<10000) {
            const std::string expanded=target.string();
            const char* expanded_name=expanded.c_str();
            process_graphics.write_snapshot(expanded_name);
        }
    }
}
}
