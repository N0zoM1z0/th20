#include "NativeWindowFrameClockView.hpp"

std::chrono::system_clock::time_point* FPSInf::frame_pipeline_4ac0e0() {
    frame_timestamp = std::chrono::system_clock::now();
    frame_time = std::chrono::system_clock::to_time_t(frame_timestamp);
    localtime_s(&frame_breakdown, &frame_time);
    return &frame_timestamp;
}
