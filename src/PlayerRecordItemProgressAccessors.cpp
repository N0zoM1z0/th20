#include "PlayerRecord.hpp"
#include <algorithm>
namespace th20 {
std::int32_t PlayerRecord::clamped_lives() {
    lives=std::clamp(lives,-1,7);
    return lives;
}
std::int32_t PlayerRecord::clamped_max_lives() {
    max_lives=std::clamp(max_lives,0,7);
    return max_lives;
}
std::int32_t PlayerRecord::clamped_life_pieces() {
    life_pieces=std::clamp(life_pieces,0,10);
    return life_pieces;
}
std::int32_t PlayerRecord::clamped_bombs() {
    bombs=std::clamp(bombs,0,10);
    return bombs;
}
std::int32_t PlayerRecord::clamped_bomb_pieces() {
    bomb_pieces=std::clamp(bomb_pieces,0,10);
    return bomb_pieces;
}
std::int32_t PlayerRecord::clamped_max_bombs() {
    max_bombs=std::clamp(max_bombs,0,7);
    return max_bombs;
}
}
