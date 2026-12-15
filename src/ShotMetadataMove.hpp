#pragma once

#include "ShotMetadata.hpp"
#include <memory>

// Out-of-line std::move specialization defined in ShotSharedPtrMoveLegacy.cpp.
// It must be declared before use.
namespace std {
template <>
__declspec(noinline) shared_ptr<th20::ShotMetadata>&& __cdecl
move<shared_ptr<th20::ShotMetadata>&>(
    shared_ptr<th20::ShotMetadata>& source) noexcept;
}
