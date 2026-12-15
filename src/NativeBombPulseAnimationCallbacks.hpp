#pragma once
#include <cstdint>
namespace th20 {
class SprtInf;
struct FVector;
// Stateless callback object: the original callback (a captureless lambda's
// invoker) constructs it and calls follow_spawn_position.
class SpawnPositionFollower {
public:
    std::int32_t follow_spawn_position(SprtInf* animation);
};
}
