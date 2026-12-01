#include <charconv>
#include <cstdint>

namespace th20 {
void format_grouped_score(char* buffer, std::int32_t capacity, std::int64_t value) {
    if (value < 0) {
        value *= -1;
        buffer[0] = '-';
        ++buffer;
        --capacity;
    }
    if (value < 1000) {
        auto result = std::to_chars(&buffer[0], buffer + capacity, value, 10);
        result.ptr[0] = '\0';
    } else if (value < 1000000) {
        value = value / 1000 * 10 * 1000 + value % 1000;
        auto result = std::to_chars(&buffer[0], buffer + capacity,
                                    static_cast<std::int32_t>(value), 10);
        result.ptr[0] = '\0';
        buffer[result.ptr - &buffer[0] - 4] = ',';
    } else if (value < 1000000000) {
        value = value / 1000000 * 100 * 1000 * 1000 +
                value / 1000 % 1000 * 10 * 1000 + value % 1000;
        auto result = std::to_chars(&buffer[0], buffer + capacity, value, 10);
        result.ptr[0] = '\0';
        buffer[result.ptr - &buffer[0] - 4] = ',';
        buffer[result.ptr - &buffer[0] - 8] = ',';
    } else if (value < 1000000000000LL) {
        value = value / 1000000000 * 1000 * 1000000000 +
                value / 1000000 % 1000 * 100 * 1000000 +
                value / 1000 % 1000 * 10 * 1000 + value % 1000;
        auto result = std::to_chars(&buffer[0], buffer + capacity, value, 10);
        result.ptr[0] = '\0';
        buffer[result.ptr - &buffer[0] - 4] = ',';
        buffer[result.ptr - &buffer[0] - 8] = ',';
        buffer[result.ptr - &buffer[0] - 12] = ',';
    } else {
        value = value / 1000000000000LL % 1000 * 10000 * 1000000000000LL +
                value / 1000000000 % 1000 * 1000 * 1000000000 +
                value / 1000000 % 1000 * 100 * 1000000 +
                value / 1000 % 1000 * 10 * 1000 + value % 1000;
        auto result = std::to_chars(&buffer[0], buffer + capacity, value, 10);
        result.ptr[0] = '\0';
        buffer[result.ptr - &buffer[0] - 4] = ',';
        buffer[result.ptr - &buffer[0] - 8] = ',';
        buffer[result.ptr - &buffer[0] - 12] = ',';
        buffer[result.ptr - &buffer[0] - 16] = ',';
    }
}
} // namespace th20
