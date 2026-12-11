#include "NativeWindowFrameClockView.hpp"
#include <chrono>

namespace th20 {
using FrameTimePoint = std::chrono::steady_clock::time_point;

// The native clock owns two eight-element timestamp arrays at +0x50
// and +0x90. Access only those independently established subobjects.
struct FrameTimeSlots {
    FrameTimePoint start[8];
    FrameTimePoint sampled[8];
};

void NativeFrameDeviceClockView::reset_time_slot(std::int32_t index) {
    reinterpret_cast<FrameTimeSlots*>(reinterpret_cast<std::uint8_t*>(this) + 0x50)->sampled[index] =
        std::chrono::steady_clock::now();
    reinterpret_cast<FrameTimeSlots*>(reinterpret_cast<std::uint8_t*>(this) + 0x50)->start[index] =
        reinterpret_cast<FrameTimeSlots*>(reinterpret_cast<std::uint8_t*>(this) + 0x50)->sampled[index];
}

void NativeFrameDeviceClockView::sample_time_slot(std::int32_t index) {
    reinterpret_cast<FrameTimeSlots*>(reinterpret_cast<std::uint8_t*>(this) + 0x50)->sampled[index] =
        std::chrono::steady_clock::now();
}

double NativeFrameDeviceClockView::elapsed_time_slot(std::int32_t index) {
    return static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
        reinterpret_cast<FrameTimeSlots*>(reinterpret_cast<std::uint8_t*>(this) + 0x50)->sampled[index] -
        reinterpret_cast<FrameTimeSlots*>(reinterpret_cast<std::uint8_t*>(this) + 0x50)->start[index]).count()) / 1000000.0;
}
} // namespace th20
