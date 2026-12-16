#pragma once
#include <functional>
#include <list>
#include <memory_resource>
namespace th20 {
// Glyph task queue (0x005B66E0): a 12-byte PMR list holding the memory
// resource, the sentinel node and the task count.
using GlyphTaskQueue = std::pmr::list<std::function<void()>>;
extern GlyphTaskQueue glyph_task_queue;
#if defined(_M_IX86)
static_assert(sizeof(GlyphTaskQueue)==12);
#endif
}
