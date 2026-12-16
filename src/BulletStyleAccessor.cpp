#include "BulletStyle.hpp"

namespace th20 {

// In its own file because it is compiled with different exception settings
// from the other BulletStyle readers.
BulletStyle* bullet_style(std::int32_t type) {
    return &bullet_styles[type];
}

} // namespace th20
