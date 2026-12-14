#pragma once

#include <string>
#include <webgpu/webgpu.h>

// What WebGPU needs doing differently on the desktop and the web; CMake picks one file to define these
namespace gpu::platform
{
    // Null when WebGPU can't run here, with the reason in error
    [[nodiscard]] WGPUInstance createInstance(std::string& error);

    // Finishes work the device has done
    void pollDevice(WGPUDevice device);
}
