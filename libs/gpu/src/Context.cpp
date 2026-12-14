#include "gpu/Context.h"

#include <cstdio>

#include "core/Assert.h"

#include "Platform.h"

namespace gpu
{
    namespace
    {
        constexpr std::size_t MAX_TEXT = 1024 * 1024; // Longer means the length is wrong
    }

    std::string toString(WGPUStringView text)
    {
        if (text.data == nullptr)
        {
            return {};
        }
        if (text.length == WGPU_STRLEN)
        {
            return std::string(text.data);
        }
        if (!CORE_ASSERT(text.length < MAX_TEXT))
        {
            return {};
        }
        return std::string(text.data, text.length);
    }

    Context::~Context()
    {
        CORE_ASSERT(mDevice == nullptr || mAdapter != nullptr);
        CORE_ASSERT(mAdapter == nullptr || mInstance != nullptr);
        mClosing = true;
        if (mQueue != nullptr)
        {
            wgpuQueueRelease(mQueue);
        }
        if (mDevice != nullptr)
        {
            wgpuDeviceRelease(mDevice);
        }
        if (mAdapter != nullptr)
        {
            wgpuAdapterRelease(mAdapter);
        }
        if (mInstance != nullptr)
        {
            // Lets callbacks for the released objects finish while this object still exists
            wgpuInstanceProcessEvents(mInstance);
            wgpuInstanceRelease(mInstance);
        }
    }

    void Context::start()
    {
        if (mState != ContextState::IDLE)
        {
            return;
        }

        std::string error = "WebGPU is not available";
        mInstance = platform::createInstance(error);
        if (mInstance == nullptr)
        {
            fail(error);
            return;
        }

        CORE_ASSERT(mAdapter == nullptr);
        CORE_ASSERT(mDevice == nullptr);
        mState = ContextState::STARTING;
        mStatus = "Starting";

        WGPURequestAdapterOptions options = WGPU_REQUEST_ADAPTER_OPTIONS_INIT;
        options.powerPreference = WGPUPowerPreference_HighPerformance;
        WGPURequestAdapterCallbackInfo callback = WGPU_REQUEST_ADAPTER_CALLBACK_INFO_INIT;
        callback.mode = WGPUCallbackMode_AllowProcessEvents;
        callback.callback = &Context::onAdapter;
        callback.userdata1 = this;
        wgpuInstanceRequestAdapter(mInstance, &options, callback);
    }

    void Context::poll()
    {
        if (mInstance == nullptr)
        {
            return;
        }
        wgpuInstanceProcessEvents(mInstance);
        if (mDevice != nullptr)
        {
            platform::pollDevice(mDevice);
        }
    }

    void Context::fail(const std::string& reason)
    {
        CORE_ASSERT(!reason.empty());
        mState = ContextState::UNAVAILABLE;
        mStatus = reason;
        std::fprintf(stderr, "gpu: %s\n", reason.c_str());
    }

    void Context::onAdapter(WGPURequestAdapterStatus status, WGPUAdapter adapter, WGPUStringView message, void* pContext, void*)
    {
        Context* pSelf = static_cast<Context*>(pContext);
        if (!CORE_ASSERT(pSelf != nullptr) || pSelf->mClosing)
        {
            return;
        }
        if (status != WGPURequestAdapterStatus_Success || adapter == nullptr)
        {
            std::string detail = toString(message);
            pSelf->fail(detail.empty() ? "No WebGPU adapter" : "No WebGPU adapter: " + detail);
            return;
        }
        CORE_ASSERT(pSelf->mState == ContextState::STARTING);
        CORE_ASSERT(pSelf->mAdapter == nullptr);
        pSelf->mAdapter = adapter;

        WGPUDeviceDescriptor descriptor = WGPU_DEVICE_DESCRIPTOR_INIT;
        descriptor.label = WGPUStringView{ "gpu::Context", WGPU_STRLEN };
        descriptor.uncapturedErrorCallbackInfo.callback = &Context::onError;
        descriptor.deviceLostCallbackInfo.mode = WGPUCallbackMode_AllowProcessEvents;
        descriptor.deviceLostCallbackInfo.callback = &Context::onDeviceLost;
        descriptor.deviceLostCallbackInfo.userdata1 = pSelf;

        WGPURequestDeviceCallbackInfo callback = WGPU_REQUEST_DEVICE_CALLBACK_INFO_INIT;
        callback.mode = WGPUCallbackMode_AllowProcessEvents;
        callback.callback = &Context::onDevice;
        callback.userdata1 = pSelf;
        wgpuAdapterRequestDevice(adapter, &descriptor, callback);
    }

    void Context::onDevice(WGPURequestDeviceStatus status, WGPUDevice device, WGPUStringView message, void* pContext, void*)
    {
        Context* pSelf = static_cast<Context*>(pContext);
        if (!CORE_ASSERT(pSelf != nullptr) || pSelf->mClosing)
        {
            return;
        }
        if (status != WGPURequestDeviceStatus_Success || device == nullptr)
        {
            pSelf->fail("Could not create a WebGPU device: " + toString(message));
            return;
        }
        CORE_ASSERT(pSelf->mState == ContextState::STARTING);
        CORE_ASSERT(pSelf->mAdapter != nullptr);
        pSelf->mDevice = device;
        pSelf->mQueue = wgpuDeviceGetQueue(device);

        std::string name = "WebGPU";
        WGPUAdapterInfo info = WGPU_ADAPTER_INFO_INIT;
        if (wgpuAdapterGetInfo(pSelf->mAdapter, &info) == WGPUStatus_Success)
        {
            std::string deviceName = toString(info.device);
            std::string description = toString(info.description);
            if (!deviceName.empty())
            {
                name = deviceName;
            }
            else if (!description.empty())
            {
                name = description;
            }
            wgpuAdapterInfoFreeMembers(info);
        }
        pSelf->mStatus = name;
        pSelf->mState = ContextState::READY;
    }

    void Context::onDeviceLost(const WGPUDevice*, WGPUDeviceLostReason reason, WGPUStringView message, void* pContext, void*)
    {
        Context* pSelf = static_cast<Context*>(pContext);
        if (!CORE_ASSERT(pSelf != nullptr) || pSelf->mClosing || reason == WGPUDeviceLostReason_Destroyed)
        {
            return;
        }
        pSelf->fail("WebGPU device lost: " + toString(message));
    }

    void Context::onError(const WGPUDevice*, WGPUErrorType, WGPUStringView message, void*, void*)
    {
        CORE_ASSERT(message.data != nullptr || message.length == 0);
        std::fprintf(stderr, "gpu: WebGPU error: %s\n", toString(message).c_str());
    }
}
