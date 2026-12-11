#include "Graphics.hpp"
#include "WindowState.hpp"
#include "DiagnosticLog.hpp"
#include <filesystem>

namespace th20 {

std::int32_t write_game_cp932_file_410e70(const char*, const void*, std::uint32_t);

std::int32_t Graphics::save_configuration() {
    std::filesystem::path path(window_state.user_data_directory);
    path /= "th20.cfg";
    const auto filename = path.string();
    const char* name = filename.c_str();
    if (write_game_cp932_file_410e70(name, &process_graphics.configuration, sizeof(Configuration))) {
        report_log_error(&diagnostic_log, "\x83t\x83@\x83""C\x83\x8b\x82\xaa\x8f\x91\x82\xab\x8f\x6f\x82\xb9\x82\xdc\x82\xb9\x82\xf1 %s\r\n", "th20.cfg");
        return -1;
    }
    return 0;
}

} // namespace th20
