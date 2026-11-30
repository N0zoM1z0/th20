#pragma once

#include "ShotMetadata.hpp"
#include <memory>

// The native forwarding specialization is defined in ShotSharedPtrMoveLegacy.cpp.
// Declaring it before use preserves the shared_ptr move-argument lifetime.
namespace std {
template <>
__declspec(noinline) shared_ptr<th20::ShotMetadata>&& __cdecl
move<shared_ptr<th20::ShotMetadata>&>(
    shared_ptr<th20::ShotMetadata>& source) noexcept;
}
