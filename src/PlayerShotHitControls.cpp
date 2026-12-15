#include "Animation.hpp"
namespace th20 {
void SprtInf::set_red(std::uint8_t value) { base.channels_490.red=value; }
void SprtInf::set_green(std::uint8_t value) { base.channels_490.green=value; }
void SprtInf::set_blue(std::uint8_t value) { base.channels_490.blue=value; }
void SprtInf::interrupt_mode1() { interrupt(1); }
void shot_hit_notification(std::int32_t) {}
}
