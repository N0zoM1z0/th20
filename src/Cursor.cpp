#include "Cursor.hpp"

namespace th20 {

Cursor::~Cursor() = default;

void Cursor::snapshot() {
    previous = current;
}

std::int32_t Cursor::changed() const {
    return previous != current;
}

std::int32_t Cursor::selected(std::int32_t index) const {
    return current == index;
}

std::int32_t Cursor::operator!=(std::int32_t index) const {
    return current != index;
}

void Cursor::set_count(std::int32_t value) {
    count = value;
}

void Cursor::set_wrapping(std::int32_t value) {
    wrapping = value;
}

void Cursor::save() {
    selection_history.push(current);
    count_history.push(count);
    excluded.clear();
}

void Cursor::restore() {
    if (selection_history.empty() != true) {
        current = selection_history.top();
        selection_history.pop();
        count = count_history.top();
        count_history.pop();
    }
    excluded.clear();
}


std::int32_t Cursor::move(std::int32_t delta) {
    if (count <= 0) return current;
    do {
        current += delta;
        while (current >= count) {
            if (wrapping) current -= count - minimum;
            else current = count - 1;
        }
        while (current < minimum) {
            if (wrapping) current += count - minimum;
            else current = minimum;
        }
    } while (is_excluded(current));
    return current;
}
void Cursor::next(std::int32_t) { move(1); }
void Cursor::prev(std::int32_t) { move(-1); }
std::int32_t Cursor::operator+=(std::int32_t steps) { return move(steps); }
std::int32_t Cursor::operator-=(std::int32_t steps) { return move(-steps); }
std::int32_t Cursor::less_than(std::int32_t value) const { return current < value; }
void Cursor::exclude(std::int32_t value) {
    if (is_excluded(value)) return;
    excluded.push_back(value);
    while (is_excluded(current)) {
        current++;
        if (current >= count) current = 0;
    }
}
void Cursor::exclude(std::uint32_t value) {
    if (is_excluded(value)) return;
    excluded.push_back(value);
    while (is_excluded(current)) {
        current++;
        if (current >= count) current = 0;
    }
}
std::int32_t Cursor::current_value() const { return current; }
std::int32_t Cursor::operator+(std::int32_t offset) const { return current + offset; }
std::int32_t Cursor::operator/(std::int32_t divisor) const { return current / divisor; }
std::int32_t Cursor::operator%(std::int32_t divisor) const { return current % divisor; }
void Cursor::clear_exclusions() { excluded.clear(); }
} // namespace th20
