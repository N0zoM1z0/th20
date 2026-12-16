#include "IntrusiveLink.hpp"
#include "DamageRegion.hpp"

namespace th20 {
template class IntrusiveLink<HitInf>;
template struct IntrusiveList<HitInf>;
template class IntrusiveIterator<HitInf>;
} // namespace th20
