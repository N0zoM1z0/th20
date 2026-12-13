#include "AnimationRendererStorage.hpp"

namespace th20 {
RendererGroup::RendererGroup() = default;
RendererGroupArray::RendererGroupArray() noexcept = default;
RendererGroup& RendererGroupArray::operator[](std::size_t index) {
    return records[index];
}
} // namespace th20
