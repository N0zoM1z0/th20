#include "Cursor.hpp"

namespace th20 {

Cursor::Cursor() noexcept
    : current(0), previous(0), count(999), minimum(0), wrapping(1) {}

} // namespace th20
