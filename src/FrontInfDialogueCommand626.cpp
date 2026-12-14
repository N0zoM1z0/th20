#include "FrontInfDialogueCommand626.hpp"
#include "AnimationFile.hpp"
#include "Card.hpp"
#include "DiagnosticAllocator.hpp"
#include "DialogueText.hpp"
#include "Graphics.hpp"
#include "SecureCrt.hpp"
#include "Session.hpp"
#include "SoundInf.hpp"
#include <cstdint>
#include <cstring>

namespace th20 {

void FrontInf::set_dialogue_command_4b9740(std::int32_t command) {
#if defined(_MSC_VER) && defined(_M_IX86)
    // The original resets the x87 unit (WAIT/FNINIT) before handling the
    // command. MSVC has no intrinsic for it and _fpreset is a CRT call.
    __asm { finit }
#endif
    if (command == -1 || command == -3) {
        const std::int32_t selector = command == -1 ? 1 : 0;
        if (session.field_70_is_two() && current_game_controller->restart() == 0) {
            char queued_voice_path[0x100];
            strcpy_s(queued_voice_path, 0x100, current_stage_definition->music_paths[selector]);
            char* suffix = queued_voice_path + std::strlen(queued_voice_path);
            suffix[0] = '.';
            suffix[1] = 'w';
            suffix[2] = 'a';
            suffix[3] = 'v';
            suffix[4] = '\0';
            if (std::strcmp(process_sound.queued_track_name(), queued_voice_path) == 0)
                return;
        }

        {
            process_graphics.play_front_dialogue_voice_4d9b50(selector,
                current_stage_definition->voice_ids[selector]);
        }
        auto* file = current_front->message_animation_file();
        file->spawn(nullptr, selector + 1, -1, nullptr);
        return;
    }

    if (command == -2) {
        if (reinterpret_cast<NativeCardEndFlagView*>(th20::card(0))
                ->requires_extra_sound_488880() != 0) {
            current_pause->open_stage_result();
        } else {
            current_game_controller->conclude_dialogue();
        }
        return;
    }

    if (has_dialogue()) {
        process_allocator->release_object(dialogue);
        dialogue = nullptr;
        dialogue = nullptr;
    }
    dialogue = process_allocator->allocate_object<Dialogue>(front_dialogue_allocator_label_5706f8,
            reinterpret_cast<std::uint8_t*>(*reinterpret_cast<const std::int32_t*>(
                message_bytes + command * 8 + 4) + reinterpret_cast<std::uintptr_t>(message_bytes)));
    dialogue->state = command;
}

} // namespace th20
