#include "HandleGeneration.hpp"
namespace th20 {
std::uint32_t HandleGeneration::operator++(int unused) {
    std::uint32_t old=value;
    value=value+1;
    return old;
}
void HandleGeneration::operator&=(std::uint32_t mask) {
    value &= mask;
}
std::uint32_t HandleGeneration::generation_bits(int bits) {
    return value << bits;
}
bool HandleGeneration::slot_matches(int input) {
    return value == static_cast<std::uint32_t>(input);
}
}
