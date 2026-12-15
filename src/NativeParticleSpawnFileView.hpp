#pragma once
#include "AnimationFile.hpp"

namespace th20 {
// Native 83B game SprtGroupInf wrapper for the original particle scripts.
// Borrowed class view; the genuine base owns file storage and lifetimes.
struct NativeParticleSpawnFileView : SprtGroupInf {
    AnimationHandle spawn_45d210(const char* expected_stem,
        std::int32_t script, const FVector* position, float rotation,
        std::int32_t special);
};
}
