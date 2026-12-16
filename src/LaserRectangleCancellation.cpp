#include "GameplayProtocol.hpp"
#include "LaserParameters.hpp"

namespace th20 {

std::int32_t LaserInf::cancel_in_rectangle(
    const FVector& center, const FVector& dimensions, float angle,
    std::int32_t mode, std::int32_t argument) {
    std::int32_t cancelled = 0;
    cancel_position = center;
    cancel_size = dimensions;
    {
        auto& list = active;
        auto it = list.begin();
        auto* last = list.end();
        for (; it.differs(last); it.advance()) {
            auto* link = it.get();
            if (link->node_access()->state != laser_state::erasing) {
                if ((link->node_access()->flags & laser_flag::updated) != 0) {
                    cancelled += link->node_access()->cancel_rectangle(
                        center, dimensions, angle, mode, argument);
                }
            }
        }
    }
    return cancelled;
}

}
