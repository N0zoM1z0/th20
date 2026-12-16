#include "Animation.hpp"

namespace th20 {

bool SprtInf::is_active() const {
    return base.instruction_offset >= 0;
}

} // namespace th20
