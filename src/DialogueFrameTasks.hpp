#pragma once

#include "AnimationRuntimeOwner.hpp"
#include "DialogueText.hpp"
#include "LockRegistry.hpp"
#include "NativeRendererFormattedTextView.hpp"
#include "TextOutline.hpp"

#include <functional>
#include <memory_resource>
#include <string>

namespace th20 {

void __fastcall cancel_animation_handle_mode2(const AnimationHandle& handle);

namespace dialogue_frame {

// The two event bridges have identical receiver conventions but dispatch
// different animation operations. The bodies are separate native entries.
void __fastcall play_text_ready_event(AnimationHandle& handle);

extern const char text_clear_spaces[];

using TextSlot = AnimationHandle Dialogue::*;

template<TextSlot Slot, bool Immediate, bool Reset = false>
struct NotifyTextReady {
    Dialogue* dialogue;

    explicit NotifyTextReady(Dialogue* owner) : dialogue(owner) {}

    void operator()() const {
        if constexpr (Reset) {
            static_assert(Immediate);
            play_text_ready_event(dialogue->*Slot);
            dialogue->field_108 = 0;
            dialogue->field_10c = 0;
        } else if constexpr (Immediate) {
            play_text_ready_event(dialogue->*Slot);
        } else {
            cancel_animation_handle_mode2(dialogue->*Slot);
        }
    }
};

// These tasks borrow two pointers. In particular, the write task does not
// decode the script until the ASCII task queue invokes it.
template<TextSlot Slot>
struct WriteLiveText {
    Dialogue* dialogue;
    Animation* animation;

    WriteLiveText(Dialogue* owner, Animation* resolved)
        : dialogue(owner), animation(resolved) {}

    void operator()() const {
        const char* text = dialogue_text::decode(reinterpret_cast<const char*>(dialogue->script + 4));
        int font;
        if (dialogue->flags.flag_1) {
            font = 13;
        } else {
            font = 4;
        }
        const int color = *reinterpret_cast<const std::int32_t*>(
            reinterpret_cast<const unsigned char*>(dialogue) +
            (offsetof(Dialogue, fields_118) + dialogue->field_114 * sizeof(std::int32_t)));
        Animation* const target = animation;
        reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_formatted_text_44ac20(
            target, color, 0, font, 0, 0, 0,
            std::function<void()>(NotifyTextReady<Slot, false>(dialogue)), text);
    }
};

template<TextSlot Slot, int Font, bool KeepColor>
struct ClearText {
    Dialogue* dialogue;
    Animation* animation;

    ClearText(Dialogue* owner, Animation* resolved)
        : dialogue(owner), animation(resolved) {}

    void operator()() const {
        if constexpr (KeepColor) {
            const int color = dialogue->fields_118[dialogue->field_114];
            Animation* const target = animation;
            reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_formatted_text_44ac20(
                target, color, 0x20ffffffu, Font, 0, 0, 0, [] {}, text_clear_spaces);
        } else {
            Animation* const target = animation;
            reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_formatted_text_44ac20(
                target, 0, 0x20ffffffu, Font, 0, 0, 0, [] {}, text_clear_spaces);
        }
    }
};

template<TextSlot Slot, bool Reset>
struct WriteTextCopy {
    Dialogue* dialogue;
    std::pmr::string text;
    Animation* animation;

    WriteTextCopy(Dialogue* owner, const std::pmr::string& contents, Animation* resolved)
        : dialogue(owner), text(contents), animation(resolved) {}

    void operator()() const {
        set_next_text_outline_scale(0.6f);
        const char* contents = text.c_str();
        int font;
        if (dialogue->flags.flag_1) {
            font = 13;
        } else {
            font = 4;
        }
        const int color = *reinterpret_cast<const std::int32_t*>(
            reinterpret_cast<const unsigned char*>(dialogue) +
            (offsetof(Dialogue, fields_118) + dialogue->field_114 * sizeof(std::int32_t)));
        Animation* const target = animation;
        reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_formatted_text_44ac20(
            target, color, 0x20000000u, font, 0, 0, 0,
            std::function<void()>(NotifyTextReady<Slot, true, Reset>(dialogue)), contents);
    }
};

template<TextSlot Slot, bool Second>
struct WriteRubyText {
    Dialogue* dialogue;
    std::pmr::string text;
    int horizontal;
    int spacing;
    Animation* animation;

    WriteRubyText(Dialogue* owner, const std::pmr::string& contents,
                  const int& x, const int& width, Animation* resolved)
        : dialogue(owner), text(contents), horizontal(x), spacing(width), animation(resolved) {}

    void operator()() const {
        set_next_text_outline_scale(Second ? 0.6f : 0.5f);
        const char* contents = text.c_str();
        const int align = spacing;
        const int x = horizontal;
        Animation* const target = animation;
        reinterpret_cast<NativeRendererFormattedTextView*>(current_animation_pool)->draw_formatted_text_44ac20(
            target, 0, 0x20ffffffu, 18, x, align, 0,
            std::function<void()>(NotifyTextReady<Slot, true>(dialogue)), contents);
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(9));
        (dialogue->*Slot).set_position(dialogue->text_position);
    }
};

#if defined(_M_IX86)
static_assert(sizeof(WriteLiveText<&Dialogue::handle_58>) == 8);
static_assert(sizeof(WriteTextCopy<&Dialogue::handle_58, false>) == 0x24);
static_assert(sizeof(WriteRubyText<&Dialogue::handle_60, false>) == 0x2c);
#endif

} // namespace dialogue_frame
} // namespace th20
