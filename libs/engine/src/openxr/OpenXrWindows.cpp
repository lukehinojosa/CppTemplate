#include "OpenXrSystem.h"

#include <core/Assert.h>

// Laptops with two graphics chips run the game on the fast one, which is also the one the headset is drawn with. These
// are the names and kinds the drivers look for.
extern "C"
{
    __declspec(dllexport) unsigned long NvOptimusEnablement = 1;
    __declspec(dllexport) unsigned long AmdPowerXpressRequestHighPerformance = 1;
}

namespace engine::openxr
{
    bool prepareSystem(InstanceNeeds& needs)
    {
        CORE_ASSERT(needs.extensions.empty());
        CORE_ASSERT(needs.pNext == nullptr);
        return true; // The loader starts by itself
    }
}
