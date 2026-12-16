#pragma once
#include <cstdarg>

namespace th20 {
// Formats into a 0x500-byte buffer with vsprintf_s.
void __cdecl format_text(char* output, const char* pattern, std::va_list arguments);
}
