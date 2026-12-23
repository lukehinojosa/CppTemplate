#include "OpenXrSession.h"

#include <algorithm>
#include <chrono>
#include <cstring>
#include <iterator>
#include <vector>

#include <raylib.h>

#include <core/Assert.h>
#include <core/FixedVector.h>

#include "OpenXrBinding.h"
#include "OpenXrTools.h"

namespace engine::openxr
{
    namespace
    {
        constexpr XrViewConfigurationType TWO_EYES = XR_VIEW_CONFIGURATION_TYPE_PRIMARY_STEREO;
        constexpr int MAX_EVENTS_PER_FRAME = 64;
        constexpr double SECONDS_PER_TICK = 1e-9;
        constexpr int FRAMES_TO_SETTLE = 10;

        // Asking for an extension that isn't there would fail altogether
        std::vector<const char*> listExtensions(const InstanceNeeds& needs)
        {
            CORE_ASSERT(!needs.extensions.empty());
            std::vector<const char*> names(needs.extensions.begin(), needs.extensions.end());
            uint32_t count = 0;
            if (needs.wishes.empty() || XR_FAILED(xrEnumerateInstanceExtensionProperties(nullptr, 0, &count, nullptr)))
            {
                return names;
            }
            XrExtensionProperties blank{};
            blank.type = XR_TYPE_EXTENSION_PROPERTIES;
            std::vector<XrExtensionProperties> found(count, blank);
            if (XR_FAILED(xrEnumerateInstanceExtensionProperties(nullptr, count, &count, found.data())))
            {
                return names;
            }
            std::copy_if(needs.wishes.begin(), needs.wishes.end(), std::back_inserter(names), [&found](const char* pName)
            {
                return std::any_of(found.begin(), found.end(), [pName](const XrExtensionProperties& extension)
                {
                    return std::strcmp(extension.extensionName, pName) == 0;
                });
            });
            CORE_ASSERT(names.size() >= needs.extensions.size());
            return names;
        }

        bool isListed(const std::vector<const char*>& extensions, const char* pWanted)
        {
            CORE_ASSERT(pWanted != nullptr);
            return std::any_of(extensions.begin(), extensions.end(), [pWanted](const char* pName) { return std::strcmp(pName, pWanted) == 0; });
        }
    }

    OpenXrSession::~OpenXrSession()
    {
        CORE_ASSERT(mSession == XR_NULL_HANDLE || mInstance != XR_NULL_HANDLE);
        CORE_ASSERT(!mIsRunning || mSession != XR_NULL_HANDLE);
        if (mSession != XR_NULL_HANDLE)
        {
            (void)worked(xrDestroySession(mSession), "Closing the session"); // Nothing more can be done about it
        }
        if (mInstance != XR_NULL_HANDLE)
        {
            (void)worked(xrDestroyInstance(mInstance), "Letting go of OpenXR");
        }
    }

    bool OpenXrSession::start(HeadsetOrigin origin)
    {
        if (!CORE_ASSERT(mInstance == XR_NULL_HANDLE))
        {
            return false;
        }
        if (!createInstance() || !findHeadset())
        {
            return false;
        }
        if (!worked(createSession(mInstance, mSystem, mSession), "Connecting the window's graphics to the headset"))
        {
            mSession = XR_NULL_HANDLE;
            return false;
        }
        mIsAlive = createSpaces(origin);
        CORE_ASSERT(!mIsRunning);
        return mIsAlive;
    }

