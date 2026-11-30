// Complete native 0x004D47F0 LaserController four-type creator. The separately
// native-verified registration method executes after each successful virtual
// initializer. All four concrete families use the shared typed allocator.
#include "LaserParameters.hpp"
#include "LaserCurveInf.hpp"
#include "LaserLineInf.hpp"
#include "LaserInfiniteInf.hpp"
#include "LaserBeamInf.hpp"
#include "DiagnosticAllocator.hpp"
namespace th20 {

std::int32_t LaserController::create_laser(std::int32_t kind,const void* parameters) {
    if (static_cast<std::int32_t>(count) >= 512) return 0;
    ++next_handle;
    if (static_cast<std::int32_t>(next_handle) < 0x10000) next_handle=0x10000;
    switch (kind) {
    case 0: {
        auto* beam=process_allocator->allocate_object<LaserLineInf>("D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:296 LaserLineInf");
        if (!beam) return 0;
        beam->handle=next_handle;
        if (beam->initialize_laser(parameters)<0) return 0;
        register_laser(beam);
        break;
    }
    case 1: {
        auto* beam=process_allocator->allocate_object<LaserInfiniteInf>("D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:306 LaserInfiniteInf");
        if (!beam) return 0;
        beam->handle=next_handle;
        if (beam->initialize_laser(parameters)<0) return 0;
        register_laser(beam);
        break;
    }
    case 3: {
        auto* beam=process_allocator->allocate_object<LaserBeamInf>("D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:317 LaserBeamInf");
        if (!beam) return 0;
        beam->handle=next_handle;
        if (beam->initialize_laser(parameters)<0) return 0;
        register_laser(beam);
        break;
    }
    case 2: {
        auto* beam=process_allocator->allocate_object<LaserCurveInf>("D:\\cygwin\\home\\zun\\prog\\th20\\src\\game\\laser.cpp:328 LaserCurveInf");
        if (!beam) return 0;
        beam->handle=next_handle;
        if (beam->initialize_laser(parameters)<0) return 0;
        register_laser(beam);
        break;
    }
    }
    return static_cast<std::int32_t>(next_handle);
}
}
