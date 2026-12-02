#include "Animation.hpp"
namespace th20 {
void Animation::set_red(std::uint8_t value) { base.channels_490.red=value; }
void Animation::set_green(std::uint8_t value) { base.channels_490.green=value; }
void Animation::set_blue(std::uint8_t value) { base.channels_490.blue=value; }
void Animation::interrupt_mode1() { interrupt(1); }
void shot_hit_notification(std::int32_t) {}
}
