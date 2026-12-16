#pragma once

#include <cstdint>

namespace th20 {

// A four-character file tag read as a little-endian word, so the characters
// appear on disk in the order written here.
constexpr std::uint32_t four_cc(char a, char b, char c, char d) {
    return static_cast<std::uint32_t>(a) | static_cast<std::uint32_t>(b) << 8 |
           static_cast<std::uint32_t>(c) << 16 | static_cast<std::uint32_t>(d) << 24;
}

} // namespace th20
