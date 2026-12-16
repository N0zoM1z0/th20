#include "SystemProtocol.hpp"
#include "SoundInf.hpp"
#include "SoundStream.hpp"
#include "DiagnosticAllocator.hpp"
#include "Graphics.hpp"
#include "EclDiagnostic.hpp"
#include "SecureCrt.hpp"

namespace th20 {

std::int32_t SoundInf::poll() {
    {
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(11));
        if (!device_owner)
        return 0;
    }
    SoundCommand* command = &commands[0];
    std::int32_t repeat;
    int retired;
command_loop:
    {
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(11));
        repeat = 0;
        switch (command->type) {
        case sound_command::set_volume:
            if (stream)
            stream->set_volume(0);
            break;
        case sound_command::preload_track:
            if (process_graphics.uses_preloaded_music()) {
                ecl_diagnostic_hint("Sound : PreLoad Stage\r\n");
                if (command->stage == 0) {
                    stop_stream();
                    preload(command->argument, command->name);
                    repeat = 1;
                    break;
                }
            } else {
                ecl_diagnostic_hint("Sound : PreLoad Stage\r\n");
                preload(command->argument, command->name);
                repeat = 1;
                break;
            }
            ++command->stage;
            goto effects_pending;
        case sound_command::play_track:
            if (process_graphics.uses_preloaded_music() && command->argument >= 0) {
                if (command->stage == 0) {
                    ecl_diagnostic_hint("Sound : Load Stage\r\n");
                    if (load_track(command->argument) != 0)
                    break;
                } else if (command->stage == 2) {
                    ecl_diagnostic_hint("Sound : Reset Stage\r\n");
                    if (stream && FAILED(stream->reset(0)))
                    break;
                } else if (command->stage == 5) {
                    ecl_diagnostic_hint("Sound : Fill Buffer Stage\r\n");
                    auto* buffer = stream->get_buffer(0);
                    command->argument = stream->get_wave()->get_format()->total_bytes != 0;
                    if (FAILED(stream->fill_buffer(buffer, command->argument, 0)))
                    break;
                } else if (command->stage == 7) {
                    ecl_diagnostic_hint("Sound : Play Stage\r\n");
                    stream->play(0, DSBPLAY_LOOPING, 0);
                } else if (command->stage >= 20) {
                    break;
                }
            } else {
                if (!stream)
                break;
                if (command->stage == 0) {
                    ecl_diagnostic_hint("Sound : Stop Stage\r\n");
                    stream->stop(0);
                } else if (command->stage == 1) {
                    if (stream->busy)
                    goto effects_pending;
                    const char* name = command->argument >= 0 ? track_names[command->argument] : command->name;
                    strcpy_s(queued_track, sizeof(queued_track), name);
                    command->argument = find_track(name);
                    ecl_diagnostic_hint("Sound : Recreate Stage\r\n");
                    stream->recreate(&track_formats[command->argument]);
                } else if (command->stage == 2) {
                    ecl_diagnostic_hint("Sound : ReOpen Stage\r\n");
                    stream->reopen(&track_formats[command->argument], 0);
                } else if (command->stage == 3) {
                    ecl_diagnostic_hint("Sound : Fill Buffer Stage\r\n");
                    auto* buffer = stream->get_buffer(0);
                    stream->reset(0);
                    command->argument = stream->get_wave()->get_format()->total_bytes != 0;
                    if (FAILED(stream->fill_buffer(buffer, command->argument, 0)))
                    break;
                } else if (command->stage == 4) {
                    ecl_diagnostic_hint("Sound : Play Stage\r\n");
                    stream->play(0, DSBPLAY_LOOPING, 0);
                } else if (command->stage >= 7) {
                    break;
                }
            }
            ++command->stage;
            goto effects_pending;
        case sound_command::release_stream:
            if (!stream)
            break;
            {
                if (command->stage == 0) {
                    ecl_diagnostic_hint("Sound : Stop Stage\r\n");
                    stream->stop(1);
                } else if (command->stage == 1) {
                    ecl_diagnostic_hint("Sound : Thread Stop Stage\r\n");
                    if (!notify_thread)
                    break;
                    PostThreadMessageW(notify_thread_id, WM_QUIT, 0, 0);
                } else if (command->stage == 2) {
                    if (WaitForSingleObject(notify_thread, 256) != WAIT_OBJECT_0) {
                        ecl_diagnostic_hint("Sound : Thread Stop Wait Stage\r\n");
                        PostThreadMessageW(notify_thread_id, WM_QUIT, 0, 0);
                        --command->stage;
                    } else {
                        notify_thread = nullptr;
                    }
                } else if (command->stage == 3) {
                    ecl_diagnostic_hint("Sound : Handle Close Stage\r\n");
                    CloseHandle(notify_thread);
                    CloseHandle(notification);
                    notify_thread = nullptr;
                    if (stream) {
                        process_allocator->release_object(stream);
                        stream = nullptr;
                    }
                    stream = nullptr;
                } else if (command->stage == 10) {
                    break;
                }
                ++command->stage;
                goto effects_pending;
            }
        case sound_command::stop_track:
            if (!stream)
            break;
            {
                if (command->stage == 0) {
                    ecl_diagnostic_hint("Sound : Stop Stage\r\n");
                    stream->stop(1);
                } else if (command->stage == 1) {
                    break;
                }
                ++command->stage;
                goto effects_pending;
            }
        case sound_command::fade_out:
            ecl_diagnostic_hint("Sound : Fade Out Stage %d\r\n", command->argument);
            process_sound.fade_out(static_cast<float>(command->argument));
            break;
        case sound_command::pause:
            if (process_graphics.configuration.music_mode == sound_music_mode::streamed) {
                if (stream) {
                    if (stream->busy) {
                        ecl_diagnostic_hint("locked\n");
                        goto effects_pending;
                    }
                    if (stream)
                    stream->pause();
                }
            }
            break;
        case sound_command::resume:
            if (process_graphics.configuration.music_mode == sound_music_mode::streamed) {
                if (stream) {
                    if (stream->busy)
                    goto effects_pending;
                    if (stream)
                    stream->resume();
                }
            }
            break;
        case sound_command::change_track:
            if (stream) {
                const char* name = command->name;
                int index = find_track(name);
                stream->change_track(&track_formats[index]);
                break;
            }
            break;
        default:
            goto effects_pending;
        }
        for (retired = 0; retired < 31; ++retired, ++command) {
            if (!command->type)
            break;
            command[0] = command[1];
        }
    }
    Sleep(1);
    if (repeat)
        goto command_loop;
effects_pending:
    if (!process_graphics.configuration.sound_effects_enabled)
        return commands[0].type;
    {
        std::lock_guard<std::recursive_mutex> guard(process_locks.slot(11));
        // The request pass resets the same command-retirement counter.
        retired = 0;
        for (auto& request : requests) {
            if (request.id < 0)
                break;
            int id = request.id;
            request.id = -1;
            if (request.count < 0) {
                effects[id].stop();
                request.count = 0;
                continue;
            }
            {
                int pan = 0;
                for (int i = 0; i < request.count; ++i)
                    pan += request.pans[i];
                if (request.count > 0)
                    pan /= request.count;
                request.count = 0;
                effects[id].play(pan);
            }
        }
    }
    return commands[0].type;
}

} // namespace th20
