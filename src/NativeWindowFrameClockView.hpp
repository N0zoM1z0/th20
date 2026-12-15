#pragma once
#include <cstdint>
#include <cstddef>
#include "TaskInfo.hpp"
#include <chrono>
#include <ctime>

// Original FPSInf task, including the native frame-time storage.
class FPSInf : public th20::TaskInfo {
public:
    std::uint32_t field_10;
    // Frame-rate sampling, refreshed once per second by sample_frame_rate.
    double last_timestamp;
    std::uint32_t slow_frame_count, sample_count;
    // Per second of unpaused play, expected_frame_total grows by 60 and
    // presented_frame_total by the measured rate (60 when above the minimum);
    // replay_slowdown reports their ratio as a percentage.
    double presented_frame_total, expected_frame_total;
    float estimated_fps_value;
    double time_40, time_48;
    std::chrono::steady_clock::time_point start_times[8], sampled_times[8];
    // Wall-clock timestamp for replay/date display; frame timing above uses steady_clock.
    std::chrono::system_clock::time_point frame_timestamp;
    std::time_t frame_time;
    std::tm frame_breakdown;
    FPSInf() noexcept;
    ~FPSInf() override;
    void enable() override;
    std::int32_t initialize();
    std::int32_t draw();
    std::int32_t sample_frame_rate();
    void reset_time_slot(std::int32_t index);
    void sample_time_slot(std::int32_t index);
    double elapsed_time_slot(std::int32_t index);
    double set_expected_frame_total(double value);
    double set_presented_frame_total(double value);
    std::chrono::system_clock::time_point* capture_wall_clock();
    float replay_slowdown();
    float estimated_fps() const;
};
#if defined(_M_IX86)
static_assert(sizeof(FPSInf)==0x108);
static_assert(offsetof(FPSInf,last_timestamp)==0x18);
static_assert(offsetof(FPSInf,presented_frame_total)==0x28);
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
