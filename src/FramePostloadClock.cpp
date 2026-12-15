#include "NativeWindowFrameClockView.hpp"
#include <chrono>

using namespace th20;

void FPSInf::reset_time_slot(std::int32_t index) {
    sampled_times[index] =
        std::chrono::steady_clock::now();
    start_times[index] =
        sampled_times[index];
}


void FPSInf::sample_time_slot(std::int32_t index) {
    sampled_times[index] =
        std::chrono::steady_clock::now();
}


double FPSInf::elapsed_time_slot(std::int32_t index) {
    return static_cast<double>(std::chrono::duration_cast<std::chrono::microseconds>(
        sampled_times[index] -
        start_times[index]).count()) / 1000000.0;
}
