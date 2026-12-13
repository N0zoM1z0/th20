#include "TitleInf.hpp"
#include "GameResourceIo.hpp"
#include "DiagnosticAllocator.hpp"

#include <algorithm>
#include <cstring>
#include <memory_resource>
#include <sstream>
#include <string>

namespace th20 {

std::int32_t TitleInf::load_music_room(void*) {
    auto* bytes = read_game_resource("musiccmt.txt", nullptr, 0);
    std::pmr::string data(reinterpret_cast<const char*>(bytes));
    data.erase(std::remove(data.begin(), data.end(), '\r'), data.end());
    data.erase(std::remove(data.begin(), data.end(), '\f'), data.end());
    std::basic_istringstream<char, std::char_traits<char>, std::pmr::polymorphic_allocator<char>> stream(data);
    std::pmr::string line;
    std::int32_t count = 0;
    while (std::getline(stream, line)) {
        if (line.size() == 0 || line[0] == '#') {
            continue;
        } else if (line[0] == '\\') {
            break;
        } else if (line[0] == '@') {
            strcpy_s(track_files[count], sizeof(track_files[count]), line.substr(1).c_str());
            std::getline(stream, line);
            strcpy_s(track_titles[count], sizeof(track_titles[count]), line.c_str());
            for (std::int32_t row = 0; row < 8; ++row) {
                std::getline(stream, line);
                strcpy_s(track_comments[count][row], sizeof(track_comments[count][row]), line.c_str());
            }
            ++count;
        }
    }
    if (bytes) {
        process_allocator->release_bytes(bytes);
        bytes = nullptr;
    }
    cursor_24.set_count(count);
    cursor_24 = 0;
    scroll_offset = 0;
    track_count = count;
    music_loaded = true;
    return 0;
}

} // namespace th20
