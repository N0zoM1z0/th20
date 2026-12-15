#pragma once
// Distinct original game-owned animation depth helpers; both cdecl and
// original length returned on x87 ST0. Never conflate with the CRT sqrt.
namespace th20 {
struct FVector;
float animation_depth_squared(const FVector& delta);
float animation_depth(const FVector& delta);
}
