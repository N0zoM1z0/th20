// Checks whether a game file exists, under mutex slot 2.
#include "LockRegistry.hpp"
#include <filesystem>
#include <mutex>
namespace th20 {
bool game_file_exists(const char* source) {
    std::lock_guard<std::recursive_mutex> guard(process_locks.slot(2));
    std::filesystem::path filename(source);
    return std::filesystem::exists(filename);
}
}
