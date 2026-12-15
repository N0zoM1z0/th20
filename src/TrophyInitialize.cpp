#include "TrophyInf.hpp"
#include "TrophyText.hpp"
#include "DiagnosticAllocator.hpp"
#include "DiagnosticLog.hpp"
#include "GameResourceIo.hpp"
#include "NativeRendererAnmFindOrLoadView.hpp"
#include "NativeFileClearPoolView.hpp"
#include "SceneResources.hpp"

#include <algorithm>
#include <memory_resource>
#include <sstream>
#include <string>

namespace th20::trophy_text {
TrophyMsgInf::TrophyMsgInf() noexcept : id(0) {}

void store_encoded(std::uint8_t* destination, std::pmr::string line) {
    // Original loop counts encoded bytes, including the terminator.
    // The count has no consumer in this release build.
    [[maybe_unused]] std::uint32_t bytes_written = 0;
    const auto* source = reinterpret_cast<const std::uint8_t*>(&line[0]);
    std::uint8_t key = 0x77;
    std::uint8_t increment = 7;
    std::uint8_t value;
    do {
        value = *source;
        *destination = *source ^ key;
        ++bytes_written;
        ++source;
        ++destination;
        key = static_cast<std::uint8_t>(key + increment);
        increment += 0x10;
    } while (value != 0);
}
} // namespace th20::trophy_text

namespace th20 {
extern const char trophy_load_failure[];
void release_scene_task_4217c0(void* task);

int scene_resources::initialize_trophies() {
    using namespace trophy_text;
    if (!static_cast<NativeRendererAnmFindOrLoadView*>(current_animation_pool)->load_file(20, "trophy.anm")) {
        report_log_message(&diagnostic_log, trophy_load_failure);
        return -1;
    }
    messages = process_allocator->allocate_array<TrophyMsgInf>(
        "D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\trophy.cpp:92 TrophyMsgInf", 128);
    std::int32_t bytes_read;
    auto* bytes = read_game_resource("trophy.txt", &bytes_read, 0);
    {
        std::pmr::string data(reinterpret_cast<const char*>(bytes));
        data.erase(std::remove(data.begin(), data.end(), '\r'), data.end());
        data.erase(std::remove(data.begin(), data.end(), '\f'), data.end());
        std::basic_istringstream<char, std::char_traits<char>, std::pmr::polymorphic_allocator<char>> stream(data);
        std::pmr::string line;
        while (std::getline(stream, line)) {
            if (line.size() == 0 || line[0] == '#') {
                continue;
            } else if (line[0] == '\\') {
                break;
            } else if (line[0] == '@') {
                const auto id = std::stoul(line.substr(1).c_str());
                messages[id].reset();
                messages[id].id = id;
                std::getline(stream, line);
                auto* title = messages[id].title;
                store_encoded(title, line);
                for (int unlocked = 0; unlocked < 2; ++unlocked) {
                    for (int row = 0; row < 3; ++row) {
                        do {
                            std::getline(stream, line);
                        } while (line == "");
                        auto* description = messages[id].description[unlocked][row];
                        store_encoded(description, line);
                    }
                }
            }
        }
        if (bytes) {
            process_allocator->release_bytes(bytes);
            bytes = nullptr;
        }
    }
    return 0;
}
int scene_resources::release_trophies() {
    release_scene_task_4217c0(current_trophy);
    static_cast<NativeFileClearPoolView*>(current_animation_pool)->release_file_slot_44c430(20);
    TH20_RELEASE_ARRAY_AND_RESET(trophy_text::messages);
    return 0;
}

} // namespace th20
