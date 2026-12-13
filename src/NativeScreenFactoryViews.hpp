#pragma once
#include <cstddef>
#include <cstdint>
class ScreenInf;
namespace th20 {
using NativeScreenInf = ::ScreenInf;
struct NativeScreenMemoryView {
    void clear_40c080(std::size_t bytes) noexcept;
};
extern const char native_screen_diagnostic_56d768[];
}
