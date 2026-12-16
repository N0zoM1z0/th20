#pragma once
#include <cstddef>
#include <cstdint>
#include <memory_resource>
#include <string>

namespace th20 {
// Diagnostic log: accumulated text and an error flag byte.
struct DiagnosticLog {
    std::pmr::string text;
    std::int8_t error;
    DiagnosticLog() noexcept;
    void clear_text();
    void show_errors();
};
extern DiagnosticLog diagnostic_log;
// Append a formatted message and set the error flag. Returns format.
const char* report_log_error(DiagnosticLog* log, const char* format, ...);
// Append a formatted message without setting the error flag. Returns format.
const char* report_log_message(DiagnosticLog* log, const char* format, ...);
#if defined(_M_IX86)
static_assert(sizeof(std::pmr::string) == 28);
static_assert(offsetof(DiagnosticLog, error) == 0x1c);
static_assert(sizeof(DiagnosticLog) == 32);
#endif
} // namespace th20
