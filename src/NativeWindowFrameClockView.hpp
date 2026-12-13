#pragma once
#include <cstdint>
#include <cstddef>
namespace th20 {
// The native time pair is exactly two 32-bit words. The 113B parent
// copies these fields directly; leaf builders use a distinct 8-byte
// view for the separately emitted copy-constructor/assignment calls.
struct NativeFrameTimePair {std::uint32_t low, high;};
static_assert(sizeof(NativeFrameTimePair)==8);
} // namespace th20

#include "TaskInfo.hpp"
#include <chrono>
#include <ctime>

// Original FPSInf task, including the native frame-time storage.
class FPSInf : public th20::TaskInfo {
public:
    std::uint32_t field_10;
    double last_timestamp;
    std::uint32_t slow_frame_count, sample_count;
    double time_28, time_30;
    float estimated_fps_value;
    double time_40, time_48;
    std::chrono::steady_clock::time_point start_times[8], sampled_times[8];
    std::chrono::steady_clock::time_point frame_timestamp;
    std::uint64_t frame_time;
    std::tm frame_breakdown;
    FPSInf() noexcept;
    ~FPSInf() override;
    void enable() override;
    std::int32_t initialize();
    std::int32_t draw();
    std::int32_t frame_seconds_4abd50();
    void reset_time_slot(std::int32_t index);
    void sample_time_slot(std::int32_t index);
    double elapsed_time_slot(std::int32_t index);
    double set_time_30(double value);
    double set_time_28(double value);
    th20::NativeFrameTimePair* frame_pipeline_4ac0e0();
    float replay_slowdown();
    float estimated_fps() const;
};
#if defined(_M_IX86)
static_assert(sizeof(FPSInf)==0x108);
static_assert(offsetof(FPSInf,estimated_fps_value)==0x38);
static_assert(offsetof(FPSInf,start_times)==0x50);
static_assert(offsetof(FPSInf,frame_timestamp)==0xd0);
static_assert(offsetof(FPSInf,frame_breakdown)==0xe0);
#endif
namespace th20 {
using NativeFrameDeviceClockView = ::FPSInf;
extern FPSInf* native_frame_device_5c4a00;
FPSInf* create_fps_task();
}
