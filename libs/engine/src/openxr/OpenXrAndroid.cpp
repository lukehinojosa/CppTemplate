#include "OpenXrAndroid.h"

#include <jni.h>

#include <SDL3/SDL_system.h>

#include <core/Assert.h>

#define XR_USE_PLATFORM_ANDROID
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

    bool prepareAndroid(InstanceNeeds& needs)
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
        (void)needs.wishes.push(XR_FB_SPACE_WARP_EXTENSION_NAME);
        return CORE_ASSERT(needs.extensions.push(XR_KHR_ANDROID_CREATE_INSTANCE_EXTENSION_NAME));
    }
}
