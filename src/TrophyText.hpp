#pragma once

#include <cstdint>
#include <cstddef>

namespace th20::trophy_text {

struct TrophyMsgInf {
    std::int32_t id;
    std::uint8_t title[256];
    std::uint8_t description[2][3][256];

    TrophyMsgInf() noexcept;
    void reset();
};

static_assert(sizeof(TrophyMsgInf) == 0x704);
static_assert(offsetof(TrophyMsgInf, title) == 4);
static_assert(offsetof(TrophyMsgInf, description) == 0x104);

// Each call overwrites this shared result. The decoder is not reentrant.
extern char decoded_text[256];

// Input must include its encoded NUL and decode to at most 256 bytes.
const char* decode(const std::uint8_t* input);

// Loaded trophy messages, indexed by trophy ID; an entry whose id differs is unused.
extern TrophyMsgInf* messages;
// Decoded trophy title, or nullptr for an unused ID.
const char* title(std::int32_t id);
// Decoded description ROW for the locked (0) or unlocked (1) text, or nullptr.
const char* line(std::int32_t id, std::int32_t unlocked, std::int32_t row);

} // namespace th20::trophy_text
