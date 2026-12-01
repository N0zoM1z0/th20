#include "LaserParameters.hpp"

namespace th20 {

std::int32_t LaserController::cancel_in_rectangle(
    const Vector3& center, const Vector3& dimensions, float angle,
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
            if (link->node_access()->state != 1) {
                if ((link->node_access()->flags & 1) != 0) {
                    cancelled += link->node_access()->cancel_rectangle(
                        center, dimensions, angle, mode, argument);
                }
            }
        }
    }
    return cancelled;
}

}
