#include <Windows.h>
#include <cstring>
#include "DiagnosticLog.hpp"

namespace th20 {

HANDLE process_instance_mutex = nullptr;

std::int32_t initialize_instance_mutex(HINSTANCE) {
    process_instance_mutex = CreateMutexW(nullptr, TRUE, L"th20 App");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        report_log_error(&diagnostic_log, "\x93\xF1\x82\xC2\x82\xCD\x8B\x4E\x93\xAE\x82\xC5\x82\xAB\x82\xDC\x82\xB9\x82\xF1\r\n");
        return -1;
    } else {
        STARTUPINFOW startup_info;
        startup_info.cb = sizeof(startup_info);
        std::memset(reinterpret_cast<char*>(&startup_info) + sizeof(startup_info.cb), 0,
                    sizeof(startup_info) - sizeof(startup_info.cb));
        wchar_t module_name[MAX_PATH + 1];
        wchar_t console_title[MAX_PATH + 1];
        GetModuleFileNameW(nullptr, module_name, MAX_PATH);
        GetConsoleTitleW(console_title, MAX_PATH);
        GetStartupInfoW(&startup_info);
    }
    if (!process_instance_mutex)
        return -1;
    return 0;
}

} // namespace th20
