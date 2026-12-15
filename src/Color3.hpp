#pragma once
#include <cstdint>
namespace th20 {
// ANM color channels, stored in BGR order.
struct Color3 {
    std::uint8_t blue, green, red;
    Color3();
    // Takes red, green, blue; stores BGR.
    Color3(std::uint8_t red, std::uint8_t green, std::uint8_t blue);
};
static_assert(sizeof(Color3) == 3);
}
