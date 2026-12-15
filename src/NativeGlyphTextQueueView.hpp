#pragma once
#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory_resource>
#include "NativeGlyphTaskQueue.hpp"
namespace th20 {
// The glyph task queue (0x005B66E0) seen through the members the original
// STL's list::push_back(T&&) touches. That push_back (0x004162F0) passes the
// task through a real std::move call (the folded identity helper 0x0040B280);
// this compiler's STL treats std::move as an intrinsic and emits a shorter
// body, so the original instantiation is written out here.
struct GlyphTaskListAccess {
    std::pmr::memory_resource* resource;
    void* head;
    std::uint32_t size;
    // std::list::_Emplace instantiation (0x004131E0), bound by address.
    void emplace_node(void* where, std::function<void()>&& task);
    void push_back(std::function<void()>&& task);
};
#if defined(_M_IX86)
static_assert(offsetof(GlyphTaskListAccess,head)==4);
static_assert(offsetof(GlyphTaskListAccess,size)==8);
static_assert(sizeof(GlyphTaskListAccess)==sizeof(GlyphTaskQueue));
#endif
}
