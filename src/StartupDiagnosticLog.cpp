#include "DiagnosticLog.hpp"
#include <Windows.h>

namespace th20 {

void DiagnosticLog::clear_text() {
    text.clear();
}

void DiagnosticLog::show_errors() {
    if (!text.empty()) {
        report_log_message(this, "---------------------------------------------------------- \r\n");
        if (error) {
            wchar_t message[8000];
            MultiByteToWideChar(932, 0, text.c_str(), -1, message, 8000);
            MessageBoxW(nullptr, message, L"log", MB_ICONERROR);
        }
    }
}

} // namespace th20
