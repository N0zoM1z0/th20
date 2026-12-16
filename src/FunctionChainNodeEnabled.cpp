#include "SystemProtocol.hpp"
#include "FunctionChain.hpp"

namespace th20 {

std::uint32_t funcChainInf::enabled() const {
    return (flags.bits>>chain_node_flag::enabled_bit)&1u;
}

}
