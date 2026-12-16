#include "EclRuntime.hpp"

namespace th20 {

int SptInf::select(const char* name) {
    SptResourceInf* source = loader;
    return source->select(this, name);
}

} // namespace th20
