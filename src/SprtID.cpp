// SprtID mask and handle-to-handle comparisons. The word assignment and
// word equality are defined with the other SprtID members.
#include "SprtID.hpp"

namespace th20 {
std::uint32_t SprtID::operator&(std::uint32_t mask) const { return value & mask; }

// Called by the predicate helper at 0x00449620 during the getSprt
// special-list traversal.
bool SprtID::operator==(const SprtID& rhs) const { return value == rhs.value; }

// Called by SprtCtrlInf::getSprt(SprtID) at 0x0044CE8B.
bool SprtID::operator!=(const SprtID& rhs) const { return value != rhs.value; }
} // namespace th20
