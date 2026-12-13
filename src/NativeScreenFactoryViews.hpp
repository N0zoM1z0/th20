#pragma once
#include <cstddef>
#include <cstdint>
class ScreenInf;
namespace th20 {
using NativeScreenInf = ::ScreenInf;
struct NativeScreenFactoryAllocatorView {
    NativeScreenInf* allocate_screen_422d40(const char* source_label);
};
struct NativeScreenMemoryView {
    void clear_40c080(std::size_t bytes) noexcept;
};
struct NativeScreenInfConstructorView {
    NativeScreenInf* construct_4233b0();
};
extern const char native_screen_diagnostic_56d768[];
}
