// SprtID mask and handle-to-handle comparisons. The word assignment and
// word equality are defined with the other SprtID members.
#include "SprtID.hpp"

namespace th20 {
std::uint32_t SprtID::operator&(std::uint32_t mask) const { return value & mask; }

// Original 47-byte SprtID reference equality, called by native 0x00449600
// predicate helper at 0x00449620 within getSprt special-list traversal.
bool SprtID::operator==(const SprtID& rhs) const { return value == rhs.value; }

// This reference-comparison member is independently a complete original
// 47-byte function called by SprtCtrlInf::getSprt(SprtID) at 0x0044CE8B.
bool SprtID::operator!=(const SprtID& rhs) const { return value != rhs.value; }
} // namespace th20
