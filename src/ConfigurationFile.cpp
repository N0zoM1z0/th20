#include "Configuration.hpp"
#include "WindowState.hpp"
#include <filesystem>

namespace th20 {

std::int32_t write_game_cp932_file(const char*, const void*, std::uint32_t);

std::int32_t Configuration::save() {
    std::filesystem::path path(window_state.user_data_directory);
    path /= "th20.cfg";
    const auto filename = path.string();
    const char* name = filename.c_str();
    return write_game_cp932_file(name, this, sizeof(Configuration));
}

} // namespace th20
