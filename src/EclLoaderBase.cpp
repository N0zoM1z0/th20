#include "EclRuntime.hpp"

namespace th20 {

SptResourceInf::SptResourceInf() noexcept
    : file_count(0), subroutine_count(0), files{}, unused_file_words{} {}

SptResourceInf::~SptResourceInf() = default;

std::int32_t SptResourceInf::load(const char*) { return 0; }

std::int32_t SptResourceInf::include_resources(std::uint8_t*) { return 0; }

} // namespace th20
