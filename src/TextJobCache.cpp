#include "TextJob.hpp"
#include "WindowState.hpp"
#include "TextLine.hpp"
#include "DiagnosticObjectFactories.hpp"
#include "AnimationFile.hpp"
#include "AnimationRuntimeOwner.hpp"
#include "NativeRendererFormattedTextView.hpp"
#include "NativeCardAsciiTaskQueueView.hpp"
#include "SecureCrt.hpp"

#include <cstdarg>
#include <utility>

namespace th20 {

extern template JapaneseStrInf* DiagnosticAllocator::allocate_object<JapaneseStrInf>(const char*);
extern template void DiagnosticAllocator::release_object<JapaneseStrInf>(JapaneseStrInf*);

void format_japanese_text(char* output, const char* format, std::va_list arguments) {
    vsprintf_s(output, 256, format, arguments);
}

struct TextJobTask {
    JapaneseStrInf* job;
    std::pmr::string text;

    TextJobTask(JapaneseStrInf* const& input, const std::pmr::string& source)
        : job(input), text(source) {}
    void operator()() const;
};

// Preserve the original out-of-line std::forward instantiation for the
// erased callable that owns the text job.
template __declspec(noinline) TextJobTask&&
std::forward<TextJobTask>(TextJobTask&) noexcept;

void TextJobTask::operator()() const {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(18));
    if (job->cancelled) {
        process_allocator->release_object(job);
        return;
    }
    reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_formatted_text_44ac20(
        &job->animation, job->field_650, job->shadow_color, job->font,
        0, job->spacing, reinterpret_cast<std::int32_t>(&job->ready),
        // The upload job publishes ready itself; the native notification is empty.
        [] {}, text.c_str());
}

void __cdecl AsciiInf::render_japanese_format(const FVector& position, std::string_view format, ...) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(18));
    char formatted[256];
    std::va_list arguments;
    va_start(arguments, format);
    format_japanese_text(formatted, format.data(), arguments);
    va_end(arguments);
    std::pmr::string text(formatted);
    JapaneseStrInf* cached = nullptr;
    {
        auto& list = jobs;
        auto it = list.begin();
        auto* end = list.end();
        for (; it.differs(end); it.advance()) {
            auto* link = it.get();
            if (link->node_access()->text == text && link->node_access()->font == field_1a1e4) {
                cached = link->node_access();
                if (cached->frames == 0) {
                    cached->position.x = position.x * window_state.scale;
                    cached->position.y = position.y * window_state.scale;
                    cached->color = color;
                    cached->shadow_color = shadow_color;
                    cached->field_650 = field_1a1c8;
                    cached->frames = 1;
                } else {
                    auto* job = process_allocator->allocate_object<JapaneseStrInf>(
                        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\ascii.cpp:1118 JapaneseStrInf");
                    job->font = field_1a1e4;
                    job->measured = cached->measured;
                    job->atlas = cached->atlas;
                    text_animation_file()->initialize_sprite(&job->animation, 52);
                    job->animation.set_texture_rectangle(job->atlas.x, job->atlas.y, job->atlas.width, job->atlas.height);
                    job->text = text;
                    job->ready = true;
                    job->shared_ready = &cached->ready;
                    prepare_text_job(position, job);
                }
                break;
            }
        }
    }
    if (!cached) {
        auto* job = process_allocator->allocate_object<JapaneseStrInf>(
            "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\ascii.cpp:1139 JapaneseStrInf");
        prepare_text_job(position, job);
        text_animation_file()->initialize_sprite(&job->animation, 27);
        job->font = field_1a1e4;
        if (!job->spacing) {
            job->measured = measure_glyph_text_4156e0(text.c_str(), field_1a1e4);
            job->atlas.width = job->measured.x;
            job->atlas.height = job->measured.y;
        } else {
            job->measured = measure_glyph_text_4156e0("\x89\xbc", field_1a1e4);
            job->measured.x += static_cast<int>(text.size()) * job->spacing;
            job->atlas.width = job->measured.x;
            job->atlas.height = job->measured.y;
        }
        IntPoint atlas_position = reserve_text_atlas(job->atlas.width, job->atlas.height);
        if (atlas_position.x < 0) {
            process_allocator->release_object(job);
            job = nullptr;
            return;
        }
        job->atlas.x = atlas_position.x;
        job->atlas.y = atlas_position.y;
        job->animation.set_texture_rectangle(job->atlas.x, job->atlas.y, job->atlas.width, job->atlas.height);
        job->ready = false;
        job->cancelled = false;
        job->text = text;
        reinterpret_cast<NativeCardAsciiTaskQueueView*>(this)->enqueue_470180(
            std::function<void()>(TextJobTask(job, text)));
    }
}

} // namespace th20