    bool OpenXrSession::createInstance()
    {
        InstanceNeeds needs;
        if (!prepareInstance(needs))
        {
            TraceLog(LOG_INFO, "HEADSET: OpenXR can't be used here");
            return false;
        }
        const std::vector<const char*> extensions = listExtensions(needs);
        XrInstanceCreateInfo info{};
        info.type = XR_TYPE_INSTANCE_CREATE_INFO;
        info.next = needs.pNext;
        copyName(info.applicationInfo.applicationName, sizeof(info.applicationInfo.applicationName), "CppTemplate game");
        copyName(info.applicationInfo.engineName, sizeof(info.applicationInfo.engineName), "CppTemplate");
        info.applicationInfo.applicationVersion = 1;
        info.applicationInfo.engineVersion = 1;
        info.applicationInfo.apiVersion = XR_API_VERSION_1_0; // The oldest, which every headset's software has
        info.enabledExtensionCount = (uint32_t)extensions.size();
        info.enabledExtensionNames = extensions.data();
        const XrResult result = xrCreateInstance(&info, &mInstance);
        if (XR_FAILED(result))
        {
            mInstance = XR_NULL_HANDLE;
            TraceLog(LOG_INFO, "HEADSET: no VR software that can be used was found (OpenXR error %d)", (int)result);
            return false;
        }
        mCanSmoothLayers = isListed(extensions, XR_FB_COMPOSITION_LAYER_SETTINGS_EXTENSION_NAME);
        mCanFlipLayers = isListed(extensions, XR_FB_COMPOSITION_LAYER_IMAGE_LAYOUT_EXTENSION_NAME);
        mCanFillFrames = isListed(extensions, XR_FB_SPACE_WARP_EXTENSION_NAME);
        XrInstanceProperties properties{};
        properties.type = XR_TYPE_INSTANCE_PROPERTIES;
        if (worked(xrGetInstanceProperties(mInstance, &properties), "Asking which VR software this is"))
        {
            TraceLog(LOG_INFO, "HEADSET: using %s", properties.runtimeName);
        }
        CORE_ASSERT(mInstance != XR_NULL_HANDLE);
        return true;
    }

    bool OpenXrSession::findHeadset()
    {
        CORE_ASSERT(mInstance != XR_NULL_HANDLE);
        XrSystemGetInfo info{};
        info.type = XR_TYPE_SYSTEM_GET_INFO;
        info.formFactor = XR_FORM_FACTOR_HEAD_MOUNTED_DISPLAY;
        const XrResult result = xrGetSystem(mInstance, &info, &mSystem);
        if (result == XR_ERROR_FORM_FACTOR_UNAVAILABLE)
        {
            TraceLog(LOG_INFO, "HEADSET: no headset is connected");
            return false;
        }
        if (!worked(result, "Finding the headset"))
        {
            return false;
        }
        XrSystemProperties properties{};
        properties.type = XR_TYPE_SYSTEM_PROPERTIES;
        if (worked(xrGetSystemProperties(mInstance, mSystem, &properties), "Asking about the headset"))
        {
            TraceLog(LOG_INFO, "HEADSET: found %s", properties.systemName);
        }
        CORE_ASSERT(mSystem != XR_NULL_SYSTEM_ID);
        return true;
    }

    bool OpenXrSession::createSpace(XrReferenceSpaceType type, XrSpace& space)
    {
        XrReferenceSpaceCreateInfo info{};
        info.type = XR_TYPE_REFERENCE_SPACE_CREATE_INFO;
        info.referenceSpaceType = type;
        info.poseInReferenceSpace = identityPose();
        return worked(xrCreateReferenceSpace(mSession, &info, &space), "Setting up tracking");
    }

    bool OpenXrSession::createSpaces(HeadsetOrigin origin)
    {
        CORE_ASSERT(mSession != XR_NULL_HANDLE);
        CORE_ASSERT(mPlayerSpace == XR_NULL_HANDLE);
        if (!createSpace(XR_REFERENCE_SPACE_TYPE_VIEW, mHeadSpace))
        {
            return false;
        }
        if (origin == HeadsetOrigin::STANDING)
        {
            if (createSpace(XR_REFERENCE_SPACE_TYPE_STAGE, mPlayerSpace))
            {
                return true;
            }
            TraceLog(LOG_WARNING, "HEADSET: it doesn't know where the floor is, so the player starts at the camera's height");
        }
        return createSpace(XR_REFERENCE_SPACE_TYPE_LOCAL, mPlayerSpace);
    }

    void OpenXrSession::changeState(XrSessionState state)
    {
        CORE_ASSERT(mSession != XR_NULL_HANDLE);
        switch (state)
        {
        case XR_SESSION_STATE_READY:
        {
            XrSessionBeginInfo info{};
            info.type = XR_TYPE_SESSION_BEGIN_INFO;
            info.primaryViewConfigurationType = TWO_EYES;
            mIsRunning = worked(xrBeginSession(mSession, &info), "Starting VR");
            mIsAlive = mIsRunning;
            mDisplayTime = 0;
            mShortestFrame = 0.0;
            mFilling = {};
            mRate = 0.0f;
            mFramesToSkip = FRAMES_TO_SETTLE;
            break;
        }
        case XR_SESSION_STATE_STOPPING:
            mIsRunning = false;
            mIsAlive = worked(xrEndSession(mSession), "Pausing VR");
            break;
        case XR_SESSION_STATE_EXITING:
        case XR_SESSION_STATE_LOSS_PENDING:
            mIsRunning = false;
            mIsAlive = false;
            break;
        default:
            break;
        }
        CORE_ASSERT(mIsAlive || !mIsRunning);
    }

