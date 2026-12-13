#include "DiagnosticLog.hpp"

namespace th20 {
DiagnosticLog::DiagnosticLog() noexcept {
    text.clear();
    error = 0;
}

DiagnosticLog diagnostic_log{};
}
