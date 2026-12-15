#pragma once

#include "IntrusiveLink.hpp"
#include <cstddef>
#include <cstdint>

namespace th20 {

class funcChainInf;
using FunctionChainList = IntrusiveList<funcChainInf>;
using FunctionChainIterator = IntrusiveIterator<funcChainInf>;
using FunctionChainLink = IntrusiveLink<funcChainInf>;

// The x86 compile profile explicitly selects the default __cdecl convention.
using FunctionChainCallback = std::int32_t (*)(void*);

// The native flags are a four-byte aggregate word. Allocation, destruction
// and enclosing dispatch ownership remain separately reconstructed.
struct FunctionChainFlags { std::uint32_t bits; };
class funcChainInf {
public:
    std::int32_t priority;
    FunctionChainFlags flags;
    FunctionChainCallback callback;
    FunctionChainCallback before_insert;
    FunctionChainCallback on_shutdown;
    FunctionChainLink link;
    void* userdata;

    funcChainInf() noexcept;
    ~funcChainInf();
    FunctionChainCallback shutdown_callback_value();
    void* userdata_value();
    void set_callback(FunctionChainCallback value);
    void set_userdata(void* value);
    void set_owned();
    void enable();
    void disable();
    std::uint32_t enabled() const;
    void set_before_insert(FunctionChainCallback value);
    void set_shutdown_callback(FunctionChainCallback value);
};

static_assert(sizeof(FunctionChainFlags) == 4);
static_assert(sizeof(void*) != 4 || sizeof(FunctionChainLink) == 20);
static_assert(sizeof(void*) != 4 || sizeof(funcChainInf) == 44);
static_assert(sizeof(void*) != 4 || offsetof(funcChainInf, callback) == 8);
static_assert(sizeof(void*) != 4 || offsetof(funcChainInf, link) == 20);
static_assert(sizeof(void*) != 4 || offsetof(funcChainInf, userdata) == 40);

} // namespace th20
