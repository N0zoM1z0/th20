#include "LaserParameters.hpp"

namespace th20 {

#if defined(_M_IX86)
static_assert(offsetof(LaserInf, active) == 0x10);
static_assert(offsetof(LaserDataInf, handle) == 0x8c);
#endif

// 0x00498FF0: handle lookup used by laser ECL opcodes 704-710. On a match
// the game reads the link's laser pointer twice, once for the handle
// comparison and once for the result.
LaserDataInf* LaserInf::find_laser(std::int32_t handle) {
    IntrusiveList<LaserDataInf>* list = &active;
    {
        auto iterator = list->begin();
        auto* const last = list->end();
        for (; iterator.differs(last); iterator.advance()) {
            auto* const link = iterator.get();
            if (link->node_value()->handle == static_cast<std::uint32_t>(handle))
                return link->node_value();
        }
    }
    return nullptr;
}

} // namespace th20
