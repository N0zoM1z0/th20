#pragma once

#include "Interpolation.hpp"
#include "IntrusiveLink.hpp"
#include "ScriptStack.hpp"
#include "GameRandom.hpp"

#include <cstddef>
#include <cstdint>
#include <array>
#include <memory_resource>
#include <vector>

namespace th20 {

struct EclInstruction {
    std::int32_t time;
    std::int16_t opcode;
    std::uint16_t length;
    std::uint16_t references;
    std::uint8_t rank;
    std::uint8_t argument_count;
    std::uint8_t stack_drop;
    std::uint8_t reserved_after_stack_drop;
    std::uint16_t reserved_tail;
};
static_assert(sizeof(EclInstruction) == 16);

struct EclScriptPosition {
    std::int32_t subroutine;
    std::int32_t offset;
    EclScriptPosition() noexcept;
};
static_assert(sizeof(EclScriptPosition) == 8);

struct EclScriptInterpolation : FloatInterpolation {
    std::int32_t frame_base = 0;
    EclScriptPosition position;
    void set_tangent_start(const float& value);
    void set_tangent_end(const float& value);
    void reset_time();
};

class SptInf;

// Aggregate flag storage preserves the observed four-byte initialization.
// The original source type name remains unknown.
struct EclRuntimeFlags { std::uint32_t bits; };
static_assert(sizeof(EclRuntimeFlags) == 4);

struct EclRuntime {
    float time;
    EclScriptPosition position;
    ScriptStack stack;
    std::int32_t async_id;
    SptInf* manager;
    std::int32_t signal;
    std::uint8_t rank;
    std::pmr::vector<EclScriptInterpolation> interpolators;
    EclRuntimeFlags flags;

    EclRuntime() noexcept;
    EclInstruction* current();
    std::int32_t integer_argument(std::int32_t index);
    std::int32_t consuming_integer(std::int32_t index);
    float float_argument(std::int32_t index);
    float consuming_float(std::int32_t index);
    std::int32_t integer_argument_value(std::int32_t index, std::int32_t value);
    float float_argument_value(std::int32_t index, float value);
    std::int32_t* integer_destination(std::int32_t index);
    float* float_destination(std::int32_t index);
    float* float_destination_at(EclInstruction* instruction,
                                std::int32_t frame_base, std::int32_t index);
    std::int32_t consuming_integer_value(std::int32_t index, std::int32_t value);
    float consuming_float_value(std::int32_t index, float value);
    int call_into(EclRuntime* target, std::int32_t argument_skip,
                  std::int32_t name_skip);
    int tick(float delta);
};

struct EclSubroutineRecord {
    const char* name;
    std::uint8_t* header;
};

class SptResourceInf {
public:
    // File loading and include parsing precede the deleting destructor.
    // Derived loading borrows the process cache's writable resource buffers.
    virtual std::int32_t load(const char* path);
    virtual std::int32_t include_resources(std::uint8_t* block);
    virtual ~SptResourceInf();

    std::uint32_t file_count;
    std::uint32_t subroutine_count;
    std::array<std::uint8_t*, 64> files;
    std::uint32_t unused_file_words[64];
    std::pmr::vector<EclSubroutineRecord> records;
    ScriptStack globals;

    SptResourceInf() noexcept;
    // Borrow writable resource buffers. These complete buffer methods have
    // semantic coverage; their compiler contributions remain nonexact.
    int append(std::uint8_t* buffer);
    int activate(SptInf* manager, const char* name);
    int select(SptInf* manager, const char* name);
    int select_index(SptInf* manager, std::int32_t index);
    std::int32_t subroutine_index(const char* name);
    EclInstruction* instruction(std::int32_t subroutine, std::int32_t offset);
};

class SptInf {
public:
    // Native defaults are concrete zero-return methods, not pure virtual slots.
    virtual ~SptInf();
    virtual std::int32_t execute_opcode();
    virtual std::int32_t read_integer(std::int32_t index);
    virtual std::int32_t* integer_destination(std::int32_t index);
    virtual float read_float(std::int32_t index);
    virtual float* float_destination(std::int32_t index);

    std::uint32_t unread_first_word;
    std::uint32_t unread_second_word;
    EclRuntime* current_runtime;
    EclRuntime main;
    SptResourceInf* loader;
    IntrusiveLink<EclRuntime> runtimes;

    SptInf();
    void reset();
    void set_loader(SptResourceInf* value);
    int select(const char* name);
    void select_subroutine(const char* name);
    std::int32_t select_subroutine_index(std::int32_t index);
    void set_subroutine_index(std::int32_t value);
    void set_offset(std::int32_t value);
    void set_time(float value);
    void subtract_time(float value);
    SptResourceInf* loader_value() const;
    EclInstruction* current_instruction();
    int spawn(std::int32_t async_id, std::int32_t argument_skip);
    IntrusiveLink<EclRuntime>* find_runtime(std::int32_t async_id);
    // Destructive owner cleanup; the surrounding lifecycle resets the sentinel.
    void terminate_async();
    // VM opcode 21 marks children ended; tick performs their later retirement.
    void invalidate_async();
    int tick(float delta);
};

// Native shared random owner. Production construction remains unresolved.
extern GameRandom script_random;

#if defined(_M_IX86)
static_assert(sizeof(EclRuntime) == 72);
static_assert(offsetof(EclRuntime, stack) == 12);
static_assert(offsetof(EclRuntime, interpolators) == 52);
static_assert(offsetof(EclRuntime, flags) == 68);
static_assert(sizeof(EclScriptInterpolation) == 56);
static_assert(offsetof(EclScriptInterpolation, frame_base) == 44);
static_assert(sizeof(EclSubroutineRecord) == 8);
static_assert(sizeof(SptInf) == 112);
static_assert(offsetof(SptInf, main) == 16);
static_assert(offsetof(SptInf, loader) == 88);
static_assert(offsetof(SptInf, runtimes) == 92);
static_assert(sizeof(SptResourceInf) == 564);
static_assert(offsetof(SptResourceInf, files) == 12);
static_assert(offsetof(SptResourceInf, unused_file_words) == 268);
static_assert(offsetof(SptResourceInf, records) == 524);
static_assert(offsetof(SptResourceInf, globals) == 540);
#endif

} // namespace th20
