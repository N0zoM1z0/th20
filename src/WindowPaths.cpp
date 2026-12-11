#include "WindowState.hpp"
#include "EclDiagnostic.hpp"
#include <Windows.h>
#include <filesystem>
#include <string>
#include <cstring>

namespace th20 {

std::int32_t WindowState::initialize_paths() {
    SystemParametersInfoW(SPI_GETSCREENSAVEACTIVE, 0, &window_state.saved_screen_saver, 0);
    SystemParametersInfoW(SPI_GETLOWPOWERACTIVE, 0, &window_state.saved_low_power, 0);
    SystemParametersInfoW(SPI_GETPOWEROFFACTIVE, 0, &window_state.saved_power_off, 0);
    SystemParametersInfoW(SPI_SETSCREENSAVEACTIVE, 0, nullptr, SPIF_SENDCHANGE);
    SystemParametersInfoW(SPI_SETLOWPOWERACTIVE, 0, nullptr, SPIF_SENDCHANGE);
    SystemParametersInfoW(SPI_SETPOWEROFFACTIVE, 0, nullptr, SPIF_SENDCHANGE);
    QueryPerformanceFrequency(reinterpret_cast<LARGE_INTEGER*>(&window_state.performance_frequency));
    QueryPerformanceCounter(reinterpret_cast<LARGE_INTEGER*>(&window_state.performance_origin));
    std::string expanded;
    std::filesystem::path path;
    wchar_t filename[4096];
    const char* expanded_name;
    GetEnvironmentVariableW(L"APPDATA", filename, 4096);
    WideCharToMultiByte(932, 0, filename, -1, user_data_directory, MAX_PATH, nullptr, nullptr);
    if (filename[0]) {
        path = window_state.user_data_directory;
        path /= "ShanghaiAlice";
        std::filesystem::create_directories(path);
        path /= "th20";
        std::filesystem::create_directories(path);
        expanded = path.string();
        expanded_name = expanded.c_str();
        strcpy_s(user_data_directory, MAX_PATH, expanded_name);
        path = window_state.user_data_directory;
        path /= "replay";
        std::filesystem::create_directories(path);
        path = window_state.user_data_directory;
        path /= "snapshot";
        std::filesystem::create_directories(path);
        ecl_diagnostic_hint("%s\n", expanded_name);
    }
    GetModuleFileNameW(nullptr, filename, 4096);
    WideCharToMultiByte(932, 0, filename, -1, module_directory, MAX_PATH, nullptr, nullptr);
    path = window_state.module_directory;
    path = path.parent_path();
    expanded = path.string();
    expanded_name = expanded.c_str();
    strcpy_s(module_directory, MAX_PATH, expanded_name);
    return 0;
}

} // namespace th20
