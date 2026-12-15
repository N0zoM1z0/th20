#include "SystemProtocol.hpp"
#include "SoundEffects.hpp"
#include "SoundInf.hpp"
#include <cstring>

namespace th20 {

// Sound effect definition table (0x005AE6E8). Row order matters: channel
// binding searches by id, while request_effect indexes rows directly.
SoundEffectDefinition sound_effect_definitions[90] = {
    {0, 0, -2800, 0, 0, 0},
    {1, 0, -200, 0, 0, 0},
    {3, 1, -1500, 5, 0, 1},
    {4, 1, -1900, 5, 0, 1},
    {2, 2, -1100, 100, 0, 1},
    {28, 3, -700, 100, 0, 1},
    {29, 4, -700, 100, 0, 1},
    {21, 5, -2400, 50, 0, 1},
    {22, 6, -2800, 50, 0, 1},
    {23, 7, -3000, 50, 0, 1},
    {7, 8, -500, 100, 0, 0},
    {9, 9, -400, 100, 0, 0},
    {10, 10, -800, 10, 0, 0},
    {32, 11, -1800, 10, 0, 1},
    {33, 12, -900, 100, 0, 1},
    {27, 5, -1100, 50, 0, 1},
    {18, 13, -1300, 50, 0, 1},
    {19, 14, -1400, 50, 0, 1},
    {5, 15, -1500, 100, 0, 1},
    {34, 16, -1300, 0, 0, 1},
    {36, 39, -880, 0, 0, 1},
    {37, 17, -2000, 0, 0, 1},
    {24, 5, -1400, 20, 0, 1},
    {25, 6, -2200, 20, 0, 1},
    {26, 7, -2200, 20, 0, 1},
    {38, 18, -1700, 50, 0, 1},
    {39, 19, -2000, 50, 0, 1},
    {40, 20, -2300, 50, 0, 1},
    {11, 21, -500, 100, 0, 1},
    {42, 22, -2000, 20, 0, 1},
    {43, 22, -2000, 20, 0, 1},
    {76, 65, -300, 20, 0, 1},
    {13, 23, -100, 90, 0, 1},
    {41, 18, -500, 50, 0, 1},
    {14, 24, -800, 100, 0, 1},
    {15, 25, -1400, 100, 0, 1},
    {35, 26, -1500, 0, 0, 1},
    {12, 27, -1000, 100, 0, 1},
    {16, 28, 0, 100, 0, 1},
    {44, 29, -1400, 100, 0, 1},
    {45, 29, -1200, 100, 0, 1},
    {8, 8, -300, 100, 0, 0},
    {30, 30, -1600, 100, 0, 1},
    {31, 31, -1600, 100, 0, 1},
    {17, 32, -100, 100, 0, 1},
    {46, 33, 0, 100, 0, 1},
    {49, 34, -300, 100, 0, 1},
    {47, 35, 0, 100, 0, 1},
    {48, 36, 0, 100, 0, 1},
    {6, 37, -1400, 100, 0, 1},
    {20, 38, -3000, 0, 1, 1},
    {50, 40, -500, 0, 0, 1},
    {51, 41, 0, 0, 0, 1},
    {52, 42, 0, 0, 0, 1},
    {53, 42, -300, 0, 0, 1},
    {54, 43, -300, 100, 0, 1},
    {55, 44, -1500, 0, 1, 1},
    {56, 45, 0, 100, 0, 1},
    {57, 46, -200, 100, 0, 1},
    {58, 47, -200, 100, 0, 1},
    {59, 48, -1500, 100, 0, 1},
    {60, 49, -1500, 100, 0, 1},
    {61, 50, -1500, 100, 0, 1},
    {62, 51, -1500, 100, 0, 1},
    {63, 52, 0, 100, 0, 1},
    {64, 53, -1400, 5, 0, 1},
    {65, 54, -1400, 5, 0, 1},
    {66, 55, 0, 100, 0, 1},
    {67, 56, 0, 100, 0, 1},
    {68, 57, -2500, 5, 0, 1},
    {69, 58, -1000, 100, 0, 1},
    {70, 59, 0, 100, 0, 1},
    {71, 60, -400, 0, 0, 1},
    {72, 61, -500, 0, 0, 1},
    {73, 62, -500, 0, 0, 1},
    {74, 63, 0, 100, 0, 1},
    {75, 64, 0, 100, 0, 1},
    {77, 66, -1500, 100, 0, 1},
    {78, 67, 0, 100, 0, 1},
    {79, 68, 0, 100, 0, 1},
    {80, 70, 0, 100, 0, 1},
    {81, 69, 0, 100, 0, 1},
    {82, 68, -500, 100, 0, 1},
    {83, 71, 0, 100, 0, 1},
    {84, 30, -1000, 100, 0, 1},
    {85, 30, -1000, 100, 0, 1},
    {86, 31, -1000, 100, 0, 1},
    {87, 31, -1000, 100, 0, 1},
    {88, 44, -2000, 0, 1, 1},
    {89, 44, -2000, 0, 1, 1},
};

SoundCommand::SoundCommand() noexcept {
    type = sound_command::none;
    argument = 0;
    stage = 0;
    std::memset(name, 0, sizeof name);
}

SoundEffectChannel::SoundEffectChannel() noexcept {
    buffer = nullptr;
    cooldown = -1;
    definition = nullptr;
    id = 0;
    pan = 0;
    was_playing = 0;
}

// Shares its code with EnemyPattern::set_base_kind (identical body).
void SoundEffectChannel::set_cooldown(std::int32_t value) {
    cooldown = value;
}

// Queues a sound effect request in one of 12 slots. A repeated ID appends
// its pan (up to 60 per slot); a negative ID marks the first unused slot.
void SoundInf::request_effect(std::int32_t id, std::int32_t pan) {
    std::int32_t cooldown = sound_effect_definitions[id].cooldown;
    std::uint32_t index = 0;
    auto& queue = requests;
    auto* current = queue._Unchecked_begin();
    auto* end = queue._Unchecked_end();
    for (; current != end; ++current) {
        SoundEffectRequest& request = *current;
        if (request.id < 0) break;
        if (request.id == id) {
            if (request.count < 60 && request.count >= 0) {
                request.pans[request.count] = pan;
                ++request.count;
            }
            return;
        }
        ++index;
    }
    if (static_cast<std::int32_t>(index) >= 12) return;
    requests.at(index).id = id;
    requests[index].pans[0] = pan;
    requests[index].count = 1;
    effects[id].set_cooldown(cooldown);
}

// Requests an effect panned by the x position in game coordinates.
void SoundInf::request_effect_at(std::int32_t id, float x) {
    request_effect(id, static_cast<std::int32_t>((x * 1000.0f) / 192.0f));
}

} // namespace th20
