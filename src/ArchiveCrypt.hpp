#pragma once

#include <cstdint>

namespace th20 {

// Byte sum of an archive member name (size includes any embedded zeros).
// The wrapped sum indexes the archive cipher parameter table.
std::uint8_t archive_name_sum(const char* name, std::uint32_t size);

// Decrypt in place. Valid parameters have a positive even block size and a
// limit covering each transformed block; odd or short tails are left
// untouched. Returns data; scratch storage uses new[].
std::uint8_t* archive_decrypt(std::uint8_t* data, std::int32_t size,
    std::uint8_t key, std::uint8_t step, std::int32_t block, std::int32_t limit);

// Inverse of archive_decrypt with the same parameters and tail handling.
// Scratch storage uses new[]/delete[].
std::uint8_t* archive_encrypt(std::uint8_t* data, std::int32_t size,
    std::uint8_t key, std::uint8_t step, std::int32_t block, std::int32_t limit);

} // namespace th20