    void OpenXrSession::readEvents()
    {
        if (!CORE_ASSERT(mInstance != XR_NULL_HANDLE) || !CORE_ASSERT(!mIsFrameOpen))
        {
            return;
        }
        for (int i = 0; i < MAX_EVENTS_PER_FRAME; i++)
        {
            XrEventDataBuffer event{};
            event.type = XR_TYPE_EVENT_DATA_BUFFER;
            const XrResult result = xrPollEvent(mInstance, &event);
            if (result == XR_EVENT_UNAVAILABLE)
            {
                return;
            }
            if (!worked(result, "Reading the headset's events") || event.type == XR_TYPE_EVENT_DATA_INSTANCE_LOSS_PENDING)
            {
                mIsRunning = false;
                mIsAlive = false;
                return;
            }
            if (event.type == XR_TYPE_EVENT_DATA_SESSION_STATE_CHANGED)
            {
                // OpenXR's way of handing over events is one buffer read as whichever kind it says it is
                changeState(reinterpret_cast<const XrEventDataSessionStateChanged*>(&event)->state);
            }
            else if (event.type == XR_TYPE_EVENT_DATA_REFERENCE_SPACE_CHANGE_PENDING)
            {
                mRecentreTime = reinterpret_cast<const XrEventDataReferenceSpaceChangePending*>(&event)->changeTime;
            }
            else if (event.type == XR_TYPE_EVENT_DATA_DISPLAY_REFRESH_RATE_CHANGED_FB)
            {
                mRate = reinterpret_cast<const XrEventDataDisplayRefreshRateChangedFB*>(&event)->toDisplayRefreshRate;
                TraceLog(LOG_INFO, "HEADSET: now running at %.0f Hz", (double)mRate);
            }
        }
    }

    bool OpenXrSession::beginFrame()
    {
        if (!CORE_ASSERT(!mIsFrameOpen) || !mIsRunning)
        {
            return false;
        }
        XrFrameWaitInfo waitInfo{};
        waitInfo.type = XR_TYPE_FRAME_WAIT_INFO;
        XrFrameState state{};
        state.type = XR_TYPE_FRAME_STATE;
        XrFrameBeginInfo beginInfo{};
        beginInfo.type = XR_TYPE_FRAME_BEGIN_INFO;
        if (!worked(xrWaitFrame(mSession, &waitInfo, &state), "Waiting for the headset") ||
            !worked(xrBeginFrame(mSession, &beginInfo), "Starting a frame"))
        {
            mIsRunning = false;
            mIsAlive = false;
            return false;
        }

        // Time is measured between when frames are seen, which is steadier than when they're made
        const XrDuration passed = mDisplayTime == 0 ? state.predictedDisplayPeriod : state.predictedDisplayTime - mDisplayTime;
        mFrameSeconds = passed > 0 ? (double)passed * SECONDS_PER_TICK : 0.0;
        mDisplayTime = state.predictedDisplayTime;
        const double now = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
        mLeadSeconds = (double)mDisplayTime * SECONDS_PER_TICK - now;
        mWasRecentred = mRecentreTime != 0 && mDisplayTime >= mRecentreTime;
        if (mWasRecentred)
        {
            mRecentreTime = 0;
        }
        const double period = (double)state.predictedDisplayPeriod * SECONDS_PER_TICK;
        mFilling.update(period);
        if (mFramesToSkip > 0)
        {
            mFramesToSkip--;
        }
        else if (period > 0.0 && (mShortestFrame <= 0.0 || period < mShortestFrame))
        {
            mShortestFrame = period;
        }
        mShouldDraw = state.shouldRender == XR_TRUE;
        mIsFrameOpen = true;
        CORE_ASSERT(mFrameSeconds >= 0.0);
        return true;
    }

