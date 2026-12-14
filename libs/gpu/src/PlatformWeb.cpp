#include "Platform.h"

#include <emscripten/emscripten.h>

#include "core/Assert.h"

// emdawnwebgpu throws instead of failing when the browser has no WebGPU at all
EM_JS(int, jsHasWebGpu, (), {
    return (typeof navigator !== 'undefined' && navigator.gpu) ? 1 : 0;
});

namespace gpu::platform
{
    WGPUInstance createInstance(std::string& error)
    {
        if (jsHasWebGpu() == 0)
        {
            error = "This browser has no WebGPU";
            return nullptr;
        }
        return wgpuCreateInstance(nullptr);
    }

    void pollDevice(WGPUDevice device)
    {
        // The browser does this itself
        CORE_ASSERT(device != nullptr);
    }
}
