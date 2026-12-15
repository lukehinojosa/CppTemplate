#include "OpenXrBinding.h"

#include <array>

#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <GLES2/gl2ext.h>
#include <jni.h>

#include <SDL3/SDL_system.h>
#include <SDL3/SDL_video.h>

#include <core/Assert.h>

#define XR_USE_PLATFORM_ANDROID
#define XR_USE_GRAPHICS_API_OPENGL_ES
#include <openxr/openxr_platform.h>

#include "OpenXrTools.h"

namespace engine::openxr
{
    namespace
    {
        // The app, which the loader and the headset's software need in order to find the game
        struct AndroidApp
        {
            JavaVM* pVm = nullptr;
            jobject activity = nullptr;
        };

        bool findApp(AndroidApp& app)
        {
            CORE_ASSERT(app.activity == nullptr);
            JNIEnv* pEnv = static_cast<JNIEnv*>(SDL_GetAndroidJNIEnv());
            if (pEnv == nullptr || pEnv->GetJavaVM(&app.pVm) != JNI_OK)
            {
                return false;
            }
            jobject activity = static_cast<jobject>(SDL_GetAndroidActivity());
            if (activity == nullptr)
            {
                return false;
            }
            app.activity = pEnv->NewGlobalRef(activity); // Kept while the game runs, as OpenXR holds on to it
            pEnv->DeleteLocalRef(activity);
            return CORE_ASSERT(app.pVm != nullptr) && app.activity != nullptr;
        }

        // Only once, however many times VR is started
        bool startLoader(AndroidApp& app)
        {
            if (app.activity != nullptr)
            {
                return true;
            }
            PFN_xrInitializeLoaderKHR initialize = nullptr;
            if (!findApp(app) || XR_FAILED(findFunction(XR_NULL_HANDLE, "xrInitializeLoaderKHR", initialize)))
            {
                return false;
            }
            XrLoaderInitInfoAndroidKHR info{};
            info.type = XR_TYPE_LOADER_INIT_INFO_ANDROID_KHR;
            info.applicationVM = app.pVm;
            info.applicationContext = app.activity;
            return XR_SUCCEEDED(initialize(reinterpret_cast<const XrLoaderInitInfoBaseHeaderKHR*>(&info)));
        }
    }

    bool prepareInstance(InstanceNeeds& needs)
    {
        static AndroidApp app;
        static XrInstanceCreateInfoAndroidKHR android{};
        CORE_ASSERT(needs.extensions.empty());
        if (!startLoader(app))
        {
            return false;
        }
        android.type = XR_TYPE_INSTANCE_CREATE_INFO_ANDROID_KHR;
        android.applicationVM = app.pVm;
        android.applicationActivity = app.activity;
        needs.pNext = &android;
        // On a computer the streaming software has its own setting for this, so only a headset by itself is asked
        (void)needs.wishes.push(XR_FB_DISPLAY_REFRESH_RATE_EXTENSION_NAME);
        (void)needs.wishes.push(XR_META_PERFORMANCE_METRICS_EXTENSION_NAME);
        (void)needs.wishes.push(XR_FB_COMPOSITION_LAYER_SETTINGS_EXTENSION_NAME);
        (void)needs.wishes.push(XR_FB_FOVEATION_EXTENSION_NAME);
        (void)needs.wishes.push(XR_FB_FOVEATION_CONFIGURATION_EXTENSION_NAME);
        (void)needs.wishes.push(XR_FB_SWAPCHAIN_UPDATE_STATE_EXTENSION_NAME);
        return CORE_ASSERT(needs.extensions.push(XR_KHR_OPENGL_ES_ENABLE_EXTENSION_NAME)) &&
               CORE_ASSERT(needs.extensions.push(XR_KHR_ANDROID_CREATE_INSTANCE_EXTENSION_NAME));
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
        XrResult result = findFunction(instance, "xrGetOpenGLESGraphicsRequirementsKHR", getRequirements);
        XrGraphicsRequirementsOpenGLESKHR requirements{};
        requirements.type = XR_TYPE_GRAPHICS_REQUIREMENTS_OPENGL_ES_KHR;
        if (XR_FAILED(result) || XR_FAILED(result = getRequirements(instance, system, &requirements)))
        {
            return result;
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

    XrResult listTextures(XrSwapchain swapchain, TextureList& textures)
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
}
