#include "SystemProtocol.hpp"
#include "FunctionChain.hpp"

namespace th20 {

template class IntrusiveLink<funcChainInf>;

funcChainInf::funcChainInf() noexcept : priority(0), flags{},
    callback(nullptr), before_insert(nullptr), on_shutdown(nullptr), link(this),
    userdata(nullptr) {}

FunctionChainCallback funcChainInf::shutdown_callback_value() { return on_shutdown; }
void* funcChainInf::userdata_value() { return userdata; }

void funcChainInf::set_callback(FunctionChainCallback value) {
    callback = value;
    before_insert = nullptr;
    on_shutdown = nullptr;
}

void funcChainInf::set_userdata(void* value) {
    userdata = value;
}

void funcChainInf::set_owned() {
    flags.bits |= chain_node_flag::owned;
}

void funcChainInf::enable() {
    flags.bits |= chain_node_flag::enabled;
}

void funcChainInf::disable() {
    flags.bits &= ~chain_node_flag::enabled;
}

void funcChainInf::set_before_insert(FunctionChainCallback value) {
    before_insert = value;
}

void funcChainInf::set_shutdown_callback(FunctionChainCallback value) {
    on_shutdown = value;
}

funcChainInf::~funcChainInf() {
    callback = nullptr;
    before_insert = nullptr;
    on_shutdown = nullptr;
}

} // namespace th20
