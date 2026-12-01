#include "Cursor.hpp"
#include <algorithm>

namespace th20 {
bool Cursor::is_excluded(std::int32_t value) {
    return std::any_of(excluded.begin(), excluded.end(),
        [value](std::int32_t candidate) { return candidate == value; });
}
} // namespace th20
