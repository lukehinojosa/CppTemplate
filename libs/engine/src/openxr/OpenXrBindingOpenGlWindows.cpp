#include "OpenXrBinding.h"

#include <array>

#include <core/Assert.h>

// Kept apart from raylib, whose names clash with the Windows headers
#define WIN32_LEAN_AND_MEAN
#undef NOMINMAX
#define NOMINMAX
#include <windows.h>

#include <unknwn.h> // openxr_platform.h needs its types

#define XR_USE_PLATFORM_WIN32
#define XR_USE_GRAPHICS_API_OPENGL
#include <openxr/openxr_platform.h>

// Laptops with two graphics chips run the game on the fast one, which is also the one the headset is drawn with
extern "C"
{
    __declspec(dllexport) DWORD NvOptimusEnablement = 1;
    __declspec(dllexport) DWORD AmdPowerXpressRequestHighPerformance = 1;
}

namespace engine::openxr
{
    bool prepareInstance(InstanceNeeds& needs)
    {
        CORE_ASSERT(needs.extensions.empty());
        return CORE_ASSERT(needs.extensions.push(XR_KHR_OPENGL_ENABLE_EXTENSION_NAME));
    }

    XrResult createSession(XrInstance instance, XrSystemId system, XrSession& session)
    {
        XrGraphicsBindingOpenGLWin32KHR binding{};
        binding.type = XR_TYPE_GRAPHICS_BINDING_OPENGL_WIN32_KHR;
        binding.hDC = wglGetCurrentDC();
        binding.hGLRC = wglGetCurrentContext();
        if (!CORE_ASSERT(binding.hDC != nullptr) || !CORE_ASSERT(binding.hGLRC != nullptr))
        {
            return XR_ERROR_GRAPHICS_DEVICE_INVALID;
        }

        // OpenXR insists on this being asked before it will make a session
        PFN_xrVoidFunction pFunction = nullptr;
        XrResult result = xrGetInstanceProcAddr(instance, "xrGetOpenGLGraphicsRequirementsKHR", &pFunction);
        if (XR_FAILED(result) || pFunction == nullptr)
        {
            return XR_FAILED(result) ? result : XR_ERROR_FUNCTION_UNSUPPORTED;
        }
        XrGraphicsRequirementsOpenGLKHR requirements{};
        requirements.type = XR_TYPE_GRAPHICS_REQUIREMENTS_OPENGL_KHR;
        result = reinterpret_cast<PFN_xrGetOpenGLGraphicsRequirementsKHR>(pFunction)(instance, system, &requirements);
        if (XR_FAILED(result))
        {
            return result;
        }

        XrSessionCreateInfo info{};
        info.type = XR_TYPE_SESSION_CREATE_INFO;
        info.next = &binding;
        info.systemId = system;
        return xrCreateSession(instance, &info, &session);
    }

    int64_t getSrgbFormat()
    {
        return 0x8C43; // GL_SRGB8_ALPHA8, which Windows' own header leaves out
    }

    XrResult listTextures(XrSwapchain swapchain, const XrSwapchainCreateInfo&, TextureList& textures)
    {
        CORE_ASSERT(swapchain != XR_NULL_HANDLE);
        CORE_ASSERT(textures.empty());
        std::array<XrSwapchainImageOpenGLKHR, MAX_IMAGES> images{};
        for (XrSwapchainImageOpenGLKHR& image : images)
        {
            image.type = XR_TYPE_SWAPCHAIN_IMAGE_OPENGL_KHR;
        }
        uint32_t count = 0;
        const XrResult result = xrEnumerateSwapchainImages(swapchain, (uint32_t)images.size(), &count,
                                                           reinterpret_cast<XrSwapchainImageBaseHeader*>(images.data()));
        if (XR_FAILED(result))
        {
            return result;
        }
        for (uint32_t i = 0; i < count && i < images.size(); i++)
        {
            (void)textures.push(images[i].image); // Both hold as many as were asked for
        }
        return result;
    }

    void forgetTextures(const TextureList&) {}

    void useFoveation(const TextureList&, bool) {} // The driver sees to it

    void finishDrawing(unsigned int texture)
    {
        CORE_ASSERT(texture != 0); // OpenGL sees to it by itself
    }

    PictureRules getPictureRules()
    {
        return {};
    }
}
