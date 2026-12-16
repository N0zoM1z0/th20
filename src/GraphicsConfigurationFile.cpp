#include "SystemProtocol.hpp"
#include "Graphics.hpp"
#include "WindowState.hpp"
#include "DiagnosticAllocator.hpp"
#include "DiagnosticLog.hpp"
#include "EclDiagnostic.hpp"
#include "GameResourceIo.hpp"
#include <filesystem>

namespace th20 {

std::int32_t write_game_cp932_file(const char*, const void*, std::uint32_t);

std::int32_t Graphics::load_configuration(const char* filename) {
    process_graphics.configuration = Configuration();
    std::filesystem::path path(window_state.user_data_directory);
    path /= filename;
    const auto narrow = path.string();
    const char* name = narrow.c_str();
    std::int32_t file_size;
    auto* loaded = reinterpret_cast<Configuration*>(read_game_resource(name, &file_size, 1));
    if (!loaded) {
        report_log_message(&diagnostic_log, "\x83R\x83\x93\x83t\x83""B\x83O\x83""f\x81[\x83^\x82\xaa\x8c\xa9\x82\xc2\x82\xa9\x82\xe7\x82\xc8\x82\xa2\x82\xcc\x82\xc5\x8f\x89\x8a\xfa\x89\xbb\x82\xb5\x82\xdc\x82\xb5\x82\xbd\r\n");
    defaults:
        process_graphics.configuration = Configuration();
        goto options;
    }
    if (loaded->size != sizeof(Configuration)) {
        ecl_diagnostic_hint("Attention : \x83R\x83\x93\x83t\x83""B\x83O\x83t\x83@\x83""C\x83\x8b\x82\xcc\x83o\x81[\x83W\x83\x87\x83\x93\x82\xaa\x95\xcf\x82\xed\x82\xe8\x82\xdc\x82\xb5\x82\xbd\n");
        TH20_RELEASE_BYTES_AND_RESET(loaded);
        goto defaults;
    }
    {
        process_graphics.configuration = *loaded;
        TH20_RELEASE_BYTES_AND_RESET(loaded);
        if (process_graphics.configuration.alternate_pixel_format >= 2 ||
            process_graphics.configuration.music_mode >= 3 ||
            process_graphics.configuration.sound_effects_enabled >= 2 ||
            process_graphics.configuration.saved_display_mode >= display_mode::count ||
            process_graphics.configuration.frame_skip >= 3 ||
            process_graphics.configuration.reserved_option >= 3 ||
            process_graphics.configuration.version != 0x200002 ||
            file_size != sizeof(Configuration))
            goto defaults;
    }

options:
    disable_vsync = 0;
    if (fog_disabled()) report_log_message(&diagnostic_log, "\x83t\x83H\x83O\x82\xcc\x8eg\x97p\x82\xf0\x97}\x90\xa7\x82\xb5\x82\xdc\x82\xb7\r\n");
    if (texture_format_mode()) report_log_message(&diagnostic_log, "16Bit \x82\xcc\x83""e\x83N\x83X\x83`\x83\x83\x82\xcc\x8eg\x97p\x82\xf0\x8b\xad\x90\xa7\x82\xb5\x82\xdc\x82\xb7\r\n");
    if (windowed()) report_log_message(&diagnostic_log, "\x83""E\x83""B\x83\x93\x83h\x83""E\x83\x82\x81[\x83h\x82\xc5\x8bN\x93\xae\x82\xb5\x82\xdc\x82\xb7\r\n");
    if (reference_rasterizer_enabled()) report_log_message(&diagnostic_log, "\x83\x8a\x83t\x83@\x83\x8c\x83\x93\x83X\x83\x89\x83X\x83^\x83\x89\x83""C\x83U\x82\xf0\x8b\xad\x90\xa7\x82\xb5\x82\xdc\x82\xb7\r\n");
    if (direct_input_disabled()) report_log_message(&diagnostic_log, "\x83p\x83""b\x83h\x81""A\x83L\x81[\x83{\x81[\x83h\x82\xcc\x93\xfc\x97\xcd\x82\xc9 DirectInput \x82\xf0\x8eg\x97p\x82\xb5\x82\xdc\x82\xb9\x82\xf1\r\n");
    if (uses_preloaded_music()) report_log_message(&diagnostic_log, "\x82""a\x82""f\x82l\x82\xf0\x83\x81\x83\x82\x83\x8a\x82\xc9\x93\xc7\x82\xdd\x8d\x9e\x82\xdd\x82\xdc\x82\xb7\r\n");
    if (vsync_disabled()) {
        report_log_message(&diagnostic_log, "\x90\x82\x92\xbc\x93\xaf\x8a\xfa\x82\xf0\x8e\xe6\x82\xe8\x82\xdc\x82\xb9\x82\xf1\r\n");
        process_graphics.disable_vsync = 1;
    }
    if (text_detection_disabled()) report_log_message(&diagnostic_log, "\x95\xb6\x8e\x9a\x95`\x89\xe6\x82\xcc\x8a\xc2\x8b\xab\x82\xf0\x8e\xa9\x93\xae\x8c\x9f\x8fo\x82\xb5\x82\xdc\x82\xb9\x82\xf1\r\n");
    if (write_game_cp932_file(name, &process_graphics.configuration, sizeof(Configuration))) {
        report_log_error(&diagnostic_log, "\x83t\x83@\x83""C\x83\x8b\x82\xaa\x8f\x91\x82\xab\x8fo\x82\xb9\x82\xdc\x82\xb9\x82\xf1 %s\r\n", filename);
        report_log_error(&diagnostic_log, "\x83t\x83H\x83\x8b\x83_\x82\xaa\x8f\x91\x8d\x9e\x82\xdd\x8b\xd6\x8e~\x91\xae\x90\xab\x82\xc9\x82\xc8\x82\xc1\x82\xc4\x82\xa2\x82\xe9\x82\xa9\x81""A\x83""f\x83""B\x83X\x83N\x82\xaa\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xa2\x82\xc1\x82\xcf\x82\xa2\x82\xc9\x82\xc8\x82\xc1\x82\xc4\x82\xdc\x82\xb9\x82\xf1\x82\xa9\x81H\r\n");
        return -1;
    }
    return 0;
}

} // namespace th20
