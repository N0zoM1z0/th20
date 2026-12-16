#include "Animation.hpp"
namespace th20 {
void SprtInf::set_red(std::uint8_t value) { base.color_channels.red=value; }
void SprtInf::set_green(std::uint8_t value) { base.color_channels.green=value; }
void SprtInf::set_blue(std::uint8_t value) { base.color_channels.blue=value; }
void SprtInf::interrupt_label1() { interrupt(1); }
void shot_hit_notification(std::int32_t) {}
}
