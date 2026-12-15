#pragma once
#include "FunctionChain.hpp"
#include "LockRegistry.hpp"
#include "DiagnosticAllocator.hpp"

namespace th20 {
// Complete native owner storage; process construction and shutdown are open.
class FuncCtrlInf {
public:
    FunctionChainLink* current;
    FunctionChainList update_chain, draw_chain;
    std::uint32_t shutting_down;
    FuncCtrlInf();
    ~FuncCtrlInf();
    void shutdown();
    funcChainInf* create(FunctionChainCallback callback);
    void remove_unlocked(funcChainInf* node);
    void remove(funcChainInf* node);
    std::int32_t insert_update(funcChainInf* node, std::int32_t priority);
    std::int32_t insert_draw(funcChainInf* node, std::int32_t priority);
    std::int32_t update();
    std::int32_t draw();
};
extern FuncCtrlInf* process_chain;
funcChainInf* register_update(std::int32_t priority, FunctionChainCallback callback, void* userdata);
funcChainInf* register_update_disabled(std::int32_t priority, FunctionChainCallback callback, void* userdata);
funcChainInf* register_draw(std::int32_t priority, FunctionChainCallback callback, void* userdata);
funcChainInf* register_draw_disabled(std::int32_t priority, FunctionChainCallback callback, void* userdata);
#if defined(_M_IX86)
static_assert(sizeof(FuncCtrlInf)==56);
static_assert(offsetof(FuncCtrlInf,update_chain)==4);
static_assert(offsetof(FuncCtrlInf,draw_chain)==0x1c);
static_assert(offsetof(FuncCtrlInf,shutting_down)==0x34);
#endif
}
