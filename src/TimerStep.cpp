#include "MenuProtocol.hpp"
#include "Timer.hpp"
#include "ClockScalar.hpp"
namespace th20 {
float Timer::step() const { return *timer_clock_sources[(flags >> timer_flag::clock_source_bit) & 3u]; }
}
