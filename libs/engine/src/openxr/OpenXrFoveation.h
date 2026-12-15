#pragma once

#include <openxr/openxr.h>

#include "engine/Quality.h"

namespace engine::openxr
{
    // Has the graphics card draw fewer pixels towards the edges of each eye's picture, on headsets that can
    class OpenXrFoveation
    {
    public:
        void start(XrInstance instance, XrSession session);
        [[nodiscard]] bool isAvailable() const { return mpUpdate != nullptr; }

        // Pictures have to be made ready for it. This goes in the list of what they're made with, when it's available.
        void prepare(XrSwapchainCreateInfo& info);
        // Does nothing when it's that already. Changes what's drawn from the next picture on.
        void set(XrSession session, XrSwapchain pictures, Foveation level);

    private:
        XrSwapchainCreateInfoFoveationFB mReady{};
        PFN_xrCreateFoveationProfileFB mpCreate = nullptr;
        PFN_xrDestroyFoveationProfileFB mpDestroy = nullptr;
        PFN_xrUpdateSwapchainFB mpUpdate = nullptr;
        Foveation mLevel = Foveation::NONE;
    };
}
