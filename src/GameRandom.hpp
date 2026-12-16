#pragma once

#include <cstddef>
#include <cstdint>
#include <random>

namespace th20 {

// The explicit uint32_t engine also preserves the observed x86 storage on hosts
// whose uint_fast32_t is wider. On locked MSVC this is std::minstd_rand.
using GameRandomEngine = std::linear_congruential_engine<std::uint32_t, 48271, 0, 0x7fffffff>;

struct GameRandom {
    std::uint32_t unread_counter = 0;
    GameRandomEngine engine;
    std::uint32_t minimum = 0;
    std::uint32_t upper = 0x00ffff00;
    std::uint32_t modulus = 0;
    std::uint32_t last = 0;
    std::uint32_t id;

    explicit GameRandom(std::uint32_t stream_id);
    // State-changing operations unconditionally own shared mutex slot 10.
    // next requires a nonzero modulus; next_word takes raw engine bits.
    void seed(std::uint32_t value);
    std::uint32_t last_value();
    // Advances the engine and returns its low byte (0x00449D20).
    std::uint8_t random_byte();
    void clear_unread_counter();
    std::uint32_t next();
    std::uint16_t next_word();
    std::uint32_t bounded(std::uint32_t count);
    float unit();
    float range(float limit);
    float signed_unit();
    float radians();
    float centered_radians();
    float signed_range(float limit);
};

static_assert(sizeof(GameRandomEngine) == 4);
static_assert(sizeof(GameRandom) == 28);
static_assert(offsetof(GameRandom, engine) == 4);
static_assert(offsetof(GameRandom, modulus) == 16);
static_assert(offsetof(GameRandom, last) == 20);
static_assert(offsetof(GameRandom, id) == 24);

} // namespace th20
