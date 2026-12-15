#include "FunctionChain.hpp"

namespace th20 {

std::uint32_t funcChainInf::enabled() const {
    return (flags.bits>>1)&1u;
}

}
