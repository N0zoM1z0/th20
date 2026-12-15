#pragma once
#include <functional>
#include <list>
#include <memory_resource>

namespace th20 {
using GlyphTask = std::function<void()>;
using GlyphTaskNode = std::_List_node<GlyphTask, void*>;
}

namespace std::pmr {
template <>
template <>
void polymorphic_allocator<th20::GlyphTaskNode>::construct<
    th20::GlyphTask, th20::GlyphTask>(
    th20::GlyphTask* const destination, th20::GlyphTask&& source);
}