    void OpenXrSession::endFrame(const Layers* pLayers, XrCompositionLayerQuad* pPanel, bool isSharpened)
    {
        if (!mIsFrameOpen)
        {
            return;
        }
        CORE_ASSERT(mDisplayTime > 0);
        CORE_ASSERT(pLayers == nullptr || mShouldDraw);
        mIsFrameOpen = false;

        XrCompositionLayerProjection layer{};
        layer.type = XR_TYPE_COMPOSITION_LAYER_PROJECTION;
        layer.space = mPlayerSpace;
        layer.viewCount = (uint32_t)Headset::NUM_EYES;
        layer.views = pLayers == nullptr ? nullptr : pLayers->data();
        XrCompositionLayerSettingsFB settings{};
        settings.type = XR_TYPE_COMPOSITION_LAYER_SETTINGS_FB;
        settings.layerFlags = XR_COMPOSITION_LAYER_SETTINGS_NORMAL_SUPER_SAMPLING_BIT_FB;
        XrCompositionLayerImageLayoutFB flip{};
        flip.type = XR_TYPE_COMPOSITION_LAYER_IMAGE_LAYOUT_FB;
        flip.flags = XR_COMPOSITION_LAYER_IMAGE_LAYOUT_VERTICAL_FLIP_BIT_FB;
        XrCompositionLayerSettingsFB sharpening{};
        sharpening.type = XR_TYPE_COMPOSITION_LAYER_SETTINGS_FB;
        sharpening.layerFlags = XR_COMPOSITION_LAYER_SETTINGS_QUALITY_SHARPENING_BIT_FB; // The other kind leaves a grid on smooth ground
        layer.next = isSharpened && mCanSmoothLayers ? &sharpening : nullptr;
        core::FixedVector<const XrCompositionLayerBaseHeader*, 2> shown; // The furthest back first
        if (pLayers != nullptr && pPanel != nullptr)
        {
            pPanel->space = mPlayerSpace;
            settings.next = flipsPanel() ? &flip : nullptr;
            pPanel->next = mCanSmoothLayers ? &settings : settings.next;
            layer.layerFlags = XR_COMPOSITION_LAYER_BLEND_TEXTURE_SOURCE_ALPHA_BIT;
            (void)shown.push(reinterpret_cast<const XrCompositionLayerBaseHeader*>(pPanel)); // There's room for both
        }
        if (pLayers != nullptr)
        {
            (void)shown.push(reinterpret_cast<const XrCompositionLayerBaseHeader*>(&layer));
        }

        XrFrameEndInfo info{};
        info.type = XR_TYPE_FRAME_END_INFO;
        info.displayTime = mDisplayTime;
        info.environmentBlendMode = XR_ENVIRONMENT_BLEND_MODE_OPAQUE;
        info.layerCount = (uint32_t)shown.size();
        info.layers = shown.empty() ? nullptr : shown.data();
        if (!worked(xrEndFrame(mSession, &info), "Showing a frame"))
        {
            mIsRunning = false;
            mIsAlive = false;
        }
    }

    bool OpenXrSession::findEyes(Eyes& eyes) const
    {
        if (!CORE_ASSERT(mIsFrameOpen))
        {
            return false;
        }
        for (XrView& eye : eyes)
        {
            eye = {};
            eye.type = XR_TYPE_VIEW;
        }
        XrViewLocateInfo info{};
        info.type = XR_TYPE_VIEW_LOCATE_INFO;
        info.viewConfigurationType = TWO_EYES;
        info.displayTime = mDisplayTime;
        info.space = mPlayerSpace;
        XrViewState state{};
        state.type = XR_TYPE_VIEW_STATE;
        uint32_t count = 0;
        if (!worked(xrLocateViews(mSession, &info, &state, (uint32_t)eyes.size(), &count, eyes.data()), "Finding the player's eyes"))
        {
            return false;
        }
        const XrViewStateFlags needed = XR_VIEW_STATE_ORIENTATION_VALID_BIT | XR_VIEW_STATE_POSITION_VALID_BIT;
        return count == eyes.size() && (state.viewStateFlags & needed) == needed;
    }

    bool OpenXrSession::findPose(XrSpace space, Pose& pose) const
    {
        if (!CORE_ASSERT(space != XR_NULL_HANDLE) || !CORE_ASSERT(mIsFrameOpen))
        {
            return false;
        }
        XrSpaceLocation location{};
        location.type = XR_TYPE_SPACE_LOCATION;
        if (!worked(xrLocateSpace(space, mPlayerSpace, mDisplayTime, &location), "Finding something tracked"))
        {
            return false;
        }
        const XrSpaceLocationFlags needed = XR_SPACE_LOCATION_ORIENTATION_VALID_BIT | XR_SPACE_LOCATION_POSITION_VALID_BIT;
        if ((location.locationFlags & needed) != needed)
        {
            return false;
        }
        pose = toPose(location.pose);
        return true;
    }
}
