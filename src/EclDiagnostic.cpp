#include "EclDiagnostic.hpp"

namespace th20 {

void ecl_diagnostic_hint(const char*, ...) {}

// Diagnostic strings; the x86 build encodes them in CP932.
const char ecl_missing_subroutine_format[] = " error : 未定義の関数名 %s\n";
const char ecl_invalid_magic_format[] = "error : Spt FileHeader ID error\n";
const char ecl_invalid_version_format[] = "error : Spt FileHeader Version error\n";

} // namespace th20
