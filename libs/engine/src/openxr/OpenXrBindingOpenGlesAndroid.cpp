#include "OpenXrBinding.h"

#include <array>

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <GLES2/gl2ext.h>
#include <jni.h>

#include <SDL3/SDL_video.h>

#include <core/Assert.h>

#define XR_USE_PLATFORM_ANDROID
#define XR_USE_GRAPHICS_API_OPENGL_ES
#include <openxr/openxr_platform.h>

#include "OpenXrSystem.h"
#include "OpenXrTools.h"

namespace engine::openxr
{
    bool prepareInstance(InstanceNeeds& needs)
    {
        return prepareSystem(needs) && CORE_ASSERT(needs.extensions.push(XR_KHR_OPENGL_ES_ENABLE_EXTENSION_NAME));
    }

    XrResult createSession(XrInstance instance, XrSystemId system, XrSession& session)
    {
        XrGraphicsBindingOpenGLESAndroidKHR binding{};
        binding.type = XR_TYPE_GRAPHICS_BINDING_OPENGL_ES_ANDROID_KHR;
        binding.display = eglGetCurrentDisplay();
        binding.context = eglGetCurrentContext();
        EGLint configId = 0;
        EGLint count = 0;
        if (!CORE_ASSERT(binding.display != EGL_NO_DISPLAY) || !CORE_ASSERT(binding.context != EGL_NO_CONTEXT) ||
            !eglQueryContext(binding.display, binding.context, EGL_CONFIG_ID, &configId))
        {
            return XR_ERROR_GRAPHICS_DEVICE_INVALID;
        }
        const std::array<EGLint, 3> wanted = { EGL_CONFIG_ID, configId, EGL_NONE };
        if (!eglChooseConfig(binding.display, wanted.data(), &binding.config, 1, &count) || count != 1)
        {
            return XR_ERROR_GRAPHICS_DEVICE_INVALID;
        }

        // OpenXR insists on this being asked before it will make a session
        PFN_xrGetOpenGLESGraphicsRequirementsKHR getRequirements = nullptr;
        const XrResult found = findFunction(instance, "xrGetOpenGLESGraphicsRequirementsKHR", getRequirements);
        XrGraphicsRequirementsOpenGLESKHR requirements{};
        requirements.type = XR_TYPE_GRAPHICS_REQUIREMENTS_OPENGL_ES_KHR;
        const XrResult asked = XR_FAILED(found) ? found : getRequirements(instance, system, &requirements);
        if (XR_FAILED(asked))
        {
            return asked;
        }

        // Colours come out ready for the screen already, and OpenGL ES would make them so a second time
        if (SDL_GL_ExtensionSupported("GL_EXT_sRGB_write_control"))
        {
            glDisable(GL_FRAMEBUFFER_SRGB_EXT);
        }

        XrSessionCreateInfo info{};
        info.type = XR_TYPE_SESSION_CREATE_INFO;
        info.next = &binding;
        info.systemId = system;
        return xrCreateSession(instance, &info, &session);
    }

    int64_t getSrgbFormat()
    {
        return GL_SRGB8_ALPHA8;
    }

    XrResult listTextures(XrSwapchain swapchain, const XrSwapchainCreateInfo&, TextureList& textures)
    {
        CORE_ASSERT(swapchain != XR_NULL_HANDLE);
        CORE_ASSERT(textures.empty());
        std::array<XrSwapchainImageOpenGLESKHR, MAX_IMAGES> images{};
        for (XrSwapchainImageOpenGLESKHR& image : images)
        {
            image.type = XR_TYPE_SWAPCHAIN_IMAGE_OPENGL_ES_KHR;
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

    void matchRows(unsigned int) {} // They're in the same order already

    void finishDrawing(unsigned int texture)
    {
        CORE_ASSERT(texture != 0); // OpenGL sees to it by itself
    }

    PictureRules getPictureRules()
    {
        return {};
    }
}
