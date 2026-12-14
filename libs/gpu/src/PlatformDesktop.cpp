#include "Platform.h"

#include <cstdlib>
#include <webgpu/wgpu.h>

#include "core/Assert.h"

namespace gpu::platform
{
    namespace
    {
        // Old AMD laptop drivers add a Vulkan layer that hangs beside a second GPU; we pick the GPU ourselves anyway
        void turnOffAmdLayer()
        {
#ifdef _WIN32
            CORE_ASSERT(_putenv_s("DISABLE_LAYER_AMD_SWITCHABLE_GRAPHICS_1", "1") == 0);
#endif
        }
    }

    WGPUInstance createInstance(std::string& error)
    {
        turnOffAmdLayer();

        // No OpenGL backend: it would switch the current GL context out from under the renderer
        WGPUInstanceExtras extras = {};
        extras.chain.sType = (WGPUSType)WGPUSType_InstanceExtras;
        extras.backends = WGPUInstanceBackend_Vulkan | WGPUInstanceBackend_Metal | WGPUInstanceBackend_DX12;
        WGPUInstanceDescriptor descriptor = WGPU_INSTANCE_DESCRIPTOR_INIT;
        descriptor.nextInChain = &extras.chain;
        WGPUInstance instance = wgpuCreateInstance(&descriptor);
        if (instance == nullptr)
        {
            error = "WebGPU is not available";
        }
        return instance;
    }

    void pollDevice(WGPUDevice device)
    {
        // wgpu-native finishes buffer mappings when the device is polled
        if (CORE_ASSERT(device != nullptr))
        {
            wgpuDevicePoll(device, false, nullptr);
        }
    }
}
